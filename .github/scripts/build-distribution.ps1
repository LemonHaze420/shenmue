param(
  [Parameter(Mandatory)][ValidateSet('linux-d3t', 'linux-dc', 'windows-dc')][string]$Family,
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
  if ($platform -eq 'windows') { & cmake @args | Out-Host }
  else { & wsl.exe --exec cmake @args | Out-Host }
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
if ($platform -eq 'windows') {
  $preset = 'windows-dc'
  $target = 'dc-host'
  $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
  $vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
  if (!$vs) { throw 'Visual Studio x86 tools not found' }
  if (!$env:VCPKG_ROOT) { $env:VCPKG_ROOT = $env:VCPKG_INSTALLATION_ROOT }
  if (!$env:VCPKG_ROOT) { throw 'Set VCPKG_ROOT to the vcpkg installation' }
  $env:VCPKG_ROOT = $env:VCPKG_ROOT.Replace('\', '/')
  & "$vs\Common7\Tools\Launch-VsDevShell.ps1" -Arch x86 -HostArch amd64 -SkipAutomaticLocation
  $env:PATH = "$env:ProgramFiles\LLVM\bin;$env:ProgramFiles\CMake\bin;$env:PATH"
} else {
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
}

$binaries = foreach ($version in $versions) {
  $name = $version.ToLowerInvariant()
  $build = "build/$Family/$version"
  $options = @('--preset', $preset, '-B', $build, "-DVERSION=$version")
  if ($game -eq 'dc') { $options += '-DSHENMUE_DC_MODS=ON' }
  if ($version -match '^S2_DC_(JP_1001|US|EU)$') {
    $region = $Matches[1]
    $path = if ($region -eq 'JP_1001') { $events } else { "$events/$($region.ToLowerInvariant())" }
    & wsl.exe --exec python3 cmake/host/manifest.py --source-dir . --target "S2_$region" `
      --event-build $path --clang clang-17 --output "$build/modules.json" | Out-Host
    if ($LASTEXITCODE) { throw "Cannot build event manifest for $version" }
    $options += "-DSHENMUE_DC_HOST_EVENT_MANIFEST=$build/modules.json"
  }
  if ($platform -eq 'windows' -and $version.StartsWith('S2_')) { $options += "-DSHENMUE_DC_HOST_EVENT_JOBS=$Jobs" }
  $comparison = @{}
  foreach ($label in '0000000', $Commit) {
    Invoke-CMake @options "-DSHENMUE_COMMIT_HASH=$label"
    Invoke-CMake --build $build --target $target --parallel $Jobs
    if ($platform -eq 'windows') {
      $stage = if ($label -eq '0000000') { "$build/compare" } else { "$OutputDirectory/$name" }
      Invoke-CMake --install $build --prefix $stage --component dc-host
      $root = (Get-Item -LiteralPath $stage).FullName
      $files = Get-ChildItem -LiteralPath $root -File -Recurse
    } else {
      $files = Get-Item -LiteralPath "$build/$name.AppImage"
      if ($label -eq $Commit) { Copy-Item -LiteralPath $files.FullName -Destination $OutputDirectory }
    }
    foreach ($file in $files) {
      $source = $file.Name
      if ($platform -eq 'windows') { $source = "$name/" + $file.FullName.Substring($root.Length + 1).Replace('\', '/') }
      $hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
      if ($label -eq '0000000') { $comparison[$source] = $hash }
      else { [ordered]@{ source = $source; comparisonSha256 = $comparison[$source]; unsignedSha256 = $hash } }
    }
  }
}
@{ schema = 1; commit = $Commit; comparisonCommit = '0000000'; binaries = @($binaries) } |
  ConvertTo-Json -Depth 4 | Set-Content -LiteralPath "$OutputDirectory/binary-hashes.json" -Encoding utf8
