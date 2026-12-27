<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\CallUserFuncInUpperCase;

function run(): array
{
    return [
        CALL_USER_FUNC('strlen', 'abc'),
        CALL_USER_FUNC_ARRAY('strlen', ['abc']),
    ];
}

?>
