<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\OtherCase;

function run(): array
{
    return array_map('STRLEN', ['abc']);
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\Tests\Fixture\OtherCase;

function run(): array
{
    return array_map(\strlen(...), ['abc']);
}

?>
