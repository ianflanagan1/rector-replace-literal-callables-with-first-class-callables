<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\CallUserFunc;

function run(): array
{
    return [
        call_user_func('strlen', 'abc'),
        call_user_func_array('strlen', ['abc']),
    ];
}

?>
