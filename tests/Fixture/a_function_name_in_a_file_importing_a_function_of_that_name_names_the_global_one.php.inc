<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ImportedFunction\Shadow {
    function strlen(string $s): int
    {
        return -1;
    }
}

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ImportedFunction {
    use function IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ImportedFunction\Shadow\strlen;

    function run(): array
    {
        return [array_map('strlen', ['abc']), strlen('abc')];
    }
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ImportedFunction\Shadow {
    function strlen(string $s): int
    {
        return -1;
    }
}

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ImportedFunction {
    use function IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ImportedFunction\Shadow\strlen;

    function run(): array
    {
        return [array_map(\strlen(...), ['abc']), strlen('abc')];
    }
}

?>
