#pragma once
#include "CoreMinimal.h"
#include "VoxelActor.h"
#include "Projectile.generated.h"
UCLASS()
class PLANTVSSOMBIE_API AProjectile : public AVoxelActor {
 GENERATED_BODY()
public:
 AProjectile();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float Damage=30;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float Speed=650;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float LifeTime=4;
 int Row=0;bool bFrost=false;
 void BuildModel();
 virtual void Tick(float D) override;
};
