param(
  [string]$Family = 'pc',
  [string]$InputDirectory = 'dist/pc',
  [string]$OutputDirectory = 'dist',

  [Parameter(Mandatory = $true)]
  [string]$Commit,

  [string]$Repository = $env:GH_REPO,
  [switch]$Publish
)

$ErrorActionPreference = 'Stop'
$templates = Join-Path $PSScriptRoot '../release'
$config = Get-Content (Join-Path $templates 'pc-packages.json') -Raw | ConvertFrom-Json
$titles = @{
  'pc' = 'Shenmue PC'
  'linux-d3t' = 'Shenmue Linux (D3T)'
  'linux-dc' = 'Shenmue Linux (Dreamcast)'
  'windows-dc' = 'Shenmue Windows (Dreamcast)'
}
if (!$titles.ContainsKey($Family)) { throw "Unknown release: $Family" }

$archives = @()
$pathsToSign = @()
$packages = @()
$notes = @()
if ($Family -eq 'pc') {
  $expected = @($config.packages.files.source)
  $artifacts = $expected | ForEach-Object { $_.Split('/')[0] } | Select-Object -Unique
} else {
  $artifacts = @('.')
  $versions = $config.versions.($Family.Split('-')[1])
  $expected = foreach ($version in $versions) {
    $name = $version.ToLowerInvariant()
    if ($Family -eq 'windows-dc') {
      $directory = Get-Item -LiteralPath "$InputDirectory/$name"
      $packages += $directory
      $hosts = @(Get-ChildItem -LiteralPath $directory.FullName -File -Filter '*-native.exe')
      if ($hosts.Count -ne 1) { throw "Expected one host executable for $version" }
      $pathsToSign += $hosts[0].FullName
      foreach ($file in Get-ChildItem -LiteralPath $directory.FullName -File -Recurse) {
        "$name/" + $file.FullName.Substring($directory.FullName.Length + 1).Replace('\', '/')
      }
    } else {
      $archives += Join-Path $InputDirectory "$name.AppImage"
      "$name.AppImage"
    }
  }
}

$binaries = @{}
foreach ($artifact in $artifacts) {
  $manifest = Get-Content (Join-Path $InputDirectory "$artifact/binary-hashes.json") -Raw | ConvertFrom-Json
  if ($manifest.schema -ne 1 -or $manifest.commit -ne $Commit -or $manifest.comparisonCommit -ne '0000000') {
    throw "Incompatible build manifest: $artifact"
  }

  foreach ($binary in $manifest.binaries) {
    if ($binary.source -notin $expected -or
        ($Family -eq 'pc' -and !$binary.source.StartsWith("$artifact/", [StringComparison]::Ordinal)) -or
        $binaries.ContainsKey($binary.source)) {
      throw "Unexpected binary: $($binary.source)"
    }

    foreach ($value in $binary.comparisonSha256, $binary.unsignedSha256) {
      if (!$value -or $value.Length -ne 64 -or $value.Trim('0123456789abcdef'.ToCharArray()).Length) {
        throw 'Invalid SHA-256'
      }
    }
    $binaries.Add($binary.source, $binary)
  }
}
if ($binaries.Count -ne $expected.Count) {
  throw 'Incomplete build manifests'
}

$files = [Collections.Generic.SortedDictionary[string, string]]::new([StringComparer]::Ordinal)
if ($Family -eq 'pc') {
  & (Join-Path $PSScriptRoot 'package-pc.ps1') `
    -InputDirectory $InputDirectory -OutputDirectory $OutputDirectory -Commit $Commit -StageOnly
  $notes = @('--notes-file', (Join-Path $OutputDirectory 'release-notes.txt'))
  foreach ($package in $config.packages) {
    $directory = Get-Item -LiteralPath "$OutputDirectory/packages/$($package.name)"
    $packages += $directory
    foreach ($file in Get-ChildItem -LiteralPath $directory.FullName -File) {
      $files.Add("$($package.name)/$($file.Name)", (Get-FileHash -LiteralPath $file.FullName).Hash.ToLowerInvariant())
    }
    foreach ($file in $package.files) {
      $key = "$($package.name)/$($file.name)"
      if ($files[$key] -ne $binaries[$file.source].unsignedSha256) { throw "Checksum mismatch: $key" }
      $files[$key] = $binaries[$file.source].comparisonSha256
      $pathsToSign += Join-Path $directory.FullName $file.name
    }
    $readme = Join-Path $templates "README-$($package.name).txt"
    $files["$($package.name)/README.txt"] = (Get-FileHash -LiteralPath $readme).Hash.ToLowerInvariant()
  }
} else {
  foreach ($key in $expected) {
    $hash = (Get-FileHash -LiteralPath (Join-Path $InputDirectory $key)).Hash
    if ($hash -ne $binaries[$key].unsignedSha256) { throw "Checksum mismatch: $key" }
    $files.Add($key, $binaries[$key].comparisonSha256)
  }
}

$text = [Text.StringBuilder]::new()
foreach ($entry in $files.GetEnumerator()) {
  [void]$text.Append($entry.Key).Append("`t").Append($entry.Value).Append("`n")
}

$sha = [Security.Cryptography.SHA256]::Create()
try {
  $hash = [BitConverter]::ToString(
    $sha.ComputeHash([Text.Encoding]::UTF8.GetBytes($text.ToString()))
  ).Replace('-', '').ToLowerInvariant()
} finally {
  $sha.Dispose()
}

$tag = "$Family-$hash"
$tags = @(gh api "repos/$Repository/releases?per_page=100" --paginate --jq '.[].tag_name')
if ($LASTEXITCODE -ne 0) {
  throw 'Cannot read releases'
}

if ($tag -in $tags) {
  Write-Host "Already released: $tag"
  return
}

if (!$Publish) {
  Write-Host "New release: $tag (publication disabled)."
  return
}

if ($pathsToSign.Count) {
  & (Join-Path $PSScriptRoot 'sign-executables.ps1') -Files $pathsToSign
}
foreach ($directory in $packages) {
  $archive = Join-Path $OutputDirectory "$($directory.Name).zip"
  Compress-Archive -Path "$($directory.FullName)/*" -DestinationPath $archive -Force
  $archives += $archive
}

gh release create $tag @archives --repo $Repository --title "$($titles[$Family]) ($($Commit.Substring(0, 7)))" `
  @notes --target $Commit --latest=false
if ($LASTEXITCODE) { throw "Release failed: $Family" }
