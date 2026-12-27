<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\TwoLeadingBackslashes;

final class Helper
{
    public static function shout(string $s): string
    {
        return "namespaced:$s";
    }
}

function run(): array
{
    return [
        array_map('\\\\strlen', ['abc']),
        array_map('\\\\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\TwoLeadingBackslashes\Helper::shout', ['abc']),
    ];
}

?>
