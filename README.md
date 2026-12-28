# rector-replace-literal-callables-with-first-class-callables

A Rector rule that replaces a string or array literal naming a function or static method, passed to a callable parameter of one of PHP's own functions or methods, with a fully qualified first-class callable.

## Installation

```sh
composer require --dev ianflanagan1/rector-replace-literal-callables-with-first-class-callables
```

Then add the rule to your `rector.php`:

```php
use IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\ReplaceLiteralCallablesWithFirstClassCallablesRector;

return RectorConfig::configure()
    ->withRules([ReplaceLiteralCallablesWithFirstClassCallablesRector::class]);
```

Requires PHP 8.3+ and Rector 2.8+.

## What it changes

It replaces a string or array literal that names a function or a static method, passed to a callable parameter of one of PHP's own functions or methods (`array_map`, `usort`, `array_filter`, `iterator_apply`, `CallbackFilterIterator`'s constructor, `ArrayObject::uasort`, `Closure::fromCallable`, ...), with a first-class callable, which names its target in code rather than holding the name in a string, so a reader, a rename or a static check that follows calls by name finds it.

The callable always names its target fully qualified, because a string callable is never resolved against the namespace or the `use` imports of the file it's written in: `'strlen'` always means PHP's `strlen`, and `'Helper::shout'` always means the global class `Helper`.

```php
namespace App;

-array_map('strlen', $strings);
+array_map(\strlen(...), $strings);

-array_map('App\shout', $strings);
+array_map(\App\shout(...), $strings);

-array_map('App\Helper::shout', $strings);
+array_map(\App\Helper::shout(...), $strings);

-array_map([Helper::class, 'shout'], $strings);
+array_map(\App\Helper::shout(...), $strings);

-array_map(['Helper', 'shout'], $strings);
+array_map(\Helper::shout(...), $strings);
```

A parameter counts as callable when PHPStan types it as callables only, nullable or not, among them strings, so a string callable and a `Closure` both pass: `callable`, `?callable`, `callable(mixed): bool`. A literal passed by name (`array_filter(callback: 'is_int', array: $a)`) is replaced as well.

It replaces a literal only when it names something PHPStan knows, spelled as PHP resolves it (one leading backslash allowed, any letter case, no spaces): a function, or a static method that isn't abstract and can be called from where the call is written, such as a private one from inside its class. The function or method it writes is spelled as declared.

It leaves alone:

- a literal naming a function, class or method that doesn't exist, a method that isn't static or is abstract, or one that can't be called from the call's scope, such as a private method from outside its class
- names relative to the scope: `'self::m'`, `'parent::m'`, `'static::m'`, `[Helper::class, 'parent::m']`, `[self::class, 'm']`, `[static::class, 'm']`
- an array holding an object, `[$object, 'm']`: Rector's `ArrayToFirstClassCallableRector` replaces those
- the callee of `call_user_func()` and `call_user_func_array()`, which `ianflanagan1/rector-replace-call-user-func-with-literal-callee-by-direct-call` turns into a direct call
- a literal passed to a function or method that isn't PHP's own, which may treat a string as data rather than as a callable
- a literal passed to a parameter that isn't callable only: `mixed` (`is_callable('strlen')`, `in_array()`), `Closure`, or `Closure|string` (`new ReflectionFunction('strlen')`)
- anything that isn't a literal: a variable, a constant, a concatenation, `$object::class`
- an array that isn't a plain pair: one with keys, with an unpacked item, or with other than two items
- an unpacked argument, a call that is itself a first-class callable, and a call whose target can't be resolved

It applies only where the project's PHP version has first-class callables (PHP 8.1 and later). It replaces Rector's `FunctionFirstClassCallableRector`; skip that, since it writes relative names, which change what a string callable named once a namespace or an import declares the same name.

Imports and layout are left to your formatter.

To leave a file alone, skip the rule for it in `rector.php`: `->withSkip([ReplaceLiteralCallablesWithFirstClassCallablesRector::class => ['path/to/File.php']])`.

## Development

The tools come from [devbox](https://www.jetify.com/devbox) and the tasks from [Task](https://taskfile.dev):

```sh
devbox run -- task setup   # once after cloning: install the Composer dependencies and turn on the git pre-commit hook
devbox run -- task check   # PHP-CS-Fixer, PHPStan, PHPUnit and Infection, failing on any problem
```

Before each commit the hook runs `task pre-commit`, which formats with PHP-CS-Fixer, then runs PHPStan and PHPUnit; Infection runs only in `task check`. Stage everything first (`git add -A`): the hook refuses a commit that leaves changes unstaged or files untracked.

To run parallel Claude Code sessions, each in its own worktree, start each with `task agent:start` from the repository root. That needs the agent-worktrees repository checked out at `~/projects/go/agent-worktrees`; the other tasks work without it.

The test in `tests/` is built on Rector's `AbstractRectorTestCase` and runs every fixture in `tests/Fixture/`. Each is a `.php.inc` file holding code before the rule, then a `-----` line and the code the rule should produce; a fixture without a `-----` line holds code the rule must leave unchanged. Infection needs a coverage driver such as pcov, and fails unless the tests kill every mutant.

## License

MIT
