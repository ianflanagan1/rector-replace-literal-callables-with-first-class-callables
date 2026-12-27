<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\IteratorApply;

function count_one(): bool
{
    return true;
}

function run(): int
{
    return iterator_apply(new \ArrayIterator([1, 2, 3]), 'IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\IteratorApply\count_one');
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\IteratorApply;

function count_one(): bool
{
    return true;
}

function run(): int
{
    return iterator_apply(new \ArrayIterator([1, 2, 3]), \IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\IteratorApply\count_one(...));
}

?>
