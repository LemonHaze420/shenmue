param(
  [string]$BuildDirectory = 'build/s2-dc',
  [Alias('EventBuildDirectory')][string]$CompilerBuildDirectory = 'build/s2-dc-compiler',
  [string]$HostCompiler = $env:SHENMUE_EVENT_HOST_CC,
  [string]$ToolchainRoot = $env:SHENMUE_DC_TOOLCHAIN_ROOT,
  [string]$SdkDirectory = $env:SHENMUE_DC_SDK_LIBRARY_DIR,
  [string]$SysrofLibraries = $env:SHENMUE_DC_SYSROF_LIBRARIES
)

$ErrorActionPreference = 'Stop'

function ConvertTo-WslPath([string]$path) {
  if ($path.StartsWith('/')) { return $path }
  $converted = & wsl.exe --exec wslpath -a -u $path
  if ($LASTEXITCODE -ne 0 -or !$converted) { throw "Cannot resolve WSL path: $path" }
  return $converted.Trim()
}

if (!$ToolchainRoot) { $ToolchainRoot = [Environment]::GetEnvironmentVariable('SHENMUE_DC_TOOLCHAIN_ROOT', 'User') }
if (!$SdkDirectory) { $SdkDirectory = [Environment]::GetEnvironmentVariable('SHENMUE_DC_SDK_LIBRARY_DIR', 'User') }
if (!$SysrofLibraries) { $SysrofLibraries = [Environment]::GetEnvironmentVariable('SHENMUE_DC_SYSROF_LIBRARIES', 'User') }
if (!$SysrofLibraries) { throw 'Set SHENMUE_DC_SYSROF_LIBRARIES to cri_adxn593=<path>;naomi=<path>;nlobj=<path> using WSL paths' }
foreach ($entry in $SysrofLibraries.Split(';')) {
  if ($entry -match '^[^=]+=(.+)$') { Write-Host "::add-mask::$($Matches[1])" }
}
$hostRoot = $env:SHEN_ROOT
if (!$hostRoot) { $hostRoot = [Environment]::GetEnvironmentVariable('SHEN_ROOT', 'User') }
if (!$hostRoot) { throw 'SHEN_ROOT is not configured' }
if (!$ToolchainRoot) { throw 'SHENMUE_DC_TOOLCHAIN_ROOT is not configured' }
if (!$SdkDirectory) { throw 'SHENMUE_DC_SDK_LIBRARY_DIR is not configured (external Katana GNU archives)' }
if (!$HostCompiler) { $HostCompiler = [Environment]::GetEnvironmentVariable('SHENMUE_EVENT_HOST_CC', 'User') }

. "$PSScriptRoot/dc-cache.ps1"
$stamp = Get-DcToolchainStamp @($HostCompiler, $ToolchainRoot, $SdkDirectory, $CompilerBuildDirectory)
Reset-DcBuildCache $stamp @($BuildDirectory, $CompilerBuildDirectory)

$source = ConvertTo-WslPath $PWD.ProviderPath
$work = (New-Item -ItemType Directory -Force $BuildDirectory).FullName
foreach ($name in 'jp', 'gamejam', 'us', 'eu') {
  Remove-Item -LiteralPath (Join-Path $work "s2-$name-dc-match.svg") -Force -ErrorAction SilentlyContinue
}
Remove-Item -LiteralPath (Join-Path $work 'results.json') -Force -ErrorAction SilentlyContinue
$cache = ConvertTo-WslPath $work
$compiler = ConvertTo-WslPath (New-Item -ItemType Directory -Force $CompilerBuildDirectory).FullName
$toolchain = ConvertTo-WslPath $ToolchainRoot
$sdk = ConvertTo-WslPath $SdkDirectory
$discRoot = Join-Path $hostRoot '../../output/orig_iso/DC'
$python = "$cache/python/bin/python"
& wsl.exe --exec python3 -m venv "$cache/python"
if ($LASTEXITCODE -ne 0) { throw 'Cannot prepare the DC build Python environment' }
& wsl.exe --exec $python -m pip install --disable-pip-version-check -r "$source/tools/dc/requirements.txt"
if ($LASTEXITCODE -ne 0) { throw 'Cannot install the pinned DC build dependencies' }

$compilerArguments = @('-S', $source, '-B', $compiler, '-G', 'Unix Makefiles',
  '-DSHENMUE_BUILD_S2_DC_COMPILER=ON', "-DSHENMUE_DC_TOOLCHAIN_ROOT=$toolchain")
if ($HostCompiler) { $compilerArguments += "-DSHENMUE_EVENT_HOST_CC=$HostCompiler" }
& wsl.exe --exec cmake @compilerArguments
if ($LASTEXITCODE -ne 0) { throw 'Resident compiler configuration failed' }
& wsl.exe --exec cmake --build $compiler --target shenmue_event_gcc shenmue_event_newlib shenmue_event_runtime_gcc shenmue_event_newlib_190 --parallel ([Environment]::ProcessorCount)
if ($LASTEXITCODE -ne 0) { throw 'Resident compiler build failed' }

$sets = @(
  @{ name = 'gamejam'; label = 'S2 JP GameJam'; target = 'S2_JP_GAMEJAM'; input = 'Shenmue II Game Jam (JP) (Apr 11, 2001 prototype) Disc 1/Shenmue2.GDI' },
  @{ name = 'jp'; label = 'S2 JP v1.001'; target = 'S2_JP_1001'; input = 'binaries/S2_DC_D1_JP_1ST_READ.BIN' },
  @{ name = 'us'; label = 'S2 US v0.991'; target = 'S2_US'; input = 'Shenmue II US v0.991/DISC 1/1ST_READ.BIN' },
  @{ name = 'eu'; label = 'S2 EU v1.001'; target = 'S2_EU'; input = 'Shenmue II v1.001/DISC 1/1ST_READ.BIN' }
)
function Write-MatchBadge($set, [string]$value, [string]$color) {
  $label = "$($set.label) (Main)"
  $width = 260
  $svg = @"
<svg xmlns="http://www.w3.org/2000/svg" width="$width" height="20" role="img" aria-label="${label}: $value">
<rect width="185" height="20" fill="#555"/><rect x="185" width="75" height="20" fill="$color"/>
<g fill="#fff" text-anchor="middle" font-family="Verdana,DejaVu Sans,sans-serif" font-size="11">
<text x="92.5" y="14">$label</text><text x="222.5" y="14">$value</text></g></svg>
"@
  [IO.File]::WriteAllText((Join-Path $work "s2-$($set.name)-dc-match.svg"), $svg + "`n", (New-Object Text.UTF8Encoding $false))
}
function ConvertTo-ShellWord([string]$value) { "'" + $value.Replace("'", "'\''") + "'" }
$jobs = [Math]::Max(2, [int][Math]::Ceiling([Environment]::ProcessorCount / $sets.Count))
foreach ($set in $sets) {
  $target = $set.target
  $set.directory = (New-Item -ItemType Directory -Force (Join-Path $work $target)).FullName
  $set.report = Join-Path $set.directory 'matching/image.json'
  Remove-Item -LiteralPath (Join-Path $work "s2-$($set.name)-dc-match.svg") -Force -ErrorAction SilentlyContinue
  Remove-Item -LiteralPath $set.report -Force -ErrorAction SilentlyContinue
  try {
    $build = ConvertTo-WslPath $set.directory
    $reference = ConvertTo-WslPath (Resolve-Path -LiteralPath (Join-Path $discRoot $set.input)).Path
    $arguments = @('-S', $source, '-B', $build, '-G', 'Unix Makefiles',
      "-DCMAKE_TOOLCHAIN_FILE=$source/cmake/toolchains/DreamcastS2.cmake", '-DCMAKE_BUILD_TYPE=Release',
      "-DPython3_EXECUTABLE=$python", "-DSHENMUE_DC_TARGET=$target",
      "-DSHENMUE_DC_TOOLCHAIN_ROOT=$toolchain", "-DSHENMUE_DC_SDK_LIBRARY_DIR=$sdk",
      "-DSHENMUE_DC_GCC2952_DIR=$compiler/event-gcc/src/shenmue_event_gcc-build/gcc",
      "-DSHENMUE_DC_GXX2952_SOURCE=$compiler/event-gcc/src/shenmue_event_gxx_source",
      "-DSHENMUE_DC_NEWLIB_SOURCE=$compiler/event-newlib/src/shenmue_event_newlib/newlib/libc",
      "-DSHENMUE_EVENT_RUNTIME_TOOLCHAIN_CACHE=$compiler",
      "-DSHENMUE_DC_SYSROF_LIBRARIES=$SysrofLibraries", "-DSHENMUE_DC_MATCH_REFERENCE=$reference")
    $configure = (@('cmake') + $arguments | ForEach-Object { ConvertTo-ShellWord $_ }) -join ' '
    $compile = (@('cmake', '--build', $build, '--target', 'shenmue2_dc_report', '--parallel', "$jobs") | ForEach-Object { ConvertTo-ShellWord $_ }) -join ' '
    $script = "$configure > $(ConvertTo-ShellWord "$build/configure.log") 2>&1 || exit 2`n" +
      "$compile > $(ConvertTo-ShellWord "$build/build.log") 2>&1 || exit 3`n"
    [IO.File]::WriteAllText((Join-Path $set.directory 'match.sh'), $script, (New-Object Text.UTF8Encoding $false))
    $set.process = Start-Process -FilePath wsl.exe -ArgumentList "--exec sh `"$build/match.sh`"" -NoNewWindow -PassThru
    $null = $set.process.Handle
    Write-Host "[s2-dc] $target started"
  } catch {
    $set.error = $_.Exception.Message
  }
}
$results = @()
foreach ($set in $sets) {
  $target = $set.target
  $report = $set.report
  try {
    if ($set.error) { throw $set.error }
    $set.process.WaitForExit()
    $status = $set.process.ExitCode
    if ($status -ne 0) {
      $log = Join-Path $set.directory $(if ($status -eq 2) { 'configure.log' } else { 'build.log' })
      if (Test-Path -LiteralPath $log) {
        Write-Host "[s2-dc] $target log tail ($log):"
        Get-Content -LiteralPath $log -Tail 40 | ForEach-Object { Write-Host "  $_" }
      }
      if ($status -eq 2) { throw 'Configuration failed' }
      throw 'Executable build failed'
    }
    $data = Get-Content -LiteralPath $report -Raw | ConvertFrom-Json
    if (!$data.reference_sha256 -or $data.actual_size -ne $data.expected_size -or $data.masked_bytes -ne 0 -or !$data.game_functions.total) {
      throw 'Invalid executable comparison report'
    }
    $game = $data.game_functions
    $results += [PSCustomObject]@{ target = $target; exact = $game.exact; total = $game.total;
      file_percent = $data.file_percent; bytes = $data.equal_bytes;
      size = [Math]::Max($data.expected_size, $data.actual_size); match = $data.match; error = $null }
    Write-MatchBadge $set ("{0:F2}%" -f [double]$data.file_percent) "#007ec6"
    Write-Host "[s2-dc] $target file $($data.file_percent)%; compiled and linked; $($game.exact)/$($game.total) game functions byte-exact"
  } catch {
    Write-MatchBadge $set "failed" "#e05d44"
    $results += [PSCustomObject]@{ target = $target; error = $_.Exception.Message }
    Write-Host "[s2-dc] $target failed: $($_.Exception.Message)"
  }
}
$results | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $work 'results.json') -Encoding UTF8
if (@($results | Where-Object { $_.error }).Count) { throw 'S2 Dreamcast build or comparison failed' }
$global:LASTEXITCODE = 0
