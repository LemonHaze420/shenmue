param(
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
$expected = @($config.packages.files.source)
$binaries = @{}
foreach ($artifact in @(
  $expected | ForEach-Object {
    $_.Split('/')[0]
  } | Select-Object -Unique
)) {
  $manifest = Get-Content (Join-Path $InputDirectory "$artifact/binary-hashes.json") -Raw | ConvertFrom-Json
  if ($manifest.schema -ne 1 -or $manifest.commit -ne $Commit -or $manifest.comparisonCommit -ne '0000000') {
    throw "Incompatible PC build manifest: $artifact"
  }

  foreach ($binary in $manifest.binaries) {
    if ($binary.source -notin $expected -or
        !$binary.source.StartsWith("$artifact/", [StringComparison]::Ordinal) -or
        $binaries.ContainsKey($binary.source)) {
      throw "Unexpected PC binary: $($binary.source)"
    }

    foreach ($value in $binary.comparisonSha256, $binary.unsignedSha256) {
      if (!$value -or $value.Length -ne 64 -or $value.Trim('0123456789abcdef'.ToCharArray()).Length) {
        throw 'Invalid PC SHA-256'
      }
    }
    $binaries.Add($binary.source, $binary)
  }
}
if ($binaries.Count -ne $expected.Count) {
  throw 'Incomplete PC build manifests'
}

& (Join-Path $PSScriptRoot 'package-pc.ps1') `
  -InputDirectory $InputDirectory -OutputDirectory $OutputDirectory -Commit $Commit -StageOnly

$files = [Collections.Generic.SortedDictionary[string, string]]::new([StringComparer]::Ordinal)
foreach ($package in $config.packages) {
  $directory = Join-Path $OutputDirectory "packages/$($package.name)"
  foreach ($file in Get-ChildItem -LiteralPath $directory -File) {
    $files.Add(
      "$($package.name)/$($file.Name)",
      (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
    )
  }

  foreach ($file in $package.files) {
    $key = "$($package.name)/$($file.name)"
    if ($files[$key] -ne $binaries[$file.source].unsignedSha256) {
      throw "Unsigned PC binary checksum mismatch: $($file.source)"
    }
    $files[$key] = $binaries[$file.source].comparisonSha256
  }

  # Hash the template so a different release commit does not change its identity.
  $files["$($package.name)/README.txt"] = (
    Get-FileHash -LiteralPath (Join-Path $templates "README-$($package.name).txt") -Algorithm SHA256
  ).Hash.ToLowerInvariant()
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

$tag = "pc-$hash"
$tags = @(gh api "repos/$Repository/releases?per_page=100" --paginate --jq '.[].tag_name')
if ($LASTEXITCODE -ne 0) {
  throw 'Cannot read PC releases'
}

if ($tag -in $tags) {
  Write-Host 'Identical PC distribution already released.'
  return
}

if (!$Publish) {
  Write-Host "New PC release: $tag (publication disabled)."
  return
}

$pathsToSign = @(
  foreach ($package in $config.packages) {
    foreach ($file in $package.files) {
      Join-Path $OutputDirectory "packages/$($package.name)/$($file.name)"
    }
  }
)
& (Join-Path $PSScriptRoot 'sign-executables.ps1') -Files $pathsToSign

$archives = @(
  foreach ($package in $config.packages) {
    $directory = Join-Path $OutputDirectory "packages/$($package.name)"
    $paths = @(Get-ChildItem -LiteralPath $directory -File).FullName
    $archive = Join-Path $OutputDirectory "$($package.name).zip"
    Compress-Archive -LiteralPath $paths -DestinationPath $archive -Force
    $archive
  }
)

gh release create $tag @archives --repo $Repository --title "Shenmue PC ($($Commit.Substring(0, 7)))" `
  --notes-file (Join-Path $OutputDirectory 'release-notes.txt') --target $Commit --prerelease --latest=false
if ($LASTEXITCODE -ne 0) {
  throw 'PC release failed'
}
