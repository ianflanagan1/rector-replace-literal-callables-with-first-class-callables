<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NamespacedFunctionName;

function shout(string $s): string
{
    return strtoupper($s);
}

function run(): array
{
    return array_map('IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NamespacedFunctionName\shout', ['abc']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NamespacedFunctionName;

function shout(string $s): string
{
    return strtoupper($s);
}

function run(): array
{
    return array_map(\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NamespacedFunctionName\shout(...), ['abc']);
}

?>
