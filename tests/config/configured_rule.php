<?php

declare(strict_types=1);

use IanFlanagan\RectorRules\ReplaceLiteralCallablesWithFirstClassCallables\ReplaceLiteralCallablesWithFirstClassCallablesRector;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
    ->withRules([ReplaceLiteralCallablesWithFirstClassCallablesRector::class]);
