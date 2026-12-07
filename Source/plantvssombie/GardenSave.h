#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "GardenSave.generated.h"
UCLASS()
class PLANTVSSOMBIE_API UGardenSave : public USaveGame {
 GENERATED_BODY()
public:
 UPROPERTY() int Wins=0;
 UPROPERTY() int UnlockedMission=0;
 UPROPERTY() int BestKills=0;
 UPROPERTY() int Quality=1;
 UPROPERTY() int Difficulty=1;
 UPROPERTY() bool bSound=true;
};
