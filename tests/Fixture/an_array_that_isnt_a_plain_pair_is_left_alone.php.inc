<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NotAPlainPair;

final class Helper
{
    public static function shout(string $s): string
    {
        return "namespaced:$s";
    }
}

function run(array $more): array
{
    return [
        array_map([Helper::class], ['abc']),
        array_map([Helper::class, 'shout', 'shout'], ['abc']),
        array_map([0 => Helper::class, 1 => 'shout'], ['abc']),
        array_map([Helper::class, 1 => 'shout'], ['abc']),
        array_map([...[Helper::class], 'shout'], ['abc']),
        array_map([Helper::class, ...['shout']], ['abc']),
    ];
}

?>
