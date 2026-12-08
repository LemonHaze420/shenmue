function Get-DcToolchainStamp([string[]]$Values) {
  $files = @(Get-ChildItem 'cmake/patches', 'cmake/toolchains' -File -Recurse) + @(Get-ChildItem 'cmake' -File -Filter 'Gcc2952*.cmake')
  $hashes = @($files | Sort-Object FullName | ForEach-Object { "$($_.Name) $((Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash)" })
  return (@($Values) + $hashes) -join "`n"
}

function Reset-DcBuildCache([string]$Stamp, [string[]]$Directories) {
  $path = Join-Path $Directories[0] 'toolchain.stamp'
  if ((Test-Path -LiteralPath $path) -and [IO.File]::ReadAllText((Resolve-Path -LiteralPath $path).ProviderPath) -ceq $Stamp) { return }
  foreach ($directory in $Directories) {
    if (!(Test-Path -LiteralPath $directory)) { continue }
    Write-Host "Resetting $directory for a changed Dreamcast toolchain"
    & wsl.exe --exec rm -rf (ConvertTo-WslPath (Resolve-Path -LiteralPath $directory).ProviderPath)
    if ($LASTEXITCODE -ne 0 -or (Test-Path -LiteralPath $directory)) { throw "Cannot reset $directory" }
  }
  $directory = (New-Item -ItemType Directory -Force $Directories[0]).FullName
  [IO.File]::WriteAllText((Join-Path $directory 'toolchain.stamp'), $Stamp)
}
