<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EnumStaticMethod;

enum Suit: string
{
    case Hearts = 'h';
}

function run(): array
{
    return array_map([Suit::class, 'from'], ['h']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EnumStaticMethod;

enum Suit: string
{
    case Hearts = 'h';
}

function run(): array
{
    return array_map(\IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\EnumStaticMethod\Suit::from(...), ['h']);
}

?>
