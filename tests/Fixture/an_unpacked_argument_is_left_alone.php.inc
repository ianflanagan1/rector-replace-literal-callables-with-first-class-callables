<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\UnpackedArgument;

function run(): array
{
    return array_map(...['strlen', ['abc']]);
}

?>
