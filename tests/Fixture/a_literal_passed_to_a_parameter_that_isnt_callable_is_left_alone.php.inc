<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NotCallableParameter;

function run(array $values): array
{
    return [
        is_callable('strlen'),
        in_array('strlen', $values, true),
        new \ReflectionFunction('strlen'),
        array_map(null, ['strlen']),
        str_contains('strlen', 'len'),
        \Closure::bind('strlen', null),
    ];
}

?>
