param([ValidateSet('Smoke','UI','Battle','Models','Expansion','Backdrop','Effects')][string]$Mode='Battle',[ValidateRange(-1,2)][int]$Quality=-1,[ValidateRange(-1,2)][int]$Mission=-1,[switch]$RTX,[switch]$DLSSQuality,[ValidateRange(640,7680)][int]$Width=1600,[ValidateRange(480,4320)][int]$Height=900)
$ErrorActionPreference='Stop'
$ProjectRoot=Split-Path $PSScriptRoot -Parent
$Executable=Join-Path $ProjectRoot 'Release\Windows\plantvssombie\Binaries\Win64\plantvssombie.exe'
if(-not(Test-Path $Executable)){throw "Packaged executable missing: $Executable"}
$LogDir=Join-Path $ProjectRoot 'Saved\GardenBuild'
$RunLog=Join-Path $LogDir ("release-"+$Mode.ToLower()+".log")
$RunArgs=@('-unattended','-nosplash',"-abslog=$RunLog", "-UserDir=$ProjectRoot\Saved\ReleaseQA")
if($RTX){$RunArgs+=@('-dx12','-GardenRTX')}
if($DLSSQuality){$RunArgs+='-GardenDLSSQuality'}
if($Quality -ge 0){$RunArgs+="-GardenQuality=$Quality"}
if($Mission -ge 0){$RunArgs+="-GardenMission=$Mission"}
if($Mode -eq 'Smoke'){$RunArgs+=@('-GardenSmoke','-nullrhi','-nosound')}
else{
 $RunArgs+=@('-GardenCapture','-windowed',"-ResX=$Width","-ResY=$Height",'-ForceRes','-RenderOffscreen')
 if($Mode -eq 'UI'){$RunArgs+='-GardenUIProbe'}elseif($Mode -eq 'Models'){$RunArgs+='-GardenModelReview'}elseif($Mode -eq 'Expansion'){$RunArgs+='-GardenExpansion'}elseif($Mode -eq 'Backdrop'){$RunArgs+=@('-GardenShowcase','-GardenBackdropReview')}elseif($Mode -eq 'Effects'){$RunArgs+=@('-GardenShowcase','-GardenEffectsReview')}else{$RunArgs+='-GardenShowcase'}
}
$StartedAt=Get-Date
$GameProcess=Start-Process -FilePath $Executable -ArgumentList $RunArgs -WorkingDirectory (Split-Path $Executable) -WindowStyle Hidden -PassThru
$RunTimer=[Diagnostics.Stopwatch]::StartNew()
$Samples=[Collections.Generic.List[double]]::new()
$GpuSamples=[Collections.Generic.List[double]]::new()
$NextGpuSample=0
while(-not $GameProcess.HasExited){
 if($RunTimer.Elapsed.TotalSeconds -gt $(if($RTX){300}else{120})){Stop-Process -Id $GameProcess.Id;throw 'Packaged game timed out'}
 $GameProcess.Refresh()
 if(-not $GameProcess.HasExited){$Samples.Add($GameProcess.WorkingSet64/1MB)}
 if($RTX -and $RunTimer.Elapsed.TotalSeconds -ge $NextGpuSample){
  $GpuValue=& nvidia-smi --query-gpu=memory.used --format=csv,noheader,nounits -i 0
  $GpuNumber=0.0
  if([double]::TryParse([string]$GpuValue,[ref]$GpuNumber)){$GpuSamples.Add($GpuNumber)}
  $NextGpuSample=$RunTimer.Elapsed.TotalSeconds+1
 }
 Start-Sleep -Milliseconds 250
}
$GameProcess.WaitForExit()
if($GameProcess.ExitCode -ne 0){throw "Packaged game exited with code $($GameProcess.ExitCode)"}
$Text=Get-Content -LiteralPath $RunLog -Raw
if($RTX -and $Mode -ne 'Smoke'){
 if($Text -notmatch 'Ray tracing is enabled' -or $Text -notmatch 'GARDEN_RTX_REQUESTED'){throw 'RTX activation was not confirmed in packaged log'}
 if($Text -match 'GARDEN_DLSS supported=1'){
  $ExpectedMode=if($DLSSQuality){'NGXPerfQuality=MaxQuality\(2\)'}else{'NGXPerfQuality=DLAA\(5\)'}
  if($Text -notmatch $ExpectedMode){throw 'Expected NVIDIA DLSS feature was not created'}
 }
}
if($Mode -eq 'Smoke' -and $Text -notmatch 'GARDEN_SMOKE_FAILURES=0'){throw 'Packaged gameplay tests failed'}
if($Mode -eq 'UI' -and $Text -notmatch 'GARDEN_UI_FAILURES=0'){throw 'Packaged UI tests failed'}
if($Mode -ne 'Smoke'){
 $ImageName=if($Mode -eq 'UI'){'GardenMenu.png'}elseif($Mode -eq 'Models'){'GardenModels.png'}elseif($Mode -eq 'Expansion'){'GardenExpansion.png'}elseif($Mode -eq 'Backdrop'){'GardenBackdrop.png'}elseif($Mode -eq 'Effects'){'GardenEffects.png'}else{'GardenBattle.png'}
 $Screenshot=Get-Item -LiteralPath (Join-Path $ProjectRoot "Saved\ReleaseQA\Saved\Screenshots\$ImageName") -ErrorAction SilentlyContinue
 if(-not $Screenshot -or $Screenshot.LastWriteTime -lt $StartedAt -or $Screenshot.Length -lt 1000){throw 'Fresh packaged screenshot missing'}
}
$Report=[ordered]@{
 mode=$Mode
 resolution_width=$Width
 resolution_height=$Height
 rtx_requested=[bool]$RTX
 dlss_quality_requested=[bool]$DLSSQuality
 peak_gpu_total_used_mib=if($GpuSamples.Count){($GpuSamples|Measure-Object -Maximum).Maximum}else{$null}
 quality_override=$Quality
 mission_override=$Mission
 exit_code=$GameProcess.ExitCode
 elapsed_seconds=[math]::Round($RunTimer.Elapsed.TotalSeconds,2)
 peak_working_set_mb=[math]::Round(($Samples|Measure-Object -Maximum).Maximum,1)
 average_working_set_mb=[math]::Round(($Samples|Measure-Object -Average).Average,1)
 log=$RunLog
}
$Report|ConvertTo-Json|Set-Content -LiteralPath (Join-Path $LogDir ("release-"+$Mode.ToLower()+".json")) -Encoding utf8
$Report|ConvertTo-Json
Select-String -Path $RunLog -Pattern 'GARDEN_CHECK|GARDEN_BALANCE|GARDEN_UI|GARDEN_SMOKE_FAILURES|Screenshot.+taken with size'|ForEach-Object{$_.Line}

