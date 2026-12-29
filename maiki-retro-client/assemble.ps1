param(
    [Parameter(Mandatory = $true)][string]$Client1025,
    [Parameter(Mandatory = $true)][string]$Out,
    [string]$Programs = (Join-Path $PSScriptRoot 'bin\Release')
)
$ErrorActionPreference = 'Stop'
$from = (Resolve-Path -LiteralPath $Client1025).Path.TrimEnd('\')
$to = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Out).TrimEnd('\')
if ("$to\".StartsWith("$from\", [StringComparison]::OrdinalIgnoreCase)) { throw 'the new folder must not be the 1025 client or lie in it' }
if ((Test-Path -LiteralPath $to) -and @(Get-ChildItem -LiteralPath $to -Force).Count) { throw "$to is not empty" }
$sizes = @{ 'c3.Dnp' = 314867295; 'data.Dnp' = 529832128 }
$folders = 'c3', 'data', 'map', 'music', 'sound', 'LOGO-CG'
foreach ($f in $folders + $sizes.Keys) { if (-not (Test-Path -LiteralPath (Join-Path $from $f))) { throw "$from has no $f" } }
foreach ($f in $sizes.Keys) { $n = (Get-Item -LiteralPath (Join-Path $from $f)).Length; if ($n -ne $sizes[$f]) { throw "$f has $n bytes, not $($sizes[$f]): this is not the client of patch 1025" } }
$exe = 'MyShell.exe', 'C3_CORE_DLL.dll', 'NDSound.dll', 'DataModule.dll'
foreach ($f in $exe) { if (-not (Test-Path -LiteralPath (Join-Path $Programs $f))) { throw "no $f in ${Programs}: build the client first" } }

New-Item -ItemType Directory -Force $to | Out-Null
Write-Output 'copying the 1025 client''s data (1.1 GB)...'
foreach ($f in $folders + $sizes.Keys) { Copy-Item -LiteralPath (Join-Path $from $f) -Destination $to -Recurse }
Write-Output 'laying this client''s files over it...'
Copy-Item -Path (Join-Path $PSScriptRoot 'distributable\*') -Destination $to -Recurse -Force
foreach ($f in $exe) { Copy-Item -LiteralPath (Join-Path $Programs $f) -Destination (Join-Path $to $(if ($f -eq 'MyShell.exe') { 'soul.exe' } else { $f })) }
$base = (Join-Path $PSScriptRoot 'distributable').Length + 1; $bad = 0
foreach ($f in Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot 'distributable') -Recurse -File) {
    $t = Get-Item -LiteralPath (Join-Path $to $f.FullName.Substring($base)) -ErrorAction SilentlyContinue
    if (-not $t -or $t.Length -ne $f.Length) { Write-Output "not copied: $($f.FullName.Substring($base))"; $bad++ }
}
if ($bad) { throw "$bad file(s) are missing or cut short: is the disk full?" }
Write-Output "ready: $to"
Write-Output 'start it in that folder with:  soul.exe blacknull'
