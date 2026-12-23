# Windows: stops if the core lacks a function the engine calls (tools/needed-names-windows.txt).
#   tools\check-names.ps1 -Dll <CvGameCoreDLL-x64.dll>
param([Parameter(Mandatory = $true)][string]$Dll)
$ErrorActionPreference = "Stop"
$has = New-Object System.Collections.Generic.HashSet[string]
foreach ($line in & dumpbin.exe /nologo /exports $Dll) {
	if ($line -match '^\s+\d+\s+[0-9A-Fa-f]+\s+(?:[0-9A-Fa-f]{8}\s+)?(\S+)') { [void]$has.Add($Matches[1]) }
}
$needed = Get-Content "$PSScriptRoot\needed-names-windows.txt" | Where-Object { $_ }
$missing = $needed | Where-Object { -not $has.Contains($_) }
if ($missing) {
	Write-Host "The core lacks functions the engine calls:"
	$missing | ForEach-Object { Write-Host "  $_" }
	exit 1
}
Write-Host "every one of the $($needed.Count) functions is there"
