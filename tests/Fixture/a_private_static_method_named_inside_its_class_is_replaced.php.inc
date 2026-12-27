<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\PrivateInsideClass;

final class Helper
{
    public static function shoutAll(array $strings): array
    {
        return array_map([Helper::class, 'shout'], $strings);
    }

    private static function shout(string $s): string
    {
        return strtoupper($s);
    }
}

function run(): array
{
    return Helper::shoutAll(['abc']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\PrivateInsideClass;

final class Helper
{
    public static function shoutAll(array $strings): array
    {
        return array_map(\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\PrivateInsideClass\Helper::shout(...), $strings);
    }

    private static function shout(string $s): string
    {
        return strtoupper($s);
    }
}

function run(): array
{
    return Helper::shoutAll(['abc']);
}

?>
