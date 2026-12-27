<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NullableParameter;

function run(): array
{
    return array_filter([1, 'a', 2], 'is_int');
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\NullableParameter;

function run(): array
{
    return array_filter([1, 'a', 2], \is_int(...));
}

?>
