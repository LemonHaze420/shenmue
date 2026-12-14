param(
  [Parameter(Mandatory)][ValidateSet('linux-d3t')][string]$Family,
  [Parameter(Mandatory)][string]$OutputDirectory,
  [string]$Commit = $env:GITHUB_SHA,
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

$target = 'appimage'
$preset = 'linux-appimage'
$env:SHENMUE_LINUX_DEPS = & wsl.exe --exec python3 .github/scripts/linux-deps.py $Family --jobs $Jobs
if ($LASTEXITCODE -or !$env:SHENMUE_LINUX_DEPS) { throw 'Linux dependency build failed' }
Write-Host "::add-mask::$env:SHENMUE_LINUX_DEPS"
$env:SOURCE_DATE_EPOCH = '1'
$env:WSLENV = "SHENMUE_LINUX_DEPS:SOURCE_DATE_EPOCH:CI:$env:WSLENV"

$binaries = foreach ($version in $versions) {
  $name = $version.ToLowerInvariant()
  $build = "build/$Family/$version"
  $options = @('--preset', $preset, '-B', $build, "-DVERSION=$version")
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
