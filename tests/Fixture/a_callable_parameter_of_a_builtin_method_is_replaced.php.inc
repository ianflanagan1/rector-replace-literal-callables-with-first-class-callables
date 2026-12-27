<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinMethod;

function run(): array
{
    $strings = new \ArrayObject(['b', 'a']);
    $strings->uasort('strcmp');

    return $strings->getArrayCopy();
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinMethod;

function run(): array
{
    $strings = new \ArrayObject(['b', 'a']);
    $strings->uasort(\strcmp(...));

    return $strings->getArrayCopy();
}

?>
