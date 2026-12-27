<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ProjectCode;

final class Mapper
{
    public static function map(callable $f, array $values): array
    {
        return array_map($f, $values);
    }

    public function mapEach(callable $f, array $values): array
    {
        return array_map($f, $values);
    }
}

function apply(callable $f, string $value): mixed
{
    return $f($value);
}

function run(Mapper $mapper): array
{
    return [
        apply('strlen', 'abc'),
        Mapper::map('strlen', ['abc']),
        $mapper->mapEach('strlen', ['abc']),
    ];
}

?>
