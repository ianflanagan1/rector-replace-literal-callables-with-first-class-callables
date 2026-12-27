<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\QualifiedStringArray;

final class Helper
{
    public static function shout(string $s): string
    {
        return "namespaced:$s";
    }
}

function run(): array
{
    return array_map(['\\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\QualifiedStringArray\Helper', 'shout'], ['abc']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\QualifiedStringArray;

final class Helper
{
    public static function shout(string $s): string
    {
        return "namespaced:$s";
    }
}

function run(): array
{
    return array_map(\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\QualifiedStringArray\Helper::shout(...), ['abc']);
}

?>
