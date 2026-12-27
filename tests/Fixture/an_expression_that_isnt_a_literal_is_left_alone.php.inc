<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NotALiteral;

const NAME = 'strlen';

final class Names
{
    public const string STRLEN = 'strlen';

    public static function shout(string $s): string
    {
        return strtoupper($s);
    }
}

function run(string $name, array $pair, Names $names): array
{
    return [
        array_map($name, ['abc']),
        array_map('str' . 'len', ['abc']),
        array_map(NAME, ['abc']),
        array_map(Names::STRLEN, ['abc']),
        array_map($pair, ['abc']),
        array_map([Names::class, $name], ['abc']),
        array_map([$name, 'shout'], ['abc']),
        array_map([Names::STRLEN, 'shout'], ['abc']),
        array_map([$names::class, 'shout'], ['abc']),
    ];
}

?>
