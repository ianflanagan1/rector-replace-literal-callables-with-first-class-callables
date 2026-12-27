<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\TwoScopeOperators;

final class Helper
{
    public static function shout(string $s): string
    {
        return "namespaced:$s";
    }
}

function run(): array
{
    return array_map('IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\TwoScopeOperators\Helper::shout::shout', ['abc']);
}

?>
