<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\SecondParameter;

function run(): array
{
    $strings = ['b', 'a'];
    usort($strings, 'strcmp');

    return $strings;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\SecondParameter;

function run(): array
{
    $strings = ['b', 'a'];
    usort($strings, \strcmp(...));

    return $strings;
}

?>
