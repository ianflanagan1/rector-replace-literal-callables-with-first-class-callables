<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EveryCallableArgument;

function count_step(?int $count): int
{
    return ($count ?? 0) + 1;
}

function count_final(?int $count): int
{
    return $count ?? 0;
}

function run(): int
{
    $database = new \SQLite3(':memory:');
    $step = 'IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EveryCallableArgument\count_step';
    $database->createAggregate('tally', $step, 'IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EveryCallableArgument\count_final');

    return $database->querySingle('SELECT tally(x) FROM (SELECT 1 AS x UNION ALL SELECT 2)');
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EveryCallableArgument;

function count_step(?int $count): int
{
    return ($count ?? 0) + 1;
}

function count_final(?int $count): int
{
    return $count ?? 0;
}

function run(): int
{
    $database = new \SQLite3(':memory:');
    $step = 'IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EveryCallableArgument\count_step';
    $database->createAggregate('tally', $step, \IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EveryCallableArgument\count_final(...));

    return $database->querySingle('SELECT tally(x) FROM (SELECT 1 AS x UNION ALL SELECT 2)');
}

?>
