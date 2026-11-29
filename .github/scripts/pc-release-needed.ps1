param([string]$Commit = $env:GITHUB_SHA, [string]$Repository = $env:GH_REPO)

$ErrorActionPreference = 'Stop'
$releases = gh api "repos/$Repository/releases?per_page=100" | ConvertFrom-Json
if ($LASTEXITCODE -ne 0) { throw 'Cannot read previous PC releases' }
$previous = @($releases | Where-Object { !$_.draft -and $_.tag_name -match '^pc-[0-9a-f]{40}$' }) | Select-Object -First 1
if (!$previous) { return $true }

$base = $previous.tag_name.Substring(3)
$comparison = gh api "repos/$Repository/compare/$base...$Commit" | ConvertFrom-Json
if ($LASTEXITCODE -ne 0) { throw 'Cannot compare PC release sources' }
if ($comparison.status -notin @('ahead', 'identical') -or @($comparison.files).Count -ge 300) { return $true }

$ignored = '^(docs/|config/S2_[^/]+/|tools/dc/|cmake/(Dreamcast[^/]*[.]cmake|toolchains/Dreamcast[^/]*[.]cmake|EventOverlays[.]cmake|Gcc2952Runtime[.]cmake)$|[.](gitattributes|gitignore|editorconfig|clang-format)$|[.]github/scripts/(match-s2-dc|roundtrip-events|pc-release-needed)[.]ps1$)'
foreach ($file in $comparison.files) {
  $paths = @($file.filename)
  if ($file.previous_filename) { $paths += $file.previous_filename }
  foreach ($path in $paths) {
    if ($path -match $ignored -or $path -match '[.](md|rst|adoc|pdf)$') { continue }
    if ($path -eq '.github/workflows/windows.yml' -and $file.status -eq 'modified') {
      $content = gh api "repos/$Repository/contents/.github/workflows/windows.yml?ref=$base" --jq .content
      if ($LASTEXITCODE -ne 0) { throw 'Cannot read previous PC workflow' }
      $old = [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String(($content -join ''))).Replace("`r`n", "`n")
      $current = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '../workflows/windows.yml')).Replace("`r`n", "`n")
      $jobs = '(?ms)^  (?:release-pc|data):\n.*?(?=^  [A-Za-z0-9_-]+:\n|\z)'
      if (($old -replace $jobs, '') -eq ($current -replace $jobs, '')) { continue }
    }
    return $true
  }
}
return $false
