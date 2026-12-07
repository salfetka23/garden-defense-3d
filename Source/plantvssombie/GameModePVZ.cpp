#include "GameModePVZ.h"
#include "PlayerControllerPVZ.h"
#include "GardenHUD.h"
#include "GardenSave.h"
#include "GardenRules.h"
#include "GridManager.h"
#include "SunManager.h"
#include "SunPickup.h"
#include "PlantBase.h"
#include "ZombieBase.h"
#include "LawnMower.h"
#include "Projectile.h"
#include "VoxelActor.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/SpotLight.h"
#include "Components/SpotLightComponent.h"
#include "Engine/PostProcessVolume.h"
#include "GameFramework/GameUserSettings.h"
#include "Engine/GameViewportClient.h"
#include "Misc/Paths.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "HAL/PlatformMisc.h"
#include "HAL/IConsoleManager.h"
#include "DLSSLibrary.h"

AGameModePVZ::AGameModePVZ(){
 PrimaryActorTick.bCanEverTick=true;PlayerControllerClass=APlayerControllerPVZ::StaticClass();HUDClass=AGardenHUD::StaticClass();DefaultPawnClass=nullptr;
}
void AGameModePVZ::BeginPlay(){
 Super::BeginPlay();Random.Initialize(49217);
 Save=Cast<UGardenSave>(UGameplayStatics::LoadGameFromSlot(TEXT("GardenDefense"),0));
 if(!Save)Save=Cast<UGardenSave>(UGameplayStatics::CreateSaveGameObject(UGardenSave::StaticClass()));
 if(Save){Quality=FMath::Clamp(Save->Quality,0,2);Difficulty=FMath::Clamp(Save->Difficulty,0,2);bSound=Save->bSound;}
 int QualityOverride=-1;
 if(FParse::Value(FCommandLine::Get(),TEXT("GardenQuality="),QualityOverride))Quality=FMath::Clamp(QualityOverride,0,2);
 for(const TCHAR* N:{TEXT("Shoot"),TEXT("Hit"),TEXT("Collect"),TEXT("Plant"),TEXT("Explosion"),TEXT("Wave"),TEXT("Win")})
  if(auto* S=LoadObject<USoundBase>(nullptr,*FString::Printf(TEXT("/Game/Garden/Audio/%s.%s"),N,N)))Sounds.Add(N,S);
 BuildGarden();ApplyQuality();ApplyMissionLighting();
 bSmoke=FParse::Param(FCommandLine::Get(),TEXT("GardenSmoke"));
 if(bSmoke)RunSmoke();
 else if(FParse::Param(FCommandLine::Get(),TEXT("GardenExpansion")))ExpansionShowcase();
 else if(FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview")))ModelReview();
 else if(FParse::Param(FCommandLine::Get(),TEXT("GardenShowcase")))Showcase();
 if(FParse::Param(FCommandLine::Get(),TEXT("GardenUIProbe")))GetWorldTimerManager().SetTimer(UIProbeTimer,this,&AGameModePVZ::RunUIProbe,.4f,true,2.f);
 if(FParse::Param(FCommandLine::Get(),TEXT("GardenCapture"))){
  FTimerHandle CaptureTimer,ExitTimer;
  if(FParse::Param(FCommandLine::Get(),TEXT("GardenEffectsReview"))){
   FTimerHandle EffectTimer;
   GetWorldTimerManager().SetTimer(EffectTimer,FTimerDelegate::CreateLambda([this](){
    Sun->CurrentSun=1000;Cooldowns[0]=0;Shovel(0,1);Place(0,0,1);
    Cooldowns[0]=0;Place(0,2,2);
   }),7.75f,false);
  }
  if(FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview"))){
   FTimerHandle WindFrame;
   GetWorldTimerManager().SetTimer(WindFrame,FTimerDelegate::CreateLambda([](){
    FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/GardenWindEarly.png"),true,false);
   }),6.f,false);
  }
  GetWorldTimerManager().SetTimer(CaptureTimer,FTimerDelegate::CreateLambda([this](){
   const FString Name=FParse::Param(FCommandLine::Get(),TEXT("GardenBackdropReview"))?TEXT("GardenBackdrop.png"):FParse::Param(FCommandLine::Get(),TEXT("GardenEffectsReview"))?TEXT("GardenEffects.png"):FParse::Param(FCommandLine::Get(),TEXT("GardenExpansion"))?TEXT("GardenExpansion.png"):FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview"))?TEXT("GardenModels.png"):FParse::Param(FCommandLine::Get(),TEXT("GardenShowcase"))?TEXT("GardenBattle.png"):TEXT("GardenMenu.png");
   FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots")/Name,true,false);
  }),8.f,false);
  GetWorldTimerManager().SetTimer(ExitTimer,FTimerDelegate::CreateLambda([](){FPlatformMisc::RequestExit(false);}),12.f,false);
 }
}
void AGameModePVZ::BuildGarden(){
 Grid=GetWorld()->SpawnActor<AGridManager>();Sun=GetWorld()->SpawnActor<ASunManager>();
 auto* S=GetWorld()->SpawnActor<AVoxelActor>();
 // Architecture is separated by material; foliage retains its animated shader.
 auto* Stone=GetWorld()->SpawnActor<AVoxelActor>();
 auto* Wood=GetWorld()->SpawnActor<AVoxelActor>();
 auto* Plaster=GetWorld()->SpawnActor<AVoxelActor>();
 auto* Clay=GetWorld()->SpawnActor<AVoxelActor>();
 S->Box(FVector(630,300,-75),FVector(2220,1390,120),FColor(115,90,64));
 S->Box(FVector(630,300,-28),FVector(2230,1400,28),FColor(143,179,100));
 S->Box(FVector(620,300,-145),FVector(10000,10000,20),FColor(119,161,143));
 // Sandstone border and sidewalk.
 Stone->Box(FVector(635,-105,-3),FVector(1510,36,26),FColor(223,208,165));
 Stone->Box(FVector(635,745,-3),FVector(1510,36,26),FColor(223,208,165));
 for(int R=0;R<7;++R)Stone->Box(FVector(-180,-150+R*156,-2),FVector(110,149,24),FColor(208,201,167));
 S->Box(FVector(1535,310,-6),FVector(235,1390,20),FColor(81,96,94));
 for(int R=0;R<9;++R)S->Box(FVector(1540,-240+R*145,6),FVector(10,62,2),FColor(224,213,151));
 // Fence on the far side; gate at the entrance.
 for(int I=0;I<20;++I){float X=-410+I*98;Wood->Box(FVector(X,-255,58),FVector(24,22,152),FColor(237,221,179));Wood->Box(FVector(X,-255,139),FVector(17,17,15),FColor(247,234,201));}
 Wood->Box(FVector(480,-255,55),FVector(1840,16,17),FColor(193,163,120));Wood->Box(FVector(480,-255,108),FVector(1840,16,17),FColor(218,193,149));
 // House with stepped roof, windows, flower boxes and porch.
 bImportedCottage=BuildCottage(); if(!bImportedCottage){
 Plaster->Box(FVector(-440,300,145),FVector(300,590,320),FColor(240,214,159));
 S->Box(FVector(-435,300,25),FVector(340,620,44),FColor(164,128,97));
 for(int Side:{-1,1})for(int Row=0;Row<6;++Row)for(int Tile=0;Tile<16;++Tile){
  FColor TileColor= (Row+Tile)%3==0?FColor(174,79,45):FColor(157,61,34);
  Clay->RoundedBox(FVector(-440+Side*(Row+.5f)*29.33f,-22+Tile*42.5f,443-(Row+.5f)*20.67f),FVector(39,41,8),2.5f,TileColor,FRotator(-Side*35.2f,0,0));
 }
 Clay->Limb(FVector(-440,-42,444),FVector(-440,640,444),10,10,FColor(199,100,57),10);
 S->Box(FVector(-286,300,96),FVector(12,94,185),FColor(73,119,113));S->Box(FVector(-276,268,95),FVector(7,8,8),FColor(245,202,93));
 for(int Y:{110,490}){
  S->Box(FVector(-282,Y,188),FVector(15,107,116),FColor(248,240,207));S->Box(FVector(-272,Y,188),FVector(9,85,94),FColor(105,178,187));
  S->Box(FVector(-265,Y,188),FVector(6,8,96),FColor(240,229,192));S->Box(FVector(-265,Y,188),FVector(6,88,8),FColor(240,229,192));
  S->Box(FVector(-259,Y,117),FVector(40,117,24),FColor(146,83,57));
  for(int J=-1;J<=1;++J){S->Box(FVector(-255,Y+J*32,140),FVector(23,25,24),FColor(68,132,67));S->Box(FVector(-252,Y+J*32,154),FVector(13),FColor(241,147+J*27,113));}
 }
 S->Box(FVector(-220,300,10),FVector(100,130,20),FColor(223,206,164));
 }
 bImportedVegetation=BuildVegetation();
 // Trees and little flower beds around the board, kept outside the playable cells.
 if(!bImportedVegetation)
 for(FVector P:{FVector(-350,-390,0),FVector(80,-410,0),FVector(1200,-420,0),FVector(-380,900,0),FVector(1310,900,0)}){
  S->CurvedStem(P,P+FVector(-14,5,105),P+FVector(10,-3,239),21,5,FColor(112,79,48));
  for(int J=0;J<9;++J){
   float A=J*2.39996f;float R=J<6?67.f:33.f;
   FVector Crown=P+FVector(FMath::Cos(A)*R,FMath::Sin(A)*R*.82f,190+J*9);
   S->CurvedStem(P+FVector(0,0,100+J*8),Crown-FVector(0,0,52),Crown,7,1.5f,FColor(119,84,49));
   S->FoliageCluster(Crown,FVector(49,43,40),J%3==0?FColor(61,115,49):FColor(86,135,56),J*79+int(P.X));
  }
 }
 for(int I=0;I<38;++I){
  float X=-90+I*39,Y=I%2?-176:822;
  S->Ellipsoid(FVector(X,Y,4),FVector(22,18,14),FColor(60,129,48),FRotator::ZeroRotator,8,5);
  for(int J=0;J<5;++J){float A=J*2*PI/5;S->Ellipsoid(FVector(X+FMath::Cos(A)*7,Y+FMath::Sin(A)*7,18),FVector(6,6,4),I%3?FColor(255,199,53):FColor(238,83,109),FRotator::ZeroRotator,6,4);}
  S->Ellipsoid(FVector(X,Y,20),FVector(4,4,4),FColor(255,236,140),FRotator::ZeroRotator,6,4);
 }
 DecorateGarden(S);BuildLandscapeBackdrop(S);S->Bake();
 auto FinishArchitecture=[](AVoxelActor* Actor,const TCHAR* Name){
  Actor->Bake();
  const FString Path=FString::Printf(TEXT("/Game/Garden/Art/M_%s.M_%s"),Name,Name);
  if(auto* Mat=LoadObject<UMaterialInterface>(nullptr,*Path)){Actor->Visual->SetMaterial(0,Mat);UE_LOG(LogTemp,Display,TEXT("GARDEN_ARCH_MATERIAL %s"),Name);}
 };
 FinishArchitecture(Stone,TEXT("GardenStone"));FinishArchitecture(Wood,TEXT("GardenWood"));
 FinishArchitecture(Plaster,TEXT("GardenPlaster"));FinishArchitecture(Clay,TEXT("GardenClay"));
 if(auto* Detail=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Garden/Art/M_Scenery.M_Scenery")))S->Visual->SetMaterial(0,Detail);
 auto* Light=GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,0,1000),FRotator(-48,-35,0));
 Light->GetLightComponent()->SetMobility(EComponentMobility::Movable);Light->GetLightComponent()->SetIntensity(3.1f);
 Light->GetLightComponent()->SetLightColor(FLinearColor(1,.96f,.88f));
 auto* SunLight=Cast<UDirectionalLightComponent>(Light->GetLightComponent());
 SunLight->SetForwardShadingPriority(1);
 SunLight->DynamicShadowDistanceMovableLight=9000;
 SunLight->DynamicShadowCascades=4;
 SunLight->CascadeDistributionExponent=1.0f;
 SunLight->ShadowBias=.25f;
 SunLight->ShadowSlopeBias=.35f;
 SunLight->LightSourceAngle=1.25f;
 SunLight->ContactShadowLength=0;
 SunLight->MarkRenderStateDirty();
 auto* Fill=GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,1000,800),FRotator(-25,-90,0));
 Fill->GetLightComponent()->SetMobility(EComponentMobility::Movable);
 Fill->GetLightComponent()->SetCastShadows(false);
 Fill->GetLightComponent()->SetIntensity(.42f);
 Fill->GetLightComponent()->SetLightColor(FLinearColor(.75f,.86f,1));
 auto* Sky=GetWorld()->SpawnActor<ASkyLight>();Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
 Sky->GetLightComponent()->SetIntensity(.78f);Sky->GetLightComponent()->SetLightColor(FLinearColor(.77f,.86f,1));
 auto* Fog=GetWorld()->SpawnActor<AExponentialHeightFog>();
 Fog->GetComponent()->SetFogHeightFalloff(.3f);
 Fog->GetComponent()->SetVolumetricFogDistance(10000);
 Fog->GetComponent()->SetVolumetricFogStartDistance(4800);
 Fog->GetComponent()->SetVolumetricFogScatteringDistribution(.3f);
 for(int I=0;I<2;++I){
  FVector Origin(100+I*620,-220,720),Target(450+I*500,420,0);
  auto* Shaft=GetWorld()->SpawnActor<ASpotLight>(Origin,(Target-Origin).Rotation());Shaft->Tags.Add(TEXT("GardenShaft"));
  auto* L=Shaft->SpotLightComponent.Get();L->SetMobility(EComponentMobility::Movable);
  L->SetIntensityUnits(ELightUnits::Lumens);L->SetIntensity(80);L->SetAttenuationRadius(1400);
  L->SetInnerConeAngle(10);L->SetOuterConeAngle(24);L->SetLightColor(FLinearColor(1,.9f,.68f));
  L->SetVolumetricScatteringIntensity(2);L->SetCastShadows(true);
 }
 auto* PP=GetWorld()->SpawnActor<APostProcessVolume>();PP->bUnbound=true;
 PP->Settings.bOverride_AutoExposureMethod=true;PP->Settings.AutoExposureMethod=EAutoExposureMethod::AEM_Histogram;
 PP->Settings.bOverride_AutoExposureMinBrightness=true;PP->Settings.AutoExposureMinBrightness=0;
 PP->Settings.bOverride_AutoExposureMaxBrightness=true;PP->Settings.AutoExposureMaxBrightness=0;
 PP->Settings.bOverride_AutoExposureBias=true;PP->Settings.AutoExposureBias=.45f;
 PP->Settings.bOverride_AutoExposureApplyPhysicalCameraExposure=true;PP->Settings.AutoExposureApplyPhysicalCameraExposure=false;
 PP->Settings.bOverride_VignetteIntensity=true;PP->Settings.VignetteIntensity=.12f;
 PP->Settings.bOverride_BloomIntensity=true;PP->Settings.BloomIntensity=.28f;
 PP->Settings.bOverride_ColorSaturation=true;PP->Settings.ColorSaturation=FVector4(1.0f,1.0f,1.0f,1);
 PP->Settings.bOverride_AmbientOcclusionIntensity=true;PP->Settings.AmbientOcclusionIntensity=.95f;
 PP->Settings.bOverride_AmbientOcclusionRadius=true;PP->Settings.AmbientOcclusionRadius=70;
 PP->Settings.bOverride_ColorContrast=true;PP->Settings.ColorContrast=FVector4(1.06f,1.06f,1.06f,1);
 PP->Settings.bOverride_MotionBlurAmount=true;PP->Settings.MotionBlurAmount=0;
}
void AGameModePVZ::ClearMatch(){
 TArray<AActor*> Remove;
 for(TActorIterator<AActor> It(GetWorld());It;++It)
  if(It->IsA<APlantBase>()||It->IsA<AZombieBase>()||It->IsA<AProjectile>()||It->IsA<ASunPickup>()||It->IsA<ALawnMower>()||It->IsA<AGardenBurst>()||It->IsA<AGardenBeam>())Remove.Add(*It);
 for(auto* A:Remove)A->Destroy();Zombies.Empty();Mowers.Empty();
}
void AGameModePVZ::StartGame(){
 ClearMatch();TotalWaves=GardenRules::MissionWaves(Mission);PlantFood=2;ApplyMissionLighting();Phase=EGardenPhase::Playing;WaveNumber=0;Kills=0;TimeElapsed=0;NextWave=22;SpawnClock=0;RemainingSpawns=0;SunClock=5;Selected=0;
 for(float& C:Cooldowns)C=0;
 Sun->CurrentSun=Difficulty==0?400:300;Speed=1;UGameplayStatics::SetGlobalTimeDilation(GetWorld(),1);
 for(int R=0;R<5;++R){auto* M=GetWorld()->SpawnActor<ALawnMower>(FVector(-145,R*160,0),FRotator::ZeroRotator);M->Row=R;Mowers.Add(M);}
 Notify(TEXT("Посадите подсолнухи и защитите все пять дорожек."));
}
void AGameModePVZ::ToMenu(){ClearMatch();Phase=EGardenPhase::Menu;Speed=1;UGameplayStatics::SetGlobalTimeDilation(GetWorld(),1);}
void AGameModePVZ::PauseToggle(){if(Phase==EGardenPhase::Playing)Phase=EGardenPhase::Paused;else if(Phase==EGardenPhase::Paused)Phase=EGardenPhase::Playing;}
void AGameModePVZ::Tick(float D){
 Super::Tick(D);
 if(bSmoke&&SmokeClock>=0){SmokeClock+=D;if(SmokeClock>1){UE_LOG(LogTemp,Display,TEXT("GARDEN_SMOKE_COMPLETE"));FPlatformMisc::RequestExit(false);}return;}
 if(!IsRunning())return;TimeElapsed+=D;MessageTime=FMath::Max(0.f,MessageTime-D);
 for(float& C:Cooldowns)C=FMath::Max(0.f,C-D);
 Zombies.RemoveAll([](const TWeakObjectPtr<AZombieBase>& Z){return !Z.IsValid()||Z->IsActorBeingDestroyed();});
 SunClock-=D;if(SunClock<=0){SpawnSun(FVector(Random.FRandRange(50,1250),Random.RandRange(0,4)*160,360));SunClock=8;}
 if(RemainingSpawns>0){
  SpawnClock-=D;if(SpawnClock<=0){
   int Type=0;float Roll=Random.FRand();
   if(Mission>0&&WaveNumber>=2&&Roll>.6f)Type=Mission==1?4:5;else if(WaveNumber>=5&&Roll<.22f)Type=2;else if(WaveNumber>=3&&Roll<.45f)Type=1;else if(WaveNumber>=4&&Roll>.8f)Type=3;
   SpawnZombieInLane(Random.RandRange(0,4),Type);--RemainingSpawns;SpawnClock=FMath::Max(1.15f,3.3f-WaveNumber*.23f);
  }
 }else if(Zombies.IsEmpty()){
  if(WaveNumber>=TotalWaves){Finish(true);return;}
  NextWave-=D;if(NextWave<=0)StartNextWave();
 }
}
void AGameModePVZ::StartNextWave(){
 ++WaveNumber;
 if(Mission>0&&WaveNumber==TotalWaves){SpawnZombieInLane(2,Mission==1?6:7);Notify(TEXT("БОСС! Следите за предупреждением атаки."));}
 RemainingSpawns=GardenRules::WaveCount(WaveNumber)+(Difficulty==2?4:Difficulty==0?-2:0);SpawnClock=.3f;NextWave=12;
 Notify(WaveNumber==TotalWaves?TEXT("Последняя волна! Защитите сад!"):FString::Printf(TEXT("Волна %d из %d"),WaveNumber,TotalWaves));Sound(TEXT("Wave"));
}
AZombieBase* AGameModePVZ::SpawnZombieInLane(int Lane,int Type){
 auto* Z=GetWorld()->SpawnActor<AZombieBase>(FVector(1490,Lane*160,0),FRotator::ZeroRotator);
 if(Z){Z->SetRow(Lane);Z->Configure(Type);Z->MoveSpeed*=Difficulty==0?.85f:Difficulty==2?1.15f:1;Zombies.Add(Z);}return Z;
}
AZombieBase* AGameModePVZ::FindTarget(int R,float X)const{
 AZombieBase* Best=nullptr;float Near=FLT_MAX;
 for(auto& W:Zombies)if(auto* Z=W.Get())if(Z->CurrentHealth>0&&Z->Row==R&&Z->GetActorLocation().X>X&&Z->GetActorLocation().X<Near){Best=Z;Near=Z->GetActorLocation().X;}
 return Best;
}
bool AGameModePVZ::Place(int Kind,int R,int C){
 if(!IsRunning()||Kind<0||Kind>=GardenRules::PlantCount||!Grid||!Sun||!Grid->IsValidTile(R,C))return false;
 auto* Existing=Cast<APlantBase>(Grid->PlantAt(R,C));
 if(Grid->IsTileOccupied(R,C)){
  if(Kind!=0||!Existing||Existing->Kind!=0){Notify(TEXT("Улучшать можно только горохострел горохострелом."));return false;}
  if(Existing->Level>=GardenRules::MaxPeaLevel){Notify(TEXT("Горохострел уже максимального уровня."));return false;}
 }
 if(Cooldowns[Kind]>0){Notify(TEXT("Карточка ещё восстанавливается."));return false;}
 int Cost=Existing?GardenRules::UpgradeCost(Existing->Level):GardenRules::Cost(Kind);if(Sun->CurrentSun<Cost){Notify(TEXT("Не хватает солнца. Собирайте жёлтые значки."));return false;}
 if(Existing){
  if(!Existing->Upgrade())return false;
  Sun->TrySpendSun(Cost);Cooldowns[Kind]=GardenRules::Recharge(Kind);
  Burst(Existing->GetActorLocation()+FVector(0,0,85),FColor(255,211,70),1.4f);Sound(TEXT("Plant"),.65f);
  Notify(FString::Printf(TEXT("Горохострел: уровень %d! Залп из %d горошин."),Existing->Level,Existing->Level));return true;
 }
 auto* P=GetWorld()->SpawnActorDeferred<APlantBase>(APlantBase::StaticClass(),FTransform(Grid->GetTileWorldPosition(R,C)),nullptr,nullptr,ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
 if(!P)return false;
 P->Kind=Kind;P->MaxHealth=Kind==2?1200:Kind==7?400:180;P->SunCost=Cost;P->SetGridCoordinates(R,C);
 if(!Grid->TryPlacePlant(R,C,P)){P->Destroy();return false;}
 P->FinishSpawning(FTransform(Grid->GetTileWorldPosition(R,C)));P->ArrivalPose=.6f;
 Sun->TrySpendSun(Cost);Cooldowns[Kind]=GardenRules::Recharge(Kind);
 Burst(P->GetActorLocation()+FVector(0,0,10),FColor(147,208,97),.8f);Sound(TEXT("Plant"),.5f);return true;
}
bool AGameModePVZ::Shovel(int R,int C){
 if(!IsRunning()||!Grid)return false;
 if(auto* P=Cast<APlantBase>(Grid->PlantAt(R,C))){P->Destroy();Notify(TEXT("Клетка освобождена."));return true;}return false;
}
void AGameModePVZ::SpawnSun(FVector P){GetWorld()->SpawnActor<ASunPickup>(P,FRotator::ZeroRotator);}
void AGameModePVZ::Breach(int R){
 if(!IsRunning())return;
 if(Mowers.IsValidIndex(R)&&Mowers[R].IsValid()&&!Mowers[R]->bActivated){
  Mowers[R]->Activate();Sound(TEXT("Explosion"),.35f);Notify(TEXT("Газонокосилка спасает дорожку!"));
  for(auto& W:Zombies)if(auto* Z=W.Get())if(Z->Row==R&&Z->GetActorLocation().X<-70)Z->TakeDamageFromPlant(10000);
 }else{
  // A mower already sweeping still protects the house from the zombies it triggered on.
  if(Mowers.IsValidIndex(R)&&Mowers[R].IsValid()&&Mowers[R]->GetActorLocation().X<0)return;
  Finish(false);
 }
}
void AGameModePVZ::Finish(bool Won){
 if(!IsRunning())return;Phase=Won?EGardenPhase::Won:EGardenPhase::Lost;Speed=1;UGameplayStatics::SetGlobalTimeDilation(GetWorld(),1);
 if(Save){if(Won){++Save->Wins;Save->UnlockedMission=FMath::Max(Save->UnlockedMission,FMath::Min(2,Mission+1));}Save->BestKills=FMath::Max(Save->BestKills,Kills);SaveSettings();}
 if(Won)Sound(TEXT("Win"));UE_LOG(LogTemp,Display,TEXT("GARDEN_RESULT %s kills=%d wave=%d"),Won?TEXT("WIN"):TEXT("LOSS"),Kills,WaveNumber);
}
void AGameModePVZ::Burst(FVector P,FColor C,float S){
 int Count=0;for(TActorIterator<AGardenBurst> It(GetWorld());It;++It)if(++Count>24)return;
 if(auto* B=GetWorld()->SpawnActor<AGardenBurst>(P,FRotator::ZeroRotator))B->Init(C,S);
}
void AGameModePVZ::Sound(const TCHAR* N,float V){if(bSound)if(auto* S=Sounds.Find(N))UGameplayStatics::PlaySound2D(GetWorld(),*S,V);}
void AGameModePVZ::Notify(const FString& T){Message=T;MessageTime=4;}
void AGameModePVZ::SaveSettings(){
 if(!Save||bSmoke)return;Save->Quality=Quality;Save->Difficulty=Difficulty;Save->bSound=bSound;UGameplayStatics::SaveGameToSlot(Save,TEXT("GardenDefense"),0);
}
void AGameModePVZ::ApplyQuality(){
 if(auto* V=IConsoleManager::Get().FindConsoleVariable(TEXT("r.MaxAnisotropy")))V->Set(Quality==2?16:8,ECVF_SetByCode);
 if(auto* Settings=UGameUserSettings::GetGameUserSettings()){Settings->SetOverallScalabilityLevel(Quality);Settings->SetShadowQuality(Quality+1);Settings->SetPostProcessingQuality(Quality==0?0:2);Settings->SetViewDistanceQuality(2);Settings->SetTextureQuality(Quality==2?3:Quality+1);Settings->SetResolutionScaleValueEx(100);Settings->SetFrameRateLimit(60);Settings->ApplyNonResolutionSettings();}
 if(FParse::Param(FCommandLine::Get(),TEXT("GardenRTX"))){
  auto Set=[](const TCHAR* Name,int Value){if(auto* V=IConsoleManager::Get().FindConsoleVariable(Name))V->Set(Value,ECVF_SetByCode);};
  Set(TEXT("r.AntiAliasingMethod"),4);
  Set(TEXT("r.DynamicGlobalIlluminationMethod"),1);
  Set(TEXT("r.ReflectionMethod"),1);
  Set(TEXT("r.Lumen.HardwareRayTracing"),1);
  Set(TEXT("r.RayTracing.Shadows"),1);
  Set(TEXT("r.Lumen.DiffuseIndirect.Allow"),1);
  Set(TEXT("r.Lumen.Reflections.Allow"),1);
  UE_LOG(LogTemp,Display,TEXT("GARDEN_RTX_REQUESTED: Lumen HWRT, ray traced shadows, TSR; actual support must be checked in RHI log"));
  if(UDLSSLibrary::IsDLSSSupported()){
   Set(TEXT("r.AntiAliasingMethod"),2);
   if(auto* V=IConsoleManager::Get().FindConsoleVariable(TEXT("r.ScreenPercentage")))V->Set(FParse::Param(FCommandLine::Get(),TEXT("GardenDLSSQuality"))?66.667f:100.f,ECVF_SetByCode);
   UDLSSLibrary::EnableDLSS(true);
   UE_LOG(LogTemp,Display,TEXT("GARDEN_DLSS supported=1 enabled=%d mode=%s"),UDLSSLibrary::IsDLSSEnabled(),FParse::Param(FCommandLine::Get(),TEXT("GardenDLSSQuality"))?TEXT("Quality"):TEXT("DLAA native"));
  }else UE_LOG(LogTemp,Display,TEXT("GARDEN_DLSS unsupported; TSR fallback"));
 }
}
void AGameModePVZ::CycleQuality(){Quality=(Quality+1)%3;ApplyQuality();ApplyMissionLighting();SaveSettings();}
void AGameModePVZ::CycleDifficulty(){Difficulty=(Difficulty+1)%3;SaveSettings();}
void AGameModePVZ::ToggleSound(){bSound=!bSound;SaveSettings();}
void AGameModePVZ::Showcase(){
 StartGame();Sun->CurrentSun=9999;
 for(int R=0;R<5;++R)for(int C=0;C<4;++C){int K=C==0?1:C==3?2:(R+C)%3==0?3:0;Cooldowns[K]=0;Place(K,R,C);}
 for(int R:{0,2,3})if(auto* P=Cast<APlantBase>(Grid->PlantAt(R,1)))if(P->Kind==0){Cooldowns[0]=0;Place(0,R,1);if(R==3){Cooldowns[0]=0;Place(0,R,1);}}
 for(int I=0;I<10;++I){auto* Z=SpawnZombieInLane(I%5,I%4);Z->SetActorLocation(FVector(1050+(I/5)*230,(I%5)*160,0));}
 WaveNumber=4;RemainingSpawns=10;Sun->CurrentSun=225;SpawnClock=6;MessageTime=0;
}
void AGameModePVZ::ModelReview(){
 StartGame();ClearMatch();Phase=EGardenPhase::Paused;
 int Page=0;FParse::Value(FCommandLine::Get(),TEXT("GardenMission="),Page);Page=FMath::Clamp(Page,0,2);
 if(Page==2){
  for(int I=0;I<4;++I){
   FTransform T(FVector(80+I*200,320,0));
   auto* Nut=GetWorld()->SpawnActorDeferred<APlantBase>(APlantBase::StaticClass(),T);
   Nut->Kind=2;Nut->MaxHealth=1200;Nut->FinishSpawning(T);
   if(I>0)Nut->TakeDamageFromZombie(I==1?450:900);
   if(I==3){Nut->CurrentHealth=Nut->MaxHealth;Nut->BuildModel();}
  }
  return;
 }
 for(int I=0;I<4;++I){
  FTransform Transform(FVector(I*240,20,0));
  auto* Plant=GetWorld()->SpawnActorDeferred<APlantBase>(APlantBase::StaticClass(),Transform);
  Plant->Kind=Page*4+I;Plant->FinishSpawning(Transform);
 }
 for(int I=0;I<4;++I){auto* Z=SpawnZombieInLane(0,Page*4+I);Z->SetActorLocation(FVector(I*240,460,0));}
}
void AGameModePVZ::RunSmoke(){
 // Real actors and real production entry points, no test-only alternate combat implementation.
 SmokeClock=-1;StartGame();bSound=false;int Failures=0;
 auto Check=[&](bool OK,const TCHAR* Name){UE_LOG(LogTemp,Display,TEXT("GARDEN_CHECK %s %s"),OK?TEXT("PASS"):TEXT("FAIL"),Name);if(!OK)++Failures;};
 Check(Place(2,0,0),TEXT("walnut placement"));
 auto* Nut=Cast<APlantBase>(Grid->PlantAt(0,0));
 if(Nut){
  Nut->TakeDamageFromZombie(450);
  Check(Nut->CurrentHealth==750&&Nut->ShellDamageStage==1,TEXT("walnut first damage appearance"));
  Nut->TakeDamageFromZombie(450);
  Check(Nut->CurrentHealth==300&&Nut->ShellDamageStage==2,TEXT("walnut critical damage appearance"));
  Nut->Tick(.05f);Check(Nut->AnimationPivot->GetRelativeScale3D().Z<1,TEXT("walnut bite compression"));
  PlantFood=1;Check(FeedPlant(0,0)&&Nut->CurrentHealth==1200&&Nut->ShellDamageStage==0,TEXT("walnut healing restores shell"));
  Nut->TakeDamageFromZombie(1200);Check(!Grid->IsTileOccupied(0,0),TEXT("walnut death frees cell"));
 }
 StartGame();
 Check(Place(0,2,2),TEXT("plant placement"));Check(Sun->CurrentSun==200,TEXT("cost charged once"));
 Check(Cast<APlantBase>(Grid->PlantAt(2,2))->ArrivalPose>0,TEXT("successful planting starts arrival effect"));
 Check(!Place(0,2,3)&&Sun->CurrentSun==200,TEXT("cooldown rejects without charge"));
 Check(!Place(1,2,2),TEXT("occupied tile rejects"));
 auto* P=Cast<APlantBase>(Grid->PlantAt(2,2));P->TakeDamageFromZombie(9999);Check(!Grid->IsTileOccupied(2,2),TEXT("dead plant releases cell"));
 Sun->CurrentSun=500;Cooldowns[0]=0;Place(0,1,3);
 auto* Z=SpawnZombieInLane(1);Z->SetActorLocation(FVector(555,160,0));float HP=Cast<APlantBase>(Grid->PlantAt(1,3))->CurrentHealth;Z->Tick(1.1f);
 Check(Cast<APlantBase>(Grid->PlantAt(1,3))->CurrentHealth<HP,TEXT("zombie bites plant"));
 Check(Z->BitePose>0,TEXT("bite starts visible zombie reaction"));
 Z->Tick(.05f);const FTransform ZPose=Z->AnimationPivot->GetRelativeTransform();
 PauseToggle();Z->Tick(.3f);Check(Z->AnimationPivot->GetRelativeTransform().Equals(ZPose),TEXT("pause freezes zombie pose"));PauseToggle();
 auto* Shot=GetWorld()->SpawnActor<AProjectile>(FVector(430,160,80),FRotator::ZeroRotator);Shot->Row=1;Shot->bFrost=true;Shot->Damage=30;Shot->Tick(.5f);
 Check(Z->CurrentHealth==150&&Z->SlowRemaining>0,TEXT("swept projectile hits and slows"));
 auto* SunActor=GetWorld()->SpawnActor<ASunPickup>();int Before=Sun->CurrentSun;SunActor->Collect();SunActor->Collect();Check(Sun->CurrentSun==Before+25,TEXT("sun collected exactly once"));
 PauseToggle();float X=Z->GetActorLocation().X;Z->Tick(2);Check(Z->GetActorLocation().X==X,TEXT("pause freezes combat"));PauseToggle();
 Z->SetActorLocation(FVector(-140,160,0));Breach(1);Check(Mowers[1]->bActivated&&Z->CurrentHealth==0,TEXT("mower kills triggering zombie"));
 Mowers[1]->SetActorLocation(FVector(500,160,0));Breach(1);Check(Phase==EGardenPhase::Lost,TEXT("second breach loses"));
 StartGame();Check(Kills==0&&WaveNumber==0&&Zombies.IsEmpty()&&Mowers.Num()==5,TEXT("restart resets match"));
 Sun->CurrentSun=1000;Place(0,2,2);
 auto* UpgradePlant=Cast<APlantBase>(Grid->PlantAt(2,2));
 UpgradePlant->TakeDamageFromZombie(90);
 int UpgradeBefore=Sun->CurrentSun;
 Check(!Place(0,2,2)&&UpgradePlant->Level==1&&Sun->CurrentSun==UpgradeBefore,TEXT("upgrade respects card cooldown"));
 Cooldowns[0]=0;Sun->CurrentSun=149;
 Check(!Place(0,2,2)&&UpgradePlant->Level==1&&Sun->CurrentSun==149,TEXT("upgrade rejects insufficient sun without mutation"));
 Sun->CurrentSun=1000;
 Check(Place(0,2,2)&&UpgradePlant==Grid->PlantAt(2,2)&&UpgradePlant->Level==2&&Sun->CurrentSun==850&&FMath::IsNearlyEqual(UpgradePlant->CurrentHealth,120.f),TEXT("level two upgrade preserves actor and health ratio"));
 Check(UpgradePlant->UpgradePose>0,TEXT("successful upgrade starts gold effect"));
 Check(!Place(1,2,2)&&UpgradePlant->Level==2&&Sun->CurrentSun==850,TEXT("incompatible upgrade rejected"));
 Cooldowns[0]=0;
 Check(Place(0,2,2)&&UpgradePlant->Level==3&&Sun->CurrentSun==600&&FMath::IsNearlyEqual(UpgradePlant->CurrentHealth,160.f),TEXT("level three upgrade charges correct cost"));
 Cooldowns[0]=0;
 Check(!Place(0,2,2)&&UpgradePlant->Level==3&&Sun->CurrentSun==600&&Cooldowns[0]==0,TEXT("max level rejects without spending or cooldown"));
 auto* UpgradeTarget=SpawnZombieInLane(2);UpgradeTarget->SetActorLocation(FVector(900,320,0));
 UpgradePlant->ActionTimer=0;UpgradePlant->Tick(.01f);
 int VolleyCount=0;
 for(TActorIterator<AProjectile> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed()&&It->Row==2&&It->Damage==GardenRules::PeaDamage(3))++VolleyCount;
 Check(VolleyCount==3,TEXT("level three fires three enhanced projectiles"));
 Check(UpgradePlant->AttackPose>0,TEXT("attack starts visual recoil"));
 UpgradePlant->Tick(.04f);
 const FTransform Pose=UpgradePlant->AnimationPivot->GetRelativeTransform();
 const float RemainingPose=UpgradePlant->AttackPose;
 PauseToggle();UpgradePlant->Tick(.5f);
 Check(UpgradePlant->AnimationPivot->GetRelativeTransform().Equals(Pose)&&UpgradePlant->AttackPose==RemainingPose,TEXT("pause freezes plant pose"));
 PauseToggle();UpgradePlant->ActionTimer=10;UpgradePlant->Tick(.5f);
 Check(UpgradePlant->AttackPose==0,TEXT("recoil recovers without another attack"));
 UpgradePlant->Tick(.6f);Check(UpgradePlant->ArrivalPose==0&&UpgradePlant->UpgradePose==0,TEXT("placement and upgrade effects expire"));

 Check(Shovel(2,2)&&!Grid->IsTileOccupied(2,2),TEXT("upgraded plant removable with shovel"));
 StartGame();
 WaveNumber=TotalWaves;Tick(.1f);Check(Phase==EGardenPhase::Won,TEXT("cleared final wave wins"));
 // Full normal-difficulty match: bot obeys prices and recharge times, collects
 // real suns and defends each lane. Fixed steps exercise the actual actors.
 Difficulty=1;StartGame();
 const float Step=.2f;
 for(int Frame=0;Frame<9000&&IsRunning();++Frame){
  for(TActorIterator<ASunPickup> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Collect();
  bool Planted=false;
  auto Buy=[&](int Kind,int R,int C){
   if(!Planted&&!Grid->IsTileOccupied(R,C)&&Cooldowns[Kind]<=0&&Sun->CurrentSun>=GardenRules::Cost(Kind))Planted=Place(Kind,R,C);
  };
  for(int R=0;R<5;++R)if(FindTarget(R,0))Buy(0,R,2);
  for(int R=0;R<5;++R)Buy(1,R,0);
  for(int R=0;R<5;++R)Buy(0,R,2);
  for(int R=0;R<5;++R)Buy(1,R,1);
  for(int R=0;R<5;++R)Buy(0,R,3);
  for(int R=0;R<5;++R)Buy(3,R,4);
  for(int R=0;R<5;++R)Buy(2,R,5);
  Tick(Step);
  for(TActorIterator<APlantBase> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
  for(TActorIterator<AZombieBase> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
  for(TActorIterator<AProjectile> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
  for(TActorIterator<ALawnMower> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
 }
 Check(Phase==EGardenPhase::Won&&Kills==104,TEXT("full eight-wave match winnable with normal economy"));
 UE_LOG(LogTemp,Display,TEXT("GARDEN_BALANCE seconds=%.1f kills=%d wave=%d sun=%d"),TimeElapsed,Kills,WaveNumber,Sun->CurrentSun);
 Failures+=RunExpansionChecks();SmokeClock=0;UE_LOG(LogTemp,Display,TEXT("GARDEN_SMOKE_FAILURES=%d"),Failures);
 if(Failures)FPlatformMisc::RequestExitWithStatus(false,1);
}




