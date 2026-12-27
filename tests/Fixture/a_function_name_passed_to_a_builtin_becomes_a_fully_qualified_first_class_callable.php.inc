<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\FunctionName;

function strlen(string $s): int
{
    return -1;
}

function lengths(array $strings): array
{
    return array_map('strlen', $strings);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\FunctionName;

function strlen(string $s): int
{
    return -1;
}

function lengths(array $strings): array
{
    return array_map(\strlen(...), $strings);
}

?>
