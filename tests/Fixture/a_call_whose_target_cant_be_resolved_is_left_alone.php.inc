<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\UnresolvedTarget;

function run(callable $f, object $o, string $method): array
{
    return [
        $f('strlen'),
        $o->$method('strlen'),
        $o->map('strlen'),
    ];
}

?>
