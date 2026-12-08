$ErrorActionPreference = 'Stop'
$work = (New-Item -ItemType Directory -Force 'build/windows-capture/scenarios/roundtrip').FullName
$report = Join-Path $work 'results.json'
$manifest = Join-Path $work 'sync-files.txt'
$labels = [ordered]@{
  s1 = 'S1 PC'
  's1-jp' = 'S1 JP v1.007'
  's1-us' = 'S1 USA v1.003'
  's1-eu' = 'S1 EU v1.001'
  ws = 'WS JP'
}
Remove-Item $report, $manifest -Force -ErrorAction SilentlyContinue
foreach ($set in $labels.Keys) {
  Remove-Item "$work/$set-roundtrip.svg" -Force -ErrorAction SilentlyContinue
}
$results = [Collections.Generic.List[object]]::new()
$updates = [Collections.Generic.List[object]]::new()
$inputs = [Collections.Generic.List[object]]::new()
$counts = @{}
foreach ($set in $labels.Keys) { $counts[$set] = 0 }
$total = 0
$complete = $false

$roundTrip = {
  param($scriptInput, [string]$work)
  $ErrorActionPreference = 'Stop'
  function Invoke-Scn3([string]$compiler, [string[]]$arguments, [string]$log) {
    $quoted = @($arguments | ForEach-Object { '"{0}"' -f $_ })
    $start = [Diagnostics.ProcessStartInfo]::new()
    $start.FileName = $compiler
    $start.Arguments = $quoted -join ' '
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    $process = [Diagnostics.Process]::new()
    try {
      $process.StartInfo = $start
      if (!$process.Start()) { throw 'Cannot start scenario compiler' }
      $stdout = $process.StandardOutput.ReadToEndAsync()
      $stderr = $process.StandardError.ReadToEndAsync()
      $process.WaitForExit()
      [IO.File]::WriteAllText("$log.log", $stdout.Result)
      [IO.File]::WriteAllText("$log.err.log", $stderr.Result)
      if ($process.ExitCode -ne 0) { throw "SCN3 failed: $log (exit $($process.ExitCode))" }
    } finally {
      $process.Dispose()
    }
  }
  $relative = $scriptInput.relative
  $stage = if ($scriptInput.map) { 'extract' } else { 'export' }
  $outcome = @{ success = $false; stage = $stage; error = $null; source = $null; header = $null }
  try {
    $directory = (New-Item -ItemType Directory -Force (Join-Path $work "$($scriptInput.game)/$(Split-Path $relative)")).FullName
    $source = Join-Path $directory "$($scriptInput.name).c"
    $header = Join-Path $directory "$($scriptInput.name).h"
    $rebuilt = Join-Path $directory "$($scriptInput.name).rebuilt.scn"
    $original = $scriptInput.file.FullName
    $outcome.source = $source
    $outcome.header = $header
    Remove-Item $source, $header, $rebuilt -Force -ErrorAction SilentlyContinue
    if ($scriptInput.map) {
      $original = Join-Path $directory "$($scriptInput.name).scn"
      Remove-Item $original -Force -ErrorAction SilentlyContinue
      Invoke-Scn3 $scriptInput.compiler @($scriptInput.file.FullName, '--extract-scn3', $original) (Join-Path $directory "$($scriptInput.name).extract")
    }
    $outcome.stage = 'export'
    Invoke-Scn3 $scriptInput.compiler @($original, '-I', $scriptInput.include, '--export-c', $source) (Join-Path $directory "$($scriptInput.name).export")
    if (!(Test-Path $source) -or !(Test-Path $header)) { throw 'Generated scenario source is missing' }
    $outcome.stage = 'compile'
    Invoke-Scn3 $scriptInput.compiler @($source, '-I', $scriptInput.include, '--target', $scriptInput.target, '--emit', $scriptInput.emit, '-o', $rebuilt) `
      (Join-Path $directory "$($scriptInput.name).compile")
    if (!(Test-Path $rebuilt)) { throw 'Rebuilt scenario is missing' }
    $outcome.stage = 'compare'
    if (![Linq.Enumerable]::SequenceEqual([IO.File]::ReadAllBytes($original), [IO.File]::ReadAllBytes($rebuilt))) {
      throw "SCN3 round-trip mismatch: $($scriptInput.name)"
    }
    $outcome.stage = 'complete'
    $outcome.success = $true
  } catch {
    $outcome.error = $_.Exception.Message
  }
  return $outcome
}

function ConvertTo-WslPath([string]$path) {
  $converted = & wsl.exe --exec wslpath -a -u $path
  if ($LASTEXITCODE -ne 0 -or !$converted) { throw 'Cannot resolve scenario input path' }
  return $converted.Trim()
}

try {
  cmake --build build/windows-capture --config Release --target scn3cc tacextract motextract --parallel ([Environment]::ProcessorCount)
  if ($LASTEXITCODE -ne 0) { throw 'Scenario tool build failed' }
  cmake --build build/ws-capture --config Release --target scn3cc --parallel ([Environment]::ProcessorCount)
  if ($LASTEXITCODE -ne 0) { throw 'WS scenario compiler build failed' }
  $build = (Resolve-Path 'build/windows-capture').Path
  $include = (Resolve-Path 'src/s1').Path
  $compiler = Join-Path $build 'tools/scn3/Release/scn3cc.exe'
  $arguments = @('-DMODE=assets', "-DSOURCE_DIR=$include/scenario", "-DSOURCE_ROOT=$include",
    "-DWORK_DIR=$build/scenarios", "-DGAME_ROOT=$env:SHEN_STEAM_ROOT/sm1",
    "-DCATALOGUE=$PWD/reference/filename_database.json", "-DEXTRACTOR=$build/tools/archive/Release/tacextract.exe",
    "-DMOTION=$build/tools/motion/Release/motextract.exe", '-P', 'cmake/BuildScenarios.cmake')
  & cmake @arguments
  if ($LASTEXITCODE -ne 0) { throw 'Scenario asset extraction failed' }
  $scripts = @(Get-ChildItem 'src/s1/scenario' -Recurse -File -Filter '*.scn' |
    Where-Object { $_.Name -notlike '*.rebuilt.scn' } | Sort-Object FullName)
  if (!$scripts.Count) { throw 'No S1 SCN3 scripts found' }
  $counts.s1 = $scripts.Count
  foreach ($file in $scripts) {
    $inputs.Add(@{ game = 's1'; set = 's1'; file = $file; name = $file.BaseName; include = $include; compiler = $compiler;
      relative = $file.FullName.Substring($include.Length + 1); map = $false; target = 'pc'; emit = 'vm' })
  }
  $hostRoot = $env:SHEN_ROOT
  if (!$hostRoot) { $hostRoot = [Environment]::GetEnvironmentVariable('SHEN_ROOT', 'User') }
  if (!$hostRoot) { throw 'SHEN_ROOT is not configured' }
  $discRoot = Join-Path $hostRoot '../../output/orig_iso'
  $extractor = ConvertTo-WslPath (Join-Path $PWD.ProviderPath 'tools/dc/extract_scenarios.py')
  foreach ($region in 'jp', 'us', 'eu') {
    $set = "s1-$region"
    foreach ($disc in 1..3) {
      if ($region -eq 'jp' -and $disc -eq 1) {
        $archive = 'shenmue_-_ichishou_yokosuka_v1.007_(jp)(disc_1_of_4).zip'
      } elseif ($region -eq 'jp') {
        $archive = "DC/Shenmue I/JP/Shenmue - Ichishou Yokosuka (Japan) (Disc $disc).zip"
      } elseif ($region -eq 'us') {
        $archive = "DC/US Shenmue/Shenmue (USA) (Disc $disc).zip"
      } else {
        $archive = "DC/Shenmue I/RETAIL/Shenmue (Europe) (En,Fr,De,Es) (Disc $disc).zip"
      }
      $archive = (Resolve-Path -LiteralPath (Join-Path $discRoot $archive)).Path
      $reference = (New-Item -ItemType Directory -Force "$work/reference/$set/disc$disc").FullName
      $inventory = Join-Path $reference 'scenario-manifest.json'
      Remove-Item -LiteralPath $inventory -Force -ErrorAction SilentlyContinue
      Write-Host "[scenario] $($labels[$set]) extracting disc $disc"
      & wsl.exe --exec python3 $extractor (ConvertTo-WslPath $archive) (ConvertTo-WslPath $reference)
      if ($LASTEXITCODE -ne 0) { throw 'Dreamcast scenario extraction failed' }
      $entries = @((Get-Content -LiteralPath $inventory -Raw | ConvertFrom-Json).scenarios)
      $expected = @(44, 42, 50)[$disc - 1]
      if ($entries.Count -ne $expected) { throw "Expected $expected scenarios on $set disc $disc" }
      foreach ($entry in $entries) {
        if ($entry.name -notmatch '^[A-Za-z0-9_]+$' -or $entry.path -match '(^/|\\|(^|/)\.\.?(/|$))') {
          throw 'Invalid extracted scenario path'
        }
        $file = Get-Item -LiteralPath (Join-Path $reference $entry.path)
        if ((Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash -ne $entry.sha256) {
          throw 'Extracted scenario hash differs from its manifest'
        }
        $inputs.Add(@{ game = 's1'; set = $set; file = $file; name = $entry.name; include = $include; compiler = $compiler;
          relative = "scenario/dc/$region/disc$disc/$($entry.name).scn"; map = $false; target = 'dc';
          emit = $(if ($entry.native) { 'sh4' } else { 'vm' }) })
      }
      $counts[$set] += $entries.Count
    }
  }
  $wsInclude = (New-Item -ItemType Directory -Force 'src/ws').FullName
  $wsCompiler = (Resolve-Path 'build/ws-capture/tools/scn3/Release/scn3cc.exe').Path
  $banks = @(Get-ChildItem (Join-Path $env:SHEN_WS_ROOT 'motion') -File -Filter '*.bin' | Sort-Object Name)
  if (!$banks.Count) { throw 'No WS motion banks found' }
  $motionDirectory = (New-Item -ItemType Directory -Force (Join-Path $wsInclude 'motion')).FullName
  foreach ($bank in $banks) {
    $target = Join-Path $motionDirectory ($bank.Name.ToLowerInvariant())
    $header = [IO.Path]::ChangeExtension($target, '.h')
    if (!(Test-Path $target)) { Copy-Item -LiteralPath $bank.FullName -Destination $target }
    if (!(Test-Path $header)) {
      & "$build/tools/motion/Release/motextract.exe" $target
      if ($LASTEXITCODE -ne 0) { throw "WS motion header generation failed: $($bank.Name)" }
    }
  }
  $scene = (Resolve-Path (Join-Path $env:SHEN_WS_ROOT 'scene')).Path
  $maps = @(Get-ChildItem $scene -Recurse -File -Filter 'MAPINFO.BIN' | Sort-Object FullName)
  if (!$maps.Count) { throw 'No WS MAPINFO files found' }
  $counts.ws = $maps.Count
  $names = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
  foreach ($file in $maps) {
    $relative = $file.FullName.Substring($scene.Length + 1).Replace('\', '/')
    if ($relative -notmatch '^([0-9]{2})/([A-Za-z0-9_]+)/MAPINFO\.BIN$') { throw "Unexpected WS map path: $relative" }
    $name = "act$($Matches[1])_$($Matches[2].ToLowerInvariant())"
    if (!$names.Add($name)) { throw "Duplicate WS scenario name: $name" }
    $inputs.Add(@{ game = 'ws'; set = 'ws'; file = $file; name = $name; include = $wsInclude; compiler = $wsCompiler;
      relative = "scenario/$name.scn"; map = $true; target = 'pc'; emit = 'vm' })
  }
  $total = $inputs.Count
  $pool = [RunspaceFactory]::CreateRunspacePool(1, [Environment]::ProcessorCount)
  $pool.Open()
  $pending = foreach ($scriptInput in $inputs) {
    $shell = [PowerShell]::Create()
    $shell.RunspacePool = $pool
    [void]$shell.AddScript($roundTrip).AddArgument($scriptInput).AddArgument($work)
    @{ input = $scriptInput; shell = $shell; handle = $shell.BeginInvoke() }
  }
  foreach ($job in $pending) {
    $scriptInput = $job.input
    $relative = $scriptInput.relative
    try {
      $outcome = @($job.shell.EndInvoke($job.handle))[0]
      if (!$outcome) { throw 'Scenario round-trip returned no result' }
    } catch {
      $outcome = @{ success = $false; stage = 'run'; error = $_.Exception.Message }
    } finally {
      $job.shell.Dispose()
    }
    if (!$outcome.success) {
      $results.Add(@{ game = $scriptInput.game; set = $scriptInput.set; script = $relative;
        target = $scriptInput.target; emit = $scriptInput.emit; success = $false; stage = $outcome.stage; error = $outcome.error })
      Write-Host "[scenario] $($scriptInput.game)/$relative failed ($($outcome.stage)): $($outcome.error)"
      continue
    }
    $source = $outcome.source
    $header = $outcome.header
    $results.Add(@{ game = $scriptInput.game; set = $scriptInput.set; script = $relative;
      target = $scriptInput.target; emit = $scriptInput.emit; success = $true; stage = 'complete' })
    Write-Host "[scenario] $($scriptInput.game)/$relative successfully round-tripped"
    if ($scriptInput.target -ne 'pc' -or $scriptInput.emit -ne 'vm') { continue }
    $targetDirectory = Join-Path $scriptInput.include (Split-Path $relative)
    $target = Join-Path $targetDirectory "$($scriptInput.name).c"
    $alternate = Join-Path $targetDirectory "$($scriptInput.name).scn.c"
    $override = $false
    foreach ($candidate in @($target, $alternate)) {
      if ((Test-Path $candidate) -and (Get-Content -LiteralPath $candidate -TotalCount 1) -match '^\s*//\s*override\s*$') {
        $override = $true
      }
    }
    if ($override) { continue }
    if (Test-Path $alternate) { $target = $alternate }
    $updates.Add(@{ source = $source; target = $target })
    $updates.Add(@{ source = $header; target = (Join-Path $targetDirectory "$($scriptInput.name).h") })
  }
  $pool.Close()
  $complete = $true
} finally {
  $successful = @($results | Where-Object { $_.success }).Count
  $games = @{}
  foreach ($game in $labels.Keys) {
    $gameResults = @($results | Where-Object { $_.set -eq $game })
    $gameTotal = $counts[$game]
    $gameSuccessful = @($gameResults | Where-Object { $_.success }).Count
    $gameComplete = $gameTotal -gt 0 -and $gameResults.Count -eq $gameTotal
    $percentage = $null
    $value = 'not available'
    $colour = '#9f9f9f'
    if ($gameComplete) {
      $percentage = 100.0 * $gameSuccessful / $gameTotal
      $value = $percentage.ToString('0.##', [Globalization.CultureInfo]::InvariantCulture) + '%'
      $colour = if ($gameSuccessful -eq $gameTotal) { '#4c1' } else { '#e05d44' }
    }
    $games[$game] = @{ successful = $gameSuccessful; total = $gameTotal; failed = $gameTotal - $gameSuccessful;
      percentage = $percentage; complete = $gameComplete }
    $label = $labels[$game]
    $title = "$label (Events): $value ($gameSuccessful/$gameTotal)"
    $svg = @"
<svg xmlns="http://www.w3.org/2000/svg" width="280" height="20" role="img" aria-label="$title">
  <title>$title</title>
  <rect width="280" height="20" rx="3" fill="#555"/>
  <path fill="$colour" d="M200 0h77q3 0 3 3v14q0 3-3 3h-77z"/>
  <g fill="#fff" text-anchor="middle" font-family="Verdana,DejaVu Sans,sans-serif" font-size="11">
    <text x="100" y="14">$label (Events)</text><text x="240" y="14">$value</text>
  </g>
</svg>
"@
    [IO.File]::WriteAllText((Join-Path $work "$game-roundtrip.svg"), $svg.Replace("`r`n", "`n") + "`n", [Text.UTF8Encoding]::new($false))
    Write-Host "$label SCN3 round-trips: $gameSuccessful/$gameTotal ($value)"
  }
  @{ successful = $successful; total = $total; failed = $total - $successful; complete = $complete;
    games = $games; results = @($results.ToArray()) } | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath $report -Encoding UTF8
}
if (!$complete -or $successful -ne $total) { throw "$($total - $successful) of $total SCN3 round-trips failed" }
foreach ($update in $updates) {
  if (!(Test-Path $update.source)) { throw 'Generated scenario source is missing' }
}
$paths = foreach ($update in $updates) {
  New-Item -ItemType Directory -Force (Split-Path $update.target) | Out-Null
  Copy-Item -LiteralPath $update.source -Destination $update.target -Force
  $update.target.Substring($PWD.Path.Length + 1).Replace('\', '/')
}
@($paths) | Set-Content -LiteralPath $manifest -Encoding UTF8
