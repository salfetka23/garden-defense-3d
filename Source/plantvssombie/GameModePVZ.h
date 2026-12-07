#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameModePVZ.generated.h"
class AGridManager;class ASunManager;class AZombieBase;class ALawnMower;class APlantBase;class UGardenSave;class USoundBase;
enum class EGardenPhase : uint8 {Menu,Playing,Paused,Won,Lost};
UCLASS()
class PLANTVSSOMBIE_API AGameModePVZ : public AGameModeBase {
 GENERATED_BODY()
public:
 AGameModePVZ();
 virtual void BeginPlay() override;
 virtual void Tick(float D) override;
 UPROPERTY() AGridManager* Grid=nullptr;
 UPROPERTY() ASunManager* Sun=nullptr;
 UPROPERTY() UGardenSave* Save=nullptr;
 UPROPERTY() TMap<FString,USoundBase*> Sounds;
 TArray<TWeakObjectPtr<AZombieBase>> Zombies;
 TArray<TWeakObjectPtr<ALawnMower>> Mowers;
 EGardenPhase Phase=EGardenPhase::Menu;
 int WaveNumber=0,Kills=0,RemainingSpawns=0,TotalWaves=8,Selected=0,Difficulty=1,Quality=1;
 float TimeElapsed=0,NextWave=22,SpawnClock=0,SunClock=6,MessageTime=0,Speed=1;
 float Cooldowns[8]={};
 int Mission=0,PlantFood=2;
 void SelectMission(int Index);
 void NextMission();
 bool FeedPlant(int Row,int Col);
 void ApplyMissionLighting();
 int RunExpansionChecks();
 void ExpansionShowcase();
 FString Message;
 bool bSound=true;
 FRandomStream Random;
 bool IsRunning() const {return Phase==EGardenPhase::Playing;}
 void StartGame();
 void ToMenu();
 void PauseToggle();
 void Finish(bool Won);
 bool Place(int Kind,int Row,int Col);
 bool Shovel(int Row,int Col);
 AZombieBase* SpawnZombieInLane(int Lane,int Type=0);
 AZombieBase* FindTarget(int Row,float X) const;
 void SpawnSun(FVector Position);
 void Breach(int Row);
 void Burst(FVector P,FColor C,float Scale=1);
 void Sound(const TCHAR* Name,float Volume=.6f);
 void Notify(const FString& Text);
 void SaveSettings();
 void ApplyQuality();
 void CycleQuality();
 void CycleDifficulty();
 void ToggleSound();
 bool bImportedVegetation=false; bool bImportedCottage=false;
 bool BuildVegetation();
 bool BuildCottage();
 void BuildGarden();
 void DecorateGarden(class AVoxelActor* Scene);
 void BuildLandscapeBackdrop(class AVoxelActor* Scene);
 void ClearMatch();
 void StartNextWave();
 void Showcase();
 void ModelReview();
 void RunSmoke();
 void RunUIProbe();
private:
 FTimerHandle UIProbeTimer;
 int UIProbeStep=0,UIProbeFailures=0;
 bool bSmoke=false;
 float SmokeClock=0;
};

