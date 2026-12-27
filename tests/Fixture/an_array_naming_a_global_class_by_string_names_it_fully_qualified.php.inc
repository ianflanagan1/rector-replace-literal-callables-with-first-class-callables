<?php

namespace {
    final class Helper
    {
        public static function shout(string $s): string
        {
            return "global:$s";
        }
    }
}

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\GlobalClassArray {
    final class Helper
    {
        public static function shout(string $s): string
        {
            return "namespaced:$s";
        }
    }

    function run(): array
    {
        return array_map(['Helper', 'shout'], ['abc']);
    }
}

?>
-----
<?php

namespace {
    final class Helper
    {
        public static function shout(string $s): string
        {
            return "global:$s";
        }
    }
}

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\GlobalClassArray {
    final class Helper
    {
        public static function shout(string $s): string
        {
            return "namespaced:$s";
        }
    }

    function run(): array
    {
        return array_map(\Helper::shout(...), ['abc']);
    }
}

?>
