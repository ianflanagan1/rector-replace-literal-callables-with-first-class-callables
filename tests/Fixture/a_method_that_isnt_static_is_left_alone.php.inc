<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NotStatic;

final class Helper
{
    public function shout(string $s): string
    {
        return strtoupper($s);
    }
}

function run(): array
{
    return [
        array_map('IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NotStatic\Helper::shout', ['abc']),
        array_map([Helper::class, 'shout'], ['abc']),
    ];
}

?>
