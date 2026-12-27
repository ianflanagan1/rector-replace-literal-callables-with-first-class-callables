<?php

declare(strict_types=1);

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables;

use Override;
use PhpParser\Node;
use PhpParser\Node\Expr;
use PhpParser\Node\Expr\FuncCall;
use PhpParser\Node\Expr\MethodCall;
use PhpParser\Node\Expr\New_;
use PhpParser\Node\Expr\StaticCall;
use PhpParser\Node\Name\FullyQualified;
use PhpParser\Node\Scalar\String_;
use PhpParser\Node\VariadicPlaceholder;
use PHPStan\Reflection\ExtendedParameterReflection;
use PHPStan\Reflection\FunctionReflection;
use PHPStan\Reflection\ReflectionProvider;
use PHPStan\Type\CallableType;
use PHPStan\Type\TypeCombinator;
use Rector\Rector\AbstractRector;
use Rector\Reflection\ReflectionResolver;
use Rector\RuleDoc\CodeSample\CodeSample;
use Rector\RuleDoc\Contract\DocumentedRuleInterface;
use Rector\RuleDoc\RuleDefinition;
use Rector\ValueObject\PhpVersionFeature;
use Rector\VersionBonding\Contract\MinPhpVersionInterface;

/**
 * Replaces a string or array literal that names a function or a static method, passed to a
 * parameter of one of PHP's own functions or methods whose native type is `callable`, with a
 * first-class callable that names it fully qualified, as the literal always does.
 */
final class ReplaceLiteralCallablesWithFirstClassCallablesRector extends AbstractRector implements DocumentedRuleInterface, MinPhpVersionInterface
{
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

        $reflection = $this->reflectionResolver->resolveFunctionLikeReflectionFromCall($node);
        if (! $reflection instanceof FunctionReflection) {
            return null;
        }

        $changed = false;
        foreach ($node->getArgs() as $position => $arg) {
            if (! self::takesCallable($reflection, $position)) {
                continue;
            }

            $callable = $this->firstClassCallable($arg->value);
            if ($callable === null) {
                continue;
            }

            $arg->value = $callable;
            $changed = true;
        }

        return $changed ? $node : null;
    }

    private static function takesCallable(FunctionReflection $reflection, int $position): bool
    {
        foreach ($reflection->getVariants() as $variant) {
            $parameter = $variant->getParameters()[$position] ?? null;
            if (! $parameter instanceof ExtendedParameterReflection
                || ! new CallableType()->equals(TypeCombinator::removeNull($parameter->getNativeType()))) {
                return false;
            }
        }

        return true;
    }

    private function firstClassCallable(Expr $expr): ?FuncCall
    {
        if (! $expr instanceof String_) {
            return null;
        }

        $function = $this->reflectionProvider->getFunction(new FullyQualified($expr->value), null);

        return new FuncCall(new FullyQualified($function->getName()), [new VariadicPlaceholder()]);
    }
}
