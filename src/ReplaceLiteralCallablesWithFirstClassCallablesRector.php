<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables;

use Override;
use PhpParser\Node;
use PhpParser\Node\Arg;
use PhpParser\Node\ArrayItem;
use PhpParser\Node\Expr;
use PhpParser\Node\Expr\Array_;
use PhpParser\Node\Expr\ClassConstFetch;
use PhpParser\Node\Expr\FuncCall;
use PhpParser\Node\Expr\MethodCall;
use PhpParser\Node\Expr\New_;
use PhpParser\Node\Expr\StaticCall;
use PhpParser\Node\Identifier;
use PhpParser\Node\Name;
use PhpParser\Node\Name\FullyQualified;
use PhpParser\Node\Scalar\String_;
use PhpParser\Node\VariadicPlaceholder;
use PHPStan\Analyser\Scope;
use PHPStan\Reflection\ExtendedMethodReflection;
use PHPStan\Reflection\ExtendedParameterReflection;
use PHPStan\Reflection\FunctionReflection;
use PHPStan\Reflection\ReflectionProvider;
use PHPStan\Type\StringType;
use PHPStan\Type\TypeCombinator;
use Rector\PHPStan\ScopeFetcher;
use Rector\Rector\AbstractRector;
use Rector\Reflection\ReflectionResolver;
use Rector\RuleDoc\CodeSample\CodeSample;
use Rector\RuleDoc\Contract\DocumentedRuleInterface;
use Rector\RuleDoc\RuleDefinition;
use Rector\ValueObject\PhpVersionFeature;
use Rector\VersionBonding\Contract\MinPhpVersionInterface;

/**
 * Replaces a string or array literal that names a function or a static method, passed to a
 * callable parameter of one of PHP's own functions or methods, with a first-class callable that
 * names it fully qualified, as the literal always does: a string callable never resolves against
 * the namespace or the imports of the file it is written in.
 *
 * Leaves the literal alone unless it names a function, or a static method that isn't abstract
 * and is callable from the call's scope, that PHPStan knows, spelled as PHP would resolve it.
 * Leaves alone names relative to the scope (self, parent, static), arrays that hold an object,
 * and every literal passed to code that isn't PHP's own, which may treat it as data.
 */
final class ReplaceLiteralCallablesWithFirstClassCallablesRector extends AbstractRector implements DocumentedRuleInterface, MinPhpVersionInterface
{
    /**
     * PHP's functions that call their first argument, whose literal callee
     * replace-call-user-func-with-literal-callee-by-direct-call turns into a direct call
     */
    private const array CALL_USER_FUNC_FUNCTIONS = ['call_user_func', 'call_user_func_array'];

    public function __construct(
        private readonly ReflectionResolver $reflectionResolver,
        private readonly ReflectionProvider $reflectionProvider,
    ) {
    }

    #[Override]
    public function getRuleDefinition(): RuleDefinition
    {
        return new RuleDefinition('Replace a literal naming a function or static method, passed to a callable parameter of PHP\'s own code, with a fully qualified first-class callable', [
            new CodeSample(
                <<<'CODE_SAMPLE'
                    array_map('strlen', $strings);
                    CODE_SAMPLE,
                <<<'CODE_SAMPLE'
                    array_map(\strlen(...), $strings);
                    CODE_SAMPLE,
            ),
        ]);
    }

    #[Override]
    public function provideMinPhpVersion(): int
    {
        return PhpVersionFeature::FIRST_CLASS_CALLABLE_SYNTAX;
    }

    /**
     * @return array<class-string<Node>>
     */
    #[Override]
    public function getNodeTypes(): array
    {
        return [FuncCall::class, MethodCall::class, StaticCall::class, New_::class];
    }

    /**
     * @param FuncCall|MethodCall|StaticCall|New_ $node
     */
    #[Override]
    public function refactor(Node $node): ?Node
    {
        if ($node->isPartialFunctionApplication()) {
            return null;
        }

        $reflection = $this->phpsOwnCallee($node);
        if ($reflection === null) {
            return null;
        }

        $scope = ScopeFetcher::fetch($node);
        $changed = false;
        foreach ($node->getArgs() as $position => $arg) {
            if ($arg->unpack || ! self::takesCallable($reflection, $arg, $position)) {
                continue;
            }

            $callable = $this->firstClassCallable($arg->value, $scope);
            if ($callable === null) {
                continue;
            }

            $arg->value = $callable;
            $changed = true;
        }

        return $changed ? $node : null;
    }

    /**
     * The function or method the call reaches, when it is one of PHP's own, other than the
     * call_user_func functions, whose literal callee another rule turns into a direct call.
     */
    private function phpsOwnCallee(FuncCall|MethodCall|StaticCall|New_ $node): FunctionReflection|ExtendedMethodReflection|null
    {
        $reflection = $this->reflectionResolver->resolveFunctionLikeReflectionFromCall($node);

        return match (true) {
            $reflection instanceof FunctionReflection => $reflection->isBuiltin()
                && ! in_array($reflection->getName(), self::CALL_USER_FUNC_FUNCTIONS, true)
                ? $reflection
                : null,
            $reflection instanceof ExtendedMethodReflection => $reflection->getDeclaringClass()->isBuiltin() ? $reflection : null,
            default => null,
        };
    }

    /**
     * Whether the argument reaches a parameter that takes only callables, nullable or not, and
     * takes a string among them, in every signature the function or method has: a parameter that
     * takes a string callable and a Closure alike, unlike `mixed`, `Closure` or `Closure|string`.
     */
    private static function takesCallable(FunctionReflection|ExtendedMethodReflection $reflection, Arg $arg, int $position): bool
    {
        foreach ($reflection->getVariants() as $variant) {
            $parameter = self::parameter($variant->getParameters(), $arg, $position);
            if ($parameter === null) {
                return false;
            }

            $type = TypeCombinator::removeNull($parameter->getType());
            if (! $type->isCallable()->yes() || $type->isSuperTypeOf(new StringType())->no()) {
                return false;
            }
        }

        return true;
    }

    /**
     * @param list<ExtendedParameterReflection> $parameters
     */
    private static function parameter(array $parameters, Arg $arg, int $position): ?ExtendedParameterReflection
    {
        if ($arg->name === null) {
            return $parameters[$position] ?? null;
        }

        foreach ($parameters as $parameter) {
            if ($parameter->getName() === $arg->name->toString()) {
                return $parameter;
            }
        }

        return null;
    }

    private function firstClassCallable(Expr $expr, Scope $scope): FuncCall|StaticCall|null
    {
        if ($expr instanceof String_) {
            $parts = explode('::', self::withoutLeadingBackslash($expr->value));

            return match (count($parts)) {
                1 => $this->functionCallable($parts[0]),
                2 => $this->staticMethodCallable($parts[0], $parts[1], $scope),
                default => null,
            };
        }

        if (! $expr instanceof Array_ || count($expr->items) !== 2) {
            return null;
        }

        [$class, $method] = $expr->items;
        if (! self::isPlainItem($class) || ! self::isPlainItem($method) || ! $method->value instanceof String_) {
            return null;
        }

        $className = $this->className($class->value);
        if ($className === null) {
            return null;
        }

        return $this->staticMethodCallable($className, $method->value->value, $scope);
    }

    /**
     * Whether the array item is a value alone, with no key and not unpacked.
     */
    private static function isPlainItem(ArrayItem $item): bool
    {
        return $item->key === null && ! $item->unpack;
    }

    /**
     * The class an array callable's first item names, when it is a string or a `::class` of a
     * name that doesn't depend on the scope (not self, static or parent).
     */
    private function className(Expr $expr): ?string
    {
        if ($expr instanceof String_) {
            return self::withoutLeadingBackslash($expr->value);
        }

        if (! $expr instanceof ClassConstFetch
            || ! $expr->class instanceof Name
            || $expr->class->isSpecialClassName()
            || ! $this->isName($expr->name, 'class')) {
            return null;
        }

        return $expr->class->toString();
    }

    private function functionCallable(string $name): ?FuncCall
    {
        if ($name === '' || ! $this->reflectionProvider->hasFunction(new FullyQualified($name), null)) {
            return null;
        }

        $function = $this->reflectionProvider->getFunction(new FullyQualified($name), null);
        if (strcasecmp($function->getName(), $name) !== 0) {
            return null;
        }

        return new FuncCall(new FullyQualified($function->getName()), [new VariadicPlaceholder()]);
    }

    private function staticMethodCallable(string $className, string $methodName, Scope $scope): ?StaticCall
    {
        if (! $this->reflectionProvider->hasClass($className)) {
            return null;
        }

        $class = $this->reflectionProvider->getClass($className);
        if (strcasecmp($class->getName(), $className) !== 0 || ! $class->hasNativeMethod($methodName)) {
            return null;
        }

        $method = $class->getNativeMethod($methodName);
        if (! $method->isStatic() || $method->isAbstract() !== false || ! $scope->canCallMethod($method)) {
            return null;
        }

        return new StaticCall(new FullyQualified($class->getName()), new Identifier($method->getName()), [new VariadicPlaceholder()]);
    }

    private static function withoutLeadingBackslash(string $name): string
    {
        return str_starts_with($name, '\\') ? substr($name, 1) : $name;
    }
}
