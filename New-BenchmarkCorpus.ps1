param(
    [ValidateSet(100, 1000)]
    [int]$DocumentCount = 100,
    [string]$Destination = "./benchmark-$DocumentCount"
)
$ErrorActionPreference = 'Stop'
$destinationPath = (New-Item -ItemType Directory -Path $Destination -Force).FullName
$documentsPath = (New-Item -ItemType Directory -Path (Join-Path $destinationPath docs) -Force).FullName
$alphabet = 'abcdefghijklmnopqrstuvwxyz'
$vocabulary = foreach ($first in $alphabet.ToCharArray()) {
    foreach ($second in $alphabet.ToCharArray()) {
        "lex$first$second"
    }
}
$energy = @(1, 2, 3, 12, 24, 36, 48, 60, 72, 84)
$botany = @(4, 25, 75)
$reports = [Collections.Generic.List[int]]::new()
$paths = foreach ($id in 1..$DocumentCount) {
    $header = if ($id -in $energy) {
        'Solar panels charge a battery. Solar storage lets the battery supply power overnight.'
    } elseif ($id -in $botany) {
        'Orchid roots need airflow. Grow the orchid in bark and water sparingly.'
    } elseif ($id -in @(5, 6)) {
        'Solar Solar Solar Battery Battery Battery. These are product names for paint colors.'
    } else {
        'General reference entry with background material.'
    }
    if ($id % 4 -ne 0) {
        $header += ' This report records observations.'
        $reports.Add($id)
    }
    $background = for ($position = 0; $position -lt 160; ++$position) {
        $vocabulary[($id * 31 + $position * 17) % $vocabulary.Count]
    }
    $name = 'document-{0:D4}.txt' -f $id
    $content = $header + ' ' + ($background -join ' ')
    Set-Content -LiteralPath (Join-Path $documentsPath $name) -Encoding ascii -Value $content
    "docs/$name"
}
Set-Content -LiteralPath (Join-Path $destinationPath collection.txt) -Value $paths -Encoding ascii
$queries = @(
    "Solar battery SOLAR!`t$($energy -join ' ')"
    "orchid`t$($botany -join ' ')"
    "report`t$($reports -join ' ')"
    "volcanology`t"
)
Set-Content -LiteralPath (Join-Path $destinationPath judgments.tsv) -Value $queries -Encoding ascii
