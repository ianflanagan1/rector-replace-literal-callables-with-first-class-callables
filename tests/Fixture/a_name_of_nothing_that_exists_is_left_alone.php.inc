<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NothingExists;

final class Helper
{
}

function run(): array
{
    return [
        array_map('no_such_function', ['abc']),
        array_map('NoSuchClass::shout', ['abc']),
        array_map('IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NothingExists\Helper::noSuchMethod', ['abc']),
        array_map(['NoSuchClass', 'shout'], ['abc']),
        array_map([Helper::class, 'noSuchMethod'], ['abc']),
    ];
}

?>
