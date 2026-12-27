<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\FirstClassCallableOfABuiltin;

function run(): \Closure
{
    return array_map(...);
}

?>
