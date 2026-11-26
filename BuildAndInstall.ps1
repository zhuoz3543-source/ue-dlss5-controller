param(
 [Parameter(Mandatory=$true)][string]$EngineRoot,
 [Parameter(Mandatory=$true)][string]$ProjectFile
)
$ErrorActionPreference='Stop'
$ProjectFile=(Resolve-Path -LiteralPath $ProjectFile).Path
if([IO.Path]::GetExtension($ProjectFile) -ne '.uproject'){throw 'ProjectFile must be a .uproject file.'}
$project=Split-Path -Parent $ProjectFile
$uat=Join-Path $EngineRoot 'Engine\Build\BatchFiles\RunUAT.bat'
$editor=Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
if(!(Test-Path -LiteralPath $uat) -or !(Test-Path -LiteralPath $editor)){throw 'Invalid EngineRoot.'}
if(Get-Process UnrealEditor -ErrorAction SilentlyContinue){throw 'Save your work and close Unreal Editor before installing.'}
$stamp=Get-Date -Format yyyyMMdd-HHmmss
$package=Join-Path $PSScriptRoot "Build-$stamp"
& $uat BuildPlugin "-Plugin=$PSScriptRoot\DLSSControl\DLSSControl.uplugin" "-Package=$package" -TargetPlatforms=Win64 -NoTargetPlatforms
if($LASTEXITCODE -ne 0){throw 'Compilation failed. Project was not changed.'}
$destination=Join-Path $project 'Plugins\DLSSControl'
$backup=Join-Path $project "Saved\DLSSMigrationBackup\Controller-$stamp"
New-Item -ItemType Directory -Force -Path $backup | Out-Null
Copy-Item -LiteralPath $ProjectFile -Destination $backup
if(Test-Path -LiteralPath $destination){Copy-Item -LiteralPath $destination -Destination $backup -Recurse}
New-Item -ItemType Directory -Force -Path $destination | Out-Null
Get-ChildItem -LiteralPath $package | Copy-Item -Destination $destination -Recurse -Force
$j=Get-Content -LiteralPath $ProjectFile -Raw | ConvertFrom-Json
if(!$j.PSObject.Properties['Plugins']){$j | Add-Member -NotePropertyName Plugins -NotePropertyValue @()}
foreach($name in @('DLSSControl','PythonScriptPlugin','EditorScriptingUtilities')){
 $entry=$j.Plugins | Where-Object Name -eq $name
 if($entry){$entry.Enabled=$true}else{$j.Plugins=@($j.Plugins)+@(@{Name=$name;Enabled=$true})}
}
$j | ConvertTo-Json -Depth 100 | Set-Content -LiteralPath $ProjectFile -Encoding UTF8
& $editor $ProjectFile -run=pythonscript "-script=$PSScriptRoot\CreateBlueprint.py" -unattended -nullrhi
if($LASTEXITCODE -ne 0){throw "Blueprint generation failed. Inspect project logs. Backup: $backup"}
Write-Host 'Open project and drag ONE Content/Plugins/DLSS5/BP_DLSS5_Controller into the level.'
