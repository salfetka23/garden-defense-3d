#pragma once
#include "CoreMinimal.h"
#include "VoxelActor.h"
#include "LawnMower.generated.h"
UCLASS()
class PLANTVSSOMBIE_API ALawnMower : public AVoxelActor {
 GENERATED_BODY()
public:
 ALawnMower();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 Row=0;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float Speed=800;
 UPROPERTY(BlueprintReadOnly) bool bActivated=false;
 UFUNCTION(BlueprintCallable) void Activate();
 virtual void BeginPlay() override;
 virtual void Tick(float D) override;
};
