<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BeyondTheParameters;

function run(): array
{
    $strings = ['b', 'a'];
    usort($strings, 'strcmp', 'strcmp');
    array_filter($strings, nope: 'strlen');

    return $strings;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BeyondTheParameters;

function run(): array
{
    $strings = ['b', 'a'];
    usort($strings, \strcmp(...), 'strcmp');
    array_filter($strings, nope: 'strlen');

    return $strings;
}

?>
