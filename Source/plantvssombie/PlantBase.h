#pragma once
#include "CoreMinimal.h"
#include "VoxelActor.h"
#include "PlantBase.generated.h"
UCLASS(Blueprintable)
class PLANTVSSOMBIE_API APlantBase : public AVoxelActor {
 GENERATED_BODY()
public:
 APlantBase();
 UPROPERTY(VisibleAnywhere) USceneComponent* AnimationPivot;
 UPROPERTY(EditDefaultsOnly,BlueprintReadOnly) float MaxHealth=180;
 UPROPERTY(BlueprintReadOnly) float CurrentHealth=180;
 UPROPERTY(EditDefaultsOnly,BlueprintReadOnly) int32 SunCost=100;
 UPROPERTY(EditDefaultsOnly,BlueprintReadOnly) float RechargeTime=3;
 UPROPERTY(BlueprintReadOnly) int32 Row=-1;
 UPROPERTY(BlueprintReadOnly) int32 Column=-1;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 Kind=0;
 UPROPERTY(BlueprintReadOnly) int32 Level=1;
 int32 ShellDamageStage=0;
 int32 GetShellDamageStage() const { const float Ratio=CurrentHealth/FMath::Max(1.f,MaxHealth);return Ratio<=.33f?2:Ratio<=.66f?1:0; }
 bool Upgrade();
 UFUNCTION(BlueprintCallable) virtual void TakeDamageFromZombie(float DamageAmount);
 UFUNCTION(BlueprintCallable) void SetGridCoordinates(int32 R,int32 C) {Row=R;Column=C;}
 UFUNCTION(BlueprintImplementableEvent) void OnPlantDied();
 virtual void BeginPlay() override;
 virtual void Tick(float Delta) override;
 virtual void EndPlay(const EEndPlayReason::Type Reason) override;
 void BuildModel();
 void BuildSpecialModel();
 void AddSculptDetails();
 float PowerTime=0;
 float ActionTimer=0,Age=0,HitFlash=0;
 float AttackPose=0,CollectPose=0,ArrivalPose=0,UpgradePose=0;
};
