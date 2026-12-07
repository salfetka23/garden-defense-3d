#pragma once
#include "CoreMinimal.h"
#include "VoxelActor.h"
#include "GridManager.generated.h"
USTRUCT(BlueprintType)
struct FGridTile {
 GENERATED_BODY()
 UPROPERTY(BlueprintReadOnly) int32 Row=0;
 UPROPERTY(BlueprintReadOnly) int32 Column=0;
 UPROPERTY(BlueprintReadOnly) FVector WorldPosition=FVector::ZeroVector;
 UPROPERTY(BlueprintReadOnly) AActor* OccupyingPlant=nullptr;
 bool IsOccupied() const {return IsValid(OccupyingPlant);}
};
UCLASS()
class PLANTVSSOMBIE_API AGridManager : public AVoxelActor {
 GENERATED_BODY()
public:
 AGridManager();
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 NumRows=5;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) int32 NumColumns=9;
 UPROPERTY(EditAnywhere,BlueprintReadWrite) float TileSize=160;
 UFUNCTION(BlueprintCallable) FVector GetTileWorldPosition(int32 Row,int32 Column) const;
 UFUNCTION(BlueprintCallable) bool IsValidTile(int32 Row,int32 Column) const;
 UFUNCTION(BlueprintCallable) bool IsTileOccupied(int32 Row,int32 Column) const;
 UFUNCTION(BlueprintCallable) bool TryPlacePlant(int32 Row,int32 Column,AActor* Plant);
 UFUNCTION(BlueprintCallable) void RemovePlant(int32 Row,int32 Column);
 UFUNCTION(BlueprintCallable) bool WorldPositionToTile(const FVector& P,int32& Row,int32& Column) const;
 AActor* PlantAt(int Row,int Column) const;
 virtual void BeginPlay() override;
 void BuildMeadow();
private:
 UPROPERTY() TArray<FGridTile> Tiles;
};
