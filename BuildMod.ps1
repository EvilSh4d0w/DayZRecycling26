param(
	[string]$ToolsDirectory = "C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools",
	[string]$ReleaseDirectory = ""
)

$ErrorActionPreference = "Stop"

$sourceDirectory = Join-Path $PSScriptRoot "Source"
$addonBuilder = Join-Path $ToolsDirectory "Bin\AddonBuilder\AddonBuilder.exe"
$cfgConvert = Join-Path $ToolsDirectory "Bin\CfgConvert\CfgConvert.exe"
$bankRev = Join-Path $ToolsDirectory "Bin\PboUtils\BankRev.exe"
if ([string]::IsNullOrWhiteSpace($ReleaseDirectory)) {
	$ReleaseDirectory = Join-Path $PSScriptRoot "Release\@DayZRecycling26\Addons"
}
$buildRoot = Join-Path $env:TEMP ("DayZRecycling26-build-" + [guid]::NewGuid().ToString("N"))
$stagingDirectory = Join-Path $buildRoot "DayZRecycling26"
$outputDirectory = Join-Path $buildRoot "Addons"
$builderTempDirectory = Join-Path $buildRoot "BuilderTemp"

foreach ($tool in @($addonBuilder, $cfgConvert, $bankRev)) {
	if (-not (Test-Path -LiteralPath $tool -PathType Leaf)) {
		throw "Required DayZ Tools executable was not found: $tool"
	}
}

if (-not (Test-Path -LiteralPath (Join-Path $sourceDirectory "config.cpp") -PathType Leaf)) {
	throw "Addon source config.cpp was not found under $sourceDirectory"
}

try {
	New-Item -ItemType Directory -Force -Path $stagingDirectory, $outputDirectory, $builderTempDirectory | Out-Null
	Copy-Item -Path (Join-Path $sourceDirectory "*") -Destination $stagingDirectory -Recurse -Force

	$configSource = Join-Path $stagingDirectory "config.cpp"
	& $cfgConvert -test $configSource
	if ($LASTEXITCODE -ne 0) {
		throw "CfgConvert reported invalid config.cpp syntax."
	}

	Get-ChildItem -LiteralPath $stagingDirectory -Recurse -Filter ".gitkeep" -File | Remove-Item -Force

	& $addonBuilder $stagingDirectory $outputDirectory "-packonly" "-temp=$builderTempDirectory" "-prefix=DayZRecycling26" "-toolsDirectory=$ToolsDirectory"
	if ($LASTEXITCODE -ne 0) {
		throw "AddonBuilder failed with exit code $LASTEXITCODE."
	}

	$builtAddon = Join-Path $outputDirectory "DayZRecycling26.pbo"
	if (-not (Test-Path -LiteralPath $builtAddon -PathType Leaf)) {
		throw "AddonBuilder did not create the expected DayZRecycling26.pbo."
	}

	$pboEntries = & $bankRev -lf $builtAddon
	if ($LASTEXITCODE -ne 0) {
		throw "BankRev could not inspect the generated PBO."
	}

	$scriptEntries = @($pboEntries | Where-Object { $_ -match "\.c$" })
	if ($scriptEntries.Count -lt 12 -or -not ($pboEntries -match "config\.cpp")) {
		throw "The generated PBO is missing config.cpp or one or more module Enforce Script files."
	}
	if (-not ($pboEntries -match "Composting") -or -not ($pboEntries -match "PackagingRecycling")) {
		throw "The generated PBO is missing a composting or packaging-recycling module path."
	}
	if ($pboEntries -match "config\.bin") {
		throw "The PBO must keep config.cpp as source; this DayZ build did not register CfgMods from config.bin."
	}
	if (-not ($pboEntries -match "(^|\\)versions\.json$")) {
		throw "The generated PBO is missing VERSIONS.json."
	}

	New-Item -ItemType Directory -Force -Path $ReleaseDirectory | Out-Null
	$releasePbo = Join-Path $ReleaseDirectory "DayZRecycling26.pbo"
	Copy-Item -LiteralPath $builtAddon -Destination $releasePbo -Force
	Write-Output "Built and verified $releasePbo"
}
finally {
	if (Test-Path -LiteralPath $buildRoot -PathType Container) {
		Remove-Item -LiteralPath $buildRoot -Recurse -Force
	}
}
