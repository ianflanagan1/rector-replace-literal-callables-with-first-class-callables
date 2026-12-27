<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\FunctionName;

function strlen(string $s): int
{
    return -1;
}

function run(): array
{
    return array_map('strlen', ['abc']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\FunctionName;

function strlen(string $s): int
{
    return -1;
}

function run(): array
{
    return array_map(\strlen(...), ['abc']);
}

?>
