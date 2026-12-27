<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\PrivateOutsideClass;

final class Helper
{
    private static function shout(string $s): string
    {
        return strtoupper($s);
    }
}

function run(): array
{
    return [
        array_map('IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\PrivateOutsideClass\Helper::shout', ['abc']),
        array_map([Helper::class, 'shout'], ['abc']),
    ];
}

?>
