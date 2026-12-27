<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\RelativeNames;

abstract class Base
{
    public static function shout(string $s): string
    {
        return strtoupper($s);
    }
}

final class Helper extends Base
{
    public static function shout(string $s): string
    {
        return $s;
    }

    public static function run(): array
    {
        return [
            array_map('self::shout', ['abc']),
            array_map('parent::shout', ['abc']),
            array_map('static::shout', ['abc']),
            array_map([Helper::class, 'parent::shout'], ['abc']),
            array_map([self::class, 'shout'], ['abc']),
            array_map([static::class, 'shout'], ['abc']),
            array_map([parent::class, 'shout'], ['abc']),
        ];
    }
}

?>
