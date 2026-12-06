param(
  [string]$InputDirectory = 'dist/pc',
  [string]$OutputDirectory = 'dist',

  [Parameter(Mandatory = $true)]
  [ValidatePattern('^[0-9a-fA-F]{40}$')]
  [string]$Commit,

  [switch]$StageOnly
)

$ErrorActionPreference = 'Stop'
$templates = Join-Path $PSScriptRoot '../release'
$config = Get-Content (Join-Path $templates 'pc-packages.json') -Raw | ConvertFrom-Json
$packages = $config.packages

foreach ($package in $packages) {
  foreach ($file in $package.files) {
    $source = $file.source
    if (!(Test-Path -LiteralPath (Join-Path $InputDirectory $source) -PathType Leaf)) {
      throw "Missing PC binary: $source"
    }
  }

  foreach ($runtime in $package.runtimes) {
    if (!(Test-Path -LiteralPath (Join-Path $InputDirectory $runtime) -PathType Leaf)) {
      throw "Missing PC runtime: $runtime"
    }
  }

  foreach ($artifact in $package.Notices) {
    if (!(Test-Path -LiteralPath (Join-Path $InputDirectory "$artifact/THIRD_PARTY_NOTICES.txt") -PathType Leaf)) {
      throw "Missing third-party notices: $artifact"
    }
  }
}

$loaderDirectory = Join-Path $OutputDirectory 'asi-loader'
New-Item -ItemType Directory -Force $loaderDirectory | Out-Null
$loaderArchive = Join-Path $loaderDirectory $config.loader.asset
if (!(Test-Path -LiteralPath $loaderArchive)) {
  gh release download $config.loader.tag --repo $config.loader.repository `
    --pattern $config.loader.asset --dir $loaderDirectory
  if ($LASTEXITCODE -ne 0) {
    throw 'ASI loader download failed'
  }
}

if ((Get-FileHash -LiteralPath $loaderArchive -Algorithm SHA256).Hash -ne $config.loader.sha256) {
  throw 'ASI loader checksum mismatch'
}

Expand-Archive -LiteralPath $loaderArchive -DestinationPath $loaderDirectory -Force

$notes = @()
foreach ($package in $packages) {
  $name = $package.Name
  $directory = Join-Path $OutputDirectory "packages/$name"
  if (Test-Path -LiteralPath $directory) {
    Remove-Item -LiteralPath $directory -Recurse -Force
  }
  New-Item -ItemType Directory -Force $directory | Out-Null

  foreach ($file in $package.files) {
    Copy-Item -LiteralPath (Join-Path $InputDirectory $file.source) -Destination (Join-Path $directory $file.name)
  }

  $readme = (Get-Content -LiteralPath (Join-Path $templates "README-$name.txt") -Raw).Replace('@COMMIT@', $Commit)
  $readme | Set-Content (Join-Path $directory 'README.txt') -Encoding utf8
  Copy-Item -LiteralPath (Join-Path $templates 'LICENSE.txt') -Destination $directory

  $notices = foreach ($artifact in $package.Notices) {
    Get-Content -LiteralPath (Join-Path $InputDirectory "$artifact/THIRD_PARTY_NOTICES.txt") -Raw
  }
  ($notices | Select-Object -Unique) -join "`r`n" |
    Set-Content (Join-Path $directory 'THIRD_PARTY_NOTICES.txt') -Encoding utf8

  $files = @($package.files.name) + @('README.txt', 'LICENSE.txt', 'THIRD_PARTY_NOTICES.txt')
  foreach ($runtime in $package.runtimes) {
    Copy-Item -LiteralPath (Join-Path $InputDirectory $runtime) -Destination $directory
    $files += Split-Path $runtime -Leaf
  }
  if ($package.includeLoader) {
    Copy-Item -LiteralPath (Join-Path $loaderDirectory $config.loader.source) `
      -Destination (Join-Path $directory $config.loader.name)
    Copy-Item -LiteralPath (Join-Path $templates $config.loader.license) -Destination $directory
    $files += $config.loader.name, $config.loader.license
  }

  $files = @(
    $files | ForEach-Object {
      Join-Path $directory $_
    }
  )
  if (!$StageOnly) {
    Compress-Archive -LiteralPath $files -DestinationPath (Join-Path $OutputDirectory "$name.zip") -Force
  }
  $notes += Get-Content -LiteralPath (Join-Path $directory 'README.txt') -Raw
}

$notes -join "`r`n`r`n" | Set-Content (Join-Path $OutputDirectory 'release-notes.txt') -Encoding utf8
