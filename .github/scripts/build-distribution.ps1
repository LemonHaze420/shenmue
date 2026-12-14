param(
  [Parameter(Mandatory)][ValidateSet('linux-d3t', 'linux-dc')][string]$Family,
  [Parameter(Mandatory)][string]$OutputDirectory,
  [string]$Commit = $env:GITHUB_SHA,
  [string]$EventDirectory = 'build/s2-event-roundtrip',
  [int]$Jobs = 4
)

$ErrorActionPreference = 'Stop'
$config = Get-Content "$PSScriptRoot/../release/pc-packages.json" -Raw | ConvertFrom-Json
$platform, $game = $Family.Split('-')
$versions = $config.versions.$game
if (!$Commit) { throw 'Missing build commit' }
New-Item -ItemType Directory -Path $OutputDirectory | Out-Null

function Invoke-CMake {
  & wsl.exe --exec cmake @args | Out-Host
  if ($LASTEXITCODE) { throw "cmake $args failed" }
}

if ($game -eq 'dc') {
  if (!$env:SHENMUE_DC_SDK_INCLUDE) {
    $env:SHENMUE_DC_SDK_INCLUDE = [Environment]::GetEnvironmentVariable('SHENMUE_DC_SDK_INCLUDE', 'User')
  }
  if (!$env:SHENMUE_DC_SDK_INCLUDE) {
    $lib = $env:SHENMUE_DC_SDK_LIBRARY_DIR
    if (!$lib) { $lib = [Environment]::GetEnvironmentVariable('SHENMUE_DC_SDK_LIBRARY_DIR', 'User') }
    $env:SHENMUE_DC_SDK_INCLUDE = Join-Path (Split-Path $lib -Parent) 'Include'
  }
  Write-Host "::add-mask::$env:SHENMUE_DC_SDK_INCLUDE"
  Write-Host "::add-mask::$($env:SHENMUE_DC_SDK_INCLUDE.Replace('\', '/'))"
  $events = & wsl.exe --exec wslpath -a -u $EventDirectory
  if ($LASTEXITCODE -or !$events) { throw 'Cannot locate S2 event builds' }
}
$target = 'appimage'
$preset = if ($game -eq 'dc') { 'linux-dc-appimage' } else { 'linux-appimage' }
$env:SHENMUE_LINUX_DEPS = & wsl.exe --exec python3 .github/scripts/linux-deps.py $Family --jobs $Jobs
if ($LASTEXITCODE -or !$env:SHENMUE_LINUX_DEPS) { throw 'Linux dependency build failed' }
Write-Host "::add-mask::$env:SHENMUE_LINUX_DEPS"
$env:SOURCE_DATE_EPOCH = '1'
$env:WSLENV = "SHENMUE_LINUX_DEPS:SOURCE_DATE_EPOCH:CI:$env:WSLENV"
if ($game -eq 'dc') {
  if (!$env:SHENMUE_DC_SDK_INCLUDE.StartsWith('/')) {
    $env:SHENMUE_DC_SDK_INCLUDE = & wsl.exe --exec wslpath -a -u $env:SHENMUE_DC_SDK_INCLUDE
    if ($LASTEXITCODE) { throw 'Invalid SDK path' }
  }
  Write-Host "::add-mask::$env:SHENMUE_DC_SDK_INCLUDE"
  $env:WSLENV += ':SHENMUE_DC_SDK_INCLUDE'
}

$binaries = foreach ($version in $versions) {
  $name = $version.ToLowerInvariant()
  $build = "build/$Family/$version"
  $options = @('--preset', $preset, '-B', $build, "-DVERSION=$version")
  if ($version -match '^S2_DC_(JP_1001|US|EU)$') {
    $region = $Matches[1]
    $path = if ($region -eq 'JP_1001') { $events } else { "$events/$($region.ToLowerInvariant())" }
    & wsl.exe --exec python3 cmake/host/manifest.py --source-dir . --target "S2_$region" `
      --event-build $path --clang clang-17 --output "$build/modules.json" | Out-Host
    if ($LASTEXITCODE) { throw "Cannot build event manifest for $version" }
    $options += "-DSHENMUE_DC_HOST_EVENT_MANIFEST=$build/modules.json"
  }
  $comparison = @{}
  foreach ($label in '0000000', $Commit) {
    Invoke-CMake @options "-DSHENMUE_COMMIT_HASH=$label"
    Invoke-CMake --build $build --target $target --parallel $Jobs
    $files = Get-Item -LiteralPath "$build/$name.AppImage"
    if ($label -eq $Commit) { Copy-Item -LiteralPath $files.FullName -Destination $OutputDirectory }
    foreach ($file in $files) {
      $source = $file.Name
      $hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
      if ($label -eq '0000000') { $comparison[$source] = $hash }
      else { [ordered]@{ source = $source; comparisonSha256 = $comparison[$source]; unsignedSha256 = $hash } }
    }
  }
}
@{ schema = 1; commit = $Commit; comparisonCommit = '0000000'; binaries = @($binaries) } |
  ConvertTo-Json -Depth 4 | Set-Content -LiteralPath "$OutputDirectory/binary-hashes.json" -Encoding utf8
