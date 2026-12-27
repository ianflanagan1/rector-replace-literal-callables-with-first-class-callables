<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinConstructor;

function keep(mixed $value): bool
{
    return is_int($value);
}

function run(): array
{
    return iterator_to_array(new \CallbackFilterIterator(new \ArrayIterator([1, 'a', 2]), 'IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinConstructor\keep'));
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinConstructor;

function keep(mixed $value): bool
{
    return is_int($value);
}

function run(): array
{
    return iterator_to_array(new \CallbackFilterIterator(new \ArrayIterator([1, 'a', 2]), \IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\BuiltinConstructor\keep(...)));
}

?>
