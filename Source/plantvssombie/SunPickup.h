#pragma once
#include "CoreMinimal.h"
#include "VoxelActor.h"
#include "SunPickup.generated.h"
UCLASS()
class PLANTVSSOMBIE_API ASunPickup : public AVoxelActor {
 GENERATED_BODY()
public:
 ASunPickup();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 SunValue=25;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float LifeTime=18;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float FallSpeed=100;
 UFUNCTION(BlueprintCallable) void Collect();
 virtual void BeginPlay() override;
 virtual void Tick(float D) override;
 float Age=0;bool bCollected=false;
};
