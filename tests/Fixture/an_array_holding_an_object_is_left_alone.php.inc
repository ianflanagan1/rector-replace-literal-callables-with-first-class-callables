<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ObjectArray;

final class Helper
{
    public function shout(string $s): string
    {
        return strtoupper($s);
    }
}

function run(Helper $helper): array
{
    return array_map([$helper, 'shout'], ['abc']);
}

?>
