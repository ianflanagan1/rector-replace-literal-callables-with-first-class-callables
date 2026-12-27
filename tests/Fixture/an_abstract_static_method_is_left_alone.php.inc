<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\AbstractStatic;

interface Shouter
{
    public static function shout(string $s): string;
}

abstract class Base
{
    abstract public static function shout(string $s): string;
}

function run(): array
{
    return [
        array_map([Shouter::class, 'shout'], ['abc']),
        array_map([Base::class, 'shout'], ['abc']),
    ];
}

?>
