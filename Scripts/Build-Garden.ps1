param([ValidateSet('Build','Prepare','Test','Package','Capture','Play','Logs')][string]$Action='Build',[switch]$Showcase,[switch]$UIProbe,[switch]$ModelReview,[switch]$Expansion)
$ErrorActionPreference='Stop'
$ProjectRoot=Split-Path $PSScriptRoot -Parent
$Engine='C:\Program Files\Epic Games\UE_5.8\Engine'
$Project=Join-Path $ProjectRoot 'plantvssombie.uproject'
$Editor=Join-Path $Engine 'Binaries\Win64\UnrealEditor-Cmd.exe'
$LogDir=Join-Path $ProjectRoot 'Saved\GardenBuild'
New-Item -ItemType Directory -Force $LogDir | Out-Null
switch($Action){
 'Build' {
  & (Join-Path $Engine 'Build\BatchFiles\Build.bat') plantvssombieEditor Win64 Development "-Project=$Project" -WaitMutex -NoHotReloadFromIDE 2>&1 | Tee-Object (Join-Path $LogDir 'build.log')
  if($LASTEXITCODE -ne 0){throw "Build failed: $LASTEXITCODE"}
 }
 'Prepare' {
  & $Editor $Project -run=pythonscript "-script=$PSScriptRoot\prepare_assets.py" -unattended -nosplash -nullrhi "-abslog=$LogDir\prepare.log"
  if($LASTEXITCODE -ne 0){throw "Asset preparation failed: $LASTEXITCODE"}
 }
 'Test' {
  & $Editor $Project /Game/Garden/Maps/Garden -game -GardenSmoke -unattended -nosplash -nullrhi -nosound "-abslog=$LogDir\smoke.log"
  if($LASTEXITCODE -ne 0){throw "Smoke test process failed: $LASTEXITCODE"}
  $LogText=Get-Content "$LogDir\smoke.log" -Raw
  if($LogText -notmatch 'GARDEN_SMOKE_FAILURES=0' -or $LogText -match 'GARDEN_CHECK FAIL'){throw 'Gameplay smoke tests failed'}
  Select-String -Path "$LogDir\smoke.log" -Pattern 'GARDEN_CHECK|GARDEN_SMOKE'
  & $Editor $Project -unattended -nosplash -nullrhi '-ExecCmds=Automation RunTests Garden.Rules' '-TestExit=Automation Test Queue Empty' "-abslog=$LogDir\rules.log"
  if($LASTEXITCODE -ne 0){throw "Rules tests failed: $LASTEXITCODE"}
  $RulesText=Get-Content "$LogDir\rules.log" -Raw
  if($RulesText -notmatch 'Result=\{Success\} Name=\{BoundariesAndCombat\}'){throw 'Rules test success marker missing'}
  Select-String -Path "$LogDir\rules.log" -Pattern 'Test Completed'
 }
 'Package' {
  & (Join-Path $Engine 'Build\BatchFiles\RunUAT.bat') BuildCookRun "-project=$Project" -noP4 -platform=Win64 -clientconfig=Development -build -cook -map=/Game/Garden/Maps/Garden -stage -pak -archive "-archivedirectory=$ProjectRoot\Release" -prereqs -utf8output 2>&1 | Tee-Object "$LogDir\package.log"
  if($LASTEXITCODE -ne 0){throw "Packaging failed: $LASTEXITCODE"}
 }
 'Capture' {
  $CaptureArgs=@($Project,'/Game/Garden/Maps/Garden','-game','-GardenCapture','-windowed','-ResX=1600','-ResY=900','-ForceRes','-unattended','-nosplash','-RenderOffscreen',"-abslog=$LogDir\capture.log")
  if($Showcase){$CaptureArgs+='-GardenShowcase'}
  if($ModelReview){$CaptureArgs+='-GardenModelReview'}
  if($Expansion){$CaptureArgs+=@('-GardenExpansion','-GardenQuality=2')}
  if($UIProbe){$CaptureArgs+='-GardenUIProbe'}
  & $Editor @CaptureArgs
  if($LASTEXITCODE -ne 0){throw "Capture failed: $LASTEXITCODE"}
  if($UIProbe -and (Get-Content "$LogDir\capture.log" -Raw) -notmatch 'GARDEN_UI_FAILURES=0'){throw 'UI checks failed'}
 }
 'Play' {
  $Packed=Join-Path $ProjectRoot 'Release\Windows\plantvssombie.exe'
  if(Test-Path $Packed){Start-Process -FilePath $Packed -ArgumentList '-windowed -ResX=1600 -ResY=900'}
  else{Start-Process -FilePath (Join-Path $Engine 'Binaries\Win64\UnrealEditor.exe') -ArgumentList "`"$Project`" /Game/Garden/Maps/Garden -game -windowed -ResX=1600 -ResY=900"}
 }
 'Logs' {
  Get-ChildItem $LogDir -File | Select-Object Name,Length,LastWriteTime
  Get-ChildItem $LogDir -Filter '*.log' | ForEach-Object {Get-Content $_.FullName -Tail 16}
 }
}
