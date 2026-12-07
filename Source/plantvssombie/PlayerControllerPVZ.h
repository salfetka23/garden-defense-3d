#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerControllerPVZ.generated.h"
class APlantBase;
UCLASS()
class PLANTVSSOMBIE_API APlayerControllerPVZ : public APlayerController {
 GENERATED_BODY()
public:
 APlayerControllerPVZ();
 virtual void BeginPlay() override;
 virtual void SetupInputComponent() override;
 virtual void PlayerTick(float Delta) override;
 UPROPERTY(BlueprintReadWrite) TSubclassOf<APlantBase> SelectedPlantClass;
 UPROPERTY(BlueprintReadOnly) int32 SelectedPlantCost=100;
 UFUNCTION(BlueprintCallable) void SelectPlant(TSubclassOf<APlantBase> PlantClass,int32 Cost);
 UFUNCTION(BlueprintCallable) void CancelSelection();
 bool HoverCell(int& R,int& C) const;
 void OnLeftClick();void OnRightClick();void PauseGame();void Restart();void Faster();
 void One();void Two();void Three();void Four();void Five();void Six();
 void Seven();void Eight();void Nine();void Food();
 UPROPERTY() class ACameraActor* GardenCamera=nullptr;
};
