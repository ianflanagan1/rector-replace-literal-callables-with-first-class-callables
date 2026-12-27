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

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ClassConstantArray {
    final class Helper
    {
        public static function shout(string $s): string
        {
            return "namespaced:$s";
        }
    }

    function run(): array
    {
        return array_map([Helper::class, 'shout'], ['abc']);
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

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ClassConstantArray {
    final class Helper
    {
        public static function shout(string $s): string
        {
            return "namespaced:$s";
        }
    }

    function run(): array
    {
        return array_map(\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\ClassConstantArray\Helper::shout(...), ['abc']);
    }
}

?>
