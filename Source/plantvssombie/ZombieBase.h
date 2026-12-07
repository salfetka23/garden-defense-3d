#pragma once
#include "CoreMinimal.h"
#include "VoxelActor.h"
#include "ZombieBase.generated.h"
class APlantBase;
UCLASS(Blueprintable)
class PLANTVSSOMBIE_API AZombieBase : public AVoxelActor {
 GENERATED_BODY()
public:
 AZombieBase();
 UPROPERTY(VisibleAnywhere) USceneComponent* AnimationPivot;
 float BitePose=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float MaxHealth=180;
 UPROPERTY(BlueprintReadOnly) float CurrentHealth=180;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float MoveSpeed=23;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float AttackDamage=35;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float AttackInterval=1;
 UPROPERTY(BlueprintReadOnly) int32 Row=0;
 UPROPERTY(BlueprintReadOnly) APlantBase* CurrentTarget=nullptr;
 UPROPERTY(BlueprintReadOnly) bool bIsBlocked=false;
 UFUNCTION(BlueprintCallable) void SetRow(int32 R) {Row=R;}
 UFUNCTION(BlueprintCallable) void SetTarget(APlantBase* P) {CurrentTarget=P;bIsBlocked=P!=nullptr;}
 UFUNCTION(BlueprintCallable) void TakeDamageFromPlant(float Damage);
 void Configure(int Type);
 void BuildModel();
 void AddSpecialModel();
 void AddSculptDetails();
 void TickSpecial(float Delta);
 bool IsBoss() const {return Variant>=6;}
 float AbilityClock=8,WarningTime=0,Shield=0;
 int WarningRow=-1,WarningColumn=4;
 virtual void BeginPlay() override;
 virtual void Tick(float Delta) override;
 int Variant=0;
 float SlowRemaining=0,AttackClock=0,Age=0,HitFlash=0;
};
