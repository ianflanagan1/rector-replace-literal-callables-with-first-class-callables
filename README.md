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

It replaces a string literal naming a function, passed to a parameter of one of PHP's own functions whose native type is `callable`, with a first-class callable that names the function fully qualified, as the string always does:

```php
-array_map('strlen', $strings);
+array_map(\strlen(...), $strings);
```

## Development

The tools come from [devbox](https://www.jetify.com/devbox) and the tasks from [Task](https://taskfile.dev):

```sh
devbox run -- task setup   # once after cloning: install the Composer dependencies and turn on the git pre-commit hook
devbox run -- task check   # Pint, PHPStan, PHPUnit and Infection, failing on any problem
```

Before each commit the hook runs `task pre-commit`, which formats with Pint, then runs PHPStan and PHPUnit; Infection runs only in `task check`. Stage everything first (`git add -A`): the hook refuses a commit that leaves changes unstaged or files untracked.

To run parallel Claude Code sessions, each in its own worktree, start each with `task agent:start` from the repository root. That needs the agent-worktrees repository checked out at `~/projects/go/agent-worktrees`; the other tasks work without it.

The test in `tests/` is built on Rector's `AbstractRectorTestCase` and runs every fixture in `tests/Fixture/`. Each is a `.php.inc` file holding code before the rule, then a `-----` line and the code the rule should produce; a fixture without a `-----` line holds code the rule must leave unchanged. Infection needs a coverage driver such as pcov, and fails unless the tests kill every mutant.

## License

MIT
