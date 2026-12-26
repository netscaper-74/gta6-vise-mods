# Packs the release zips from build\ into dist\. Run by build.cmd.
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$dist = Join-Path $root 'dist'
New-Item -ItemType Directory -Force $dist | Out-Null

function Get-Version([string]$cpp) {
    $m = Select-String -Path $cpp -Pattern 'kVer\[\] = "([0-9A-Za-z.-]+)"' | Select-Object -First 1
    if (-not $m) { throw "no version in $cpp" }
    $m.Matches[0].Groups[1].Value
}
$aiVer = Get-Version (Join-Path $root 'AutoIndicators\AutoIndicators.cpp')
$rvVer = Get-Version (Join-Path $root 'RadioVolume\RadioVolume.cpp')
# this fork only packs the two mods it changes; the others are in LoronsoDev's own releases
# the release version: the newest "## X.Y.Z" (or "## X.Y.Z-clancy.N") in CHANGELOG.md
$relLine = Select-String -Path (Join-Path $root 'CHANGELOG.md') -Pattern '^## ([0-9]+\.[0-9]+\.[0-9]+(-[0-9A-Za-z.]+)?)' | Select-Object -First 1
if (-not $relLine) { throw "no '## X.Y.Z' section in CHANGELOG.md" }
$relVer = $relLine.Matches[0].Groups[1].Value

function New-Package([string]$name, [hashtable]$files) {
    $stage = Join-Path $root "build\stage-$name"
    if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
    foreach ($dest in $files.Keys) {
        $target = Join-Path $stage $dest
        New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
        Copy-Item (Join-Path $root $files[$dest]) $target
    }
    $zip = Join-Path $dist "$name.zip"
    if (Test-Path $zip) { Remove-Item $zip -Force }
    Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $zip
    Write-Host "  $zip"
}

$docs = @{ 'README.md' = 'README.md'; 'LICENSE.txt' = 'LICENSE'; 'THIRD-PARTY-NOTICES.md' = 'THIRD-PARTY-NOTICES.md'; 'CHANGELOG.md' = 'CHANGELOG.md' }
$ai = @{ 'plugins\AutoIndicators.asi' = 'build\AutoIndicators.asi' }
$rv = @{ 'plugins\RadioVolume.asi' = 'build\RadioVolume.asi'; 'scripts\radio_volume_ui.luau' = 'RadioVolume\radio_volume_ui.luau'; 'SpurgtFuglen-LICENSE.txt' = 'RadioVolume\SpurgtFuglen-LICENSE.txt' }

New-Package "AutoIndicators-$aiVer" ($ai + $docs)
New-Package "RadioVolume-$rvVer" ($rv + $docs)
New-Package "AutoIndicators-RadioVolume-$relVer" ($ai + $rv + $docs)
