<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\LeadingBackslash;

function run(): array
{
    return array_map('\\strlen', ['abc']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\LeadingBackslash;

function run(): array
{
    return array_map(\strlen(...), ['abc']);
}

?>
