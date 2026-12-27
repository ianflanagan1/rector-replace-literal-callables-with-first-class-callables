<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinStaticMethod;

function run(): int
{
    return \Closure::fromCallable('strlen')('abc');
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinStaticMethod;

function run(): int
{
    return \Closure::fromCallable(\strlen(...))('abc');
}

?>
