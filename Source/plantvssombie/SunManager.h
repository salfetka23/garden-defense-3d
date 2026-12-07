#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SunManager.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSunChanged,int32,NewSun);
UCLASS()
class PLANTVSSOMBIE_API ASunManager : public AActor {
 GENERATED_BODY()
public:
 ASunManager();
 UPROPERTY(BlueprintAssignable) FOnSunChanged OnSunChanged;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 StartingSun=300;
 UPROPERTY(BlueprintReadOnly) int32 CurrentSun=300;
 UFUNCTION(BlueprintCallable) bool TrySpendSun(int32 Amount);
 UFUNCTION(BlueprintCallable) void AddSun(int32 Amount);
};
