#include "GameModePVZ.h"
#include "GardenRules.h"
#include "GardenSave.h"
#include "GridManager.h"
#include "PlantBase.h"
#include "ZombieBase.h"
#include "SunManager.h"
#include "SunPickup.h"
#include "Projectile.h"
#include "LawnMower.h"
#include "EngineUtils.h"
#include "Engine/World.h"
int AGameModePVZ::RunExpansionChecks(){
 int Failures=0;auto Check=[&](bool OK,const TCHAR* Name){UE_LOG(LogTemp,Display,TEXT("GARDEN_CHECK %s %s"),OK?TEXT("PASS"):TEXT("FAIL"),Name);if(!OK)++Failures;};
 Mission=0;StartGame();Sun->CurrentSun=5000;
 Check(!Place(8,0,0)&&!Place(-1,0,0),TEXT("invalid plant kinds rejected"));
 Check(Place(5,0,1)&&Place(6,1,1)&&Place(7,2,1),TEXT("three expansion plants can be purchased"));
 auto* Fire=Cast<APlantBase>(Grid->PlantAt(0,1));auto* Laser=Cast<APlantBase>(Grid->PlantAt(1,1));auto* Boxer=Cast<APlantBase>(Grid->PlantAt(2,1));
 auto* A=SpawnZombieInLane(0);auto* B=SpawnZombieInLane(0);
 A->SetActorLocation(FVector(500,0,0));B->SetActorLocation(FVector(560,0,0));Fire->ActionTimer=0;Fire->Tick(.01f);
 Check(A->CurrentHealth==135&&B->CurrentHealth==135,TEXT("fire attack damages nearby group"));
 auto* C=SpawnZombieInLane(1);auto* E=SpawnZombieInLane(1);
 C->SetActorLocation(FVector(600,160,0));E->SetActorLocation(FVector(900,160,0));Laser->ActionTimer=0;Laser->Tick(.01f);
 Check(C->CurrentHealth==145&&E->CurrentHealth==145&&A->CurrentHealth==135,TEXT("laser pierces lane without hitting adjacent lane"));
 auto* F=SpawnZombieInLane(2);F->SetActorLocation(FVector(700,320,0));Boxer->ActionTimer=0;Boxer->Tick(.01f);
 Check(F->CurrentHealth==180,TEXT("boxer respects melee range"));F->SetActorLocation(FVector(330,320,0));Boxer->ActionTimer=0;Boxer->Tick(.01f);
 Check(F->CurrentHealth==130,TEXT("boxer melee damage"));
 PlantFood=1;Check(FeedPlant(1,1)&&PlantFood==0&&Laser->PowerTime==7,TEXT("plant food charged once and activates"));
 Check(!FeedPlant(1,1)&&!FeedPlant(4,8)&&PlantFood==0,TEXT("plant food cannot repeat or target empty cell"));
 PauseToggle();Laser->Tick(2);Check(Laser->PowerTime==7,TEXT("power duration freezes while paused"));PauseToggle();
 auto* Shield=SpawnZombieInLane(4,5);Shield->TakeDamageFromPlant(100);Check(Shield->Shield==140&&Shield->CurrentHealth==360,TEXT("shield absorbs damage"));
 Shield->TakeDamageFromPlant(200);Check(Shield->Shield==0&&Shield->CurrentHealth==300,TEXT("shield break passes overflow damage"));
 Mission=1;StartGame();WaveNumber=TotalWaves-1;StartNextWave();auto* Boss=Zombies.Last().Get();
 Check(TotalWaves==6&&Boss&&Boss->Variant==6,TEXT("desert final wave creates pharaoh"));
 Boss->AbilityClock=0;Boss->Tick(.1f);Check(Boss->WarningTime>2&&Boss->WarningRow>=0,TEXT("boss telegraphs before damage"));
 Sun->CurrentSun=5000;Place(2,Boss->WarningRow,4);auto* Wall=Cast<APlantBase>(Grid->PlantAt(Boss->WarningRow,4));float HP=Wall->CurrentHealth;
 Boss->Tick(2.6f);Check(Wall->CurrentHealth==HP-100&&Zombies.Num()==3,TEXT("pharaoh damages marked lane and summons two mummies"));
 Mission=2;StartGame();WaveNumber=TotalWaves-1;StartNextWave();Boss=Zombies.Last().Get();
 Check(Boss&&Boss->Variant==7&&Boss->MaxHealth==6500,TEXT("citadel final wave creates colossus"));
 Sun->CurrentSun=5000;Place(2,2,4);Wall=Cast<APlantBase>(Grid->PlantAt(2,4));Boss->WarningRow=2;Boss->WarningColumn=4;Boss->WarningTime=.1f;Boss->Tick(.2f);
 Check(Wall->CurrentHealth==1050,TEXT("colossus missile damages marked cells"));
 Phase=EGardenPhase::Playing;PlantFood=4;Kills=11;auto* Reward=SpawnZombieInLane(0);Reward->TakeDamageFromPlant(10000);Check(PlantFood==5,TEXT("kill reward grants capped plant food"));
 int SavedUnlock=Save?Save->UnlockedMission:0;Mission=0;if(Save)Save->UnlockedMission=0;Finish(true);
 Check(!Save||Save->UnlockedMission==1,TEXT("mission victory unlocks next mission"));if(Save)Save->UnlockedMission=SavedUnlock;
 for(int Level=1;Level<=2;++Level){
  Mission=Level;Difficulty=1;StartGame();const float Step=.2f;
  for(int Frame=0;Frame<12000&&IsRunning();++Frame){
   for(TActorIterator<ASunPickup> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Collect();
   bool Bought=false;
   auto Buy=[&](int K,int R,int Col){if(!Bought&&!Grid->IsTileOccupied(R,Col)&&Cooldowns[K]<=0&&Sun->CurrentSun>=GardenRules::Cost(K))Bought=Place(K,R,Col);};
   for(int R=0;R<5;++R)if(FindTarget(R,0))Buy(0,R,2);
   for(int R=0;R<5;++R)Buy(1,R,0);
   for(int R=0;R<5;++R)Buy(0,R,2);
   for(int R=0;R<5;++R)Buy(1,R,1);
   for(int R=0;R<5;++R)Buy(6,R,3);
   for(int R=0;R<5;++R)Buy(5,R,4);
   for(int R=0;R<5;++R)Buy(2,R,5);
   for(int R=0;R<5;++R)Buy(0,R,6);
   for(int R=0;R<5;++R)if(auto* P=Cast<APlantBase>(Grid->PlantAt(R,2)))if(!Bought&&P->Kind==0&&P->Level<3&&Cooldowns[0]<=0&&Sun->CurrentSun>=GardenRules::UpgradeCost(P->Level))Bought=Place(0,R,2);
   for(auto& Weak:Zombies)if(auto* Z=Weak.Get())if(Z->IsBoss()&&PlantFood>0)FeedPlant(Z->Row,3);
   Tick(Step);
   for(TActorIterator<APlantBase> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
   for(TActorIterator<AZombieBase> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
   for(TActorIterator<AProjectile> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
   for(TActorIterator<ALawnMower> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
   for(TActorIterator<AGardenBeam> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
   for(TActorIterator<AGardenBurst> It(GetWorld());It;++It)if(!It->IsActorBeingDestroyed())It->Tick(Step);
  }
  Check(Phase==EGardenPhase::Won,Level==1?TEXT("full desert mission winnable with normal economy"):TEXT("full citadel mission winnable with normal economy"));
  UE_LOG(LogTemp,Display,TEXT("GARDEN_CAMPAIGN mission=%d seconds=%.1f kills=%d wave=%d"),Level,TimeElapsed,Kills,WaveNumber);
 }
 if(Save)Save->UnlockedMission=SavedUnlock;
 ClearMatch();Mission=0;Phase=EGardenPhase::Menu;return Failures;
}
