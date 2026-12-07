#include "GridManager.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
AGridManager::AGridManager() { PrimaryActorTick.bCanEverTick=false; }
void AGridManager::BeginPlay() {
 Super::BeginPlay();
 for(int R=0;R<NumRows;++R) for(int C=0;C<NumColumns;++C) {
  FGridTile T; T.Row=R; T.Column=C; T.WorldPosition=GetActorLocation()+FVector(C*TileSize,R*TileSize,0); Tiles.Add(T);
  Box(FVector(C*TileSize,R*TileSize,-10),FVector(TileSize-1,TileSize-1,20),(R+C)%2?FColor(65,115,45):FColor(76,129,49));
  FRandomStream Grass(1709+R*193+C*37);
  for(int I=0;I<1000;++I){
   FVector P(C*TileSize+Grass.FRandRange(-79,79),R*TileSize+Grass.FRandRange(-79,79),.3);
   float Patch=.5f+.5f*FMath::Sin(P.X*.032f+FMath::Sin(P.Y*.021f)*2);
   float A=Grass.FRandRange(0,2*PI),H=Grass.FRandRange(10,21)+Patch*6,W=Grass.FRandRange(.65f,1.3f);
   FColor Color(54+Patch*24+Grass.RandRange(0,12),112+Patch*30+Grass.RandRange(0,14),40+Patch*15);
   GrassBlade(P,H,W,A,Color);
  }
 }
 Bake();
 // Procedural grass WPO is not reflected in its RT acceleration structure.
 // Exclude the lawn as a ray occluder to avoid frozen, speckled self-shadows.
 // It still receives lighting/shadows from the characters and scenery.
 Visual->SetVisibleInRayTracing(false);
 if(auto* M=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Garden/Art/M_Grass.M_Grass")))Visual->SetMaterial(0,M);
 BuildMeadow();
}
bool AGridManager::IsValidTile(int32 R,int32 C) const {return R>=0&&C>=0&&R<NumRows&&C<NumColumns&&Tiles.IsValidIndex(R*NumColumns+C);}
FVector AGridManager::GetTileWorldPosition(int32 R,int32 C) const { return GetActorLocation()+FVector(C*TileSize,R*TileSize,0); }
bool AGridManager::IsTileOccupied(int32 R,int32 C) const {return !IsValidTile(R,C)||Tiles[R*NumColumns+C].IsOccupied();}
bool AGridManager::TryPlacePlant(int32 R,int32 C,AActor* P) {
 if(!IsValid(P)||IsTileOccupied(R,C)) return false;
 Tiles[R*NumColumns+C].OccupyingPlant=P; P->SetActorLocation(GetTileWorldPosition(R,C)); return true;
}
void AGridManager::RemovePlant(int32 R,int32 C) {if(IsValidTile(R,C)) Tiles[R*NumColumns+C].OccupyingPlant=nullptr;}
AActor* AGridManager::PlantAt(int R,int C) const {return IsValidTile(R,C)?Tiles[R*NumColumns+C].OccupyingPlant:nullptr;}
bool AGridManager::WorldPositionToTile(const FVector& P,int32& R,int32& C) const {
 FVector L=P-GetActorLocation(); C=FMath::FloorToInt((L.X+TileSize/2)/TileSize); R=FMath::FloorToInt((L.Y+TileSize/2)/TileSize);
 return IsValidTile(R,C);
}
