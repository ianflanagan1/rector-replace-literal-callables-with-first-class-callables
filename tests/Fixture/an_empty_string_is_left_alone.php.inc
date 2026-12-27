<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EmptyString;

function run(): array
{
    return [
        array_map('', ['abc']),
        array_map('::shout', ['abc']),
        array_map(['', 'shout'], ['abc']),
    ];
}

?>
