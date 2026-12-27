<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NamedArgument;

function run(): array
{
    return array_filter(callback: 'is_int', array: [1, 'a', 2]);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NamedArgument;

function run(): array
{
    return array_filter(callback: \is_int(...), array: [1, 'a', 2]);
}

?>
