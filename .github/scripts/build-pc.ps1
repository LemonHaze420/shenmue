param(
  [Parameter(Mandatory = $true)]
  [string]$BuildDirectory,

  [Parameter(Mandatory = $true)]
  [ValidateSet('1', '2', 'WS')]
  [string]$Game,

  [Parameter(Mandatory = $true)]
  [string]$Commit
)

$ErrorActionPreference = 'Stop'
# Compare with a fixed build ID; ship the real commit.
$comparisonCommit = '0000000'
$config = Get-Content (Join-Path $PSScriptRoot '../release/pc-packages.json') -Raw | ConvertFrom-Json
$artifact = if ($Game -eq 'WS') {
  'WhatsShenmue'
} else {
  "Shenmue-PC-$Game"
}
$files = @(
  $config.packages.files | Where-Object {
    $_.source.StartsWith("$artifact/", [StringComparison]::Ordinal)
  }
)

[string[]]$targets = if ($Game -eq 'WS') {
  @('shenmue1')
} else {
  @("shenmue${Game}_asi", "shenmue$Game")
}

function Set-BuildCommit([string]$Value) {
  & cmake -B $BuildDirectory "-DSHENMUE_COMMIT_HASH=$Value" `
    '-DCMAKE_EXE_LINKER_FLAGS=/Brepro' '-DCMAKE_MODULE_LINKER_FLAGS=/Brepro'
  if ($LASTEXITCODE -ne 0) {
    throw 'PC build configuration failed'
  }
}

function Build-Games {
  & cmake --build $BuildDirectory --config Release --target @targets --parallel 4
  if ($LASTEXITCODE -ne 0) {
    throw 'PC build failed'
  }
}

function Get-BinaryPath($File) {
  $name = if ($Game -eq 'WS') {
    'shenmue1.exe'
  } else {
    Split-Path $File.source -Leaf
  }
  return Join-Path $BuildDirectory "Release/$name"
}

$manifestPath = Join-Path $BuildDirectory 'Release/binary-hashes.json'
Remove-Item -LiteralPath $manifestPath -Force -ErrorAction SilentlyContinue
$binaries = @()
try {
  Set-BuildCommit $comparisonCommit
  Build-Games

  foreach ($file in $files) {
    $binaries += [ordered]@{
      source = $file.source
      comparisonSha256 = (
        Get-FileHash -LiteralPath (Get-BinaryPath $file) -Algorithm SHA256
      ).Hash.ToLowerInvariant()
    }
  }
} finally {
  Set-BuildCommit $Commit
}

Build-Games
for ($index = 0; $index -lt $files.Count; ++$index) {
  $binaries[$index].unsignedSha256 = (
    Get-FileHash -LiteralPath (Get-BinaryPath $files[$index]) -Algorithm SHA256
  ).Hash.ToLowerInvariant()
}

[ordered]@{
  schema = 1
  commit = $Commit
  comparisonCommit = $comparisonCommit
  binaries = $binaries
} | ConvertTo-Json -Depth 5 |
  Set-Content -LiteralPath $manifestPath -Encoding utf8
