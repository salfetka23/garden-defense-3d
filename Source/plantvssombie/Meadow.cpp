#include "GridManager.h"
#include "GameModePVZ.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"

void AGridManager::BuildMeadow()
{
 const auto* Game=GetWorld()->GetAuthGameMode<AGameModePVZ>();
 const int Quality=Game?FMath::Clamp(Game->Quality,0,2):1;
 const int PerTile=Quality==2?180:Quality==1?96:36;
 const TCHAR* Names[]={TEXT("Grass_main_fresh"),TEXT("Grass_main_fresh_001"),TEXT("Grass_main_fresh_002"),TEXT("Grass_tall_low"),TEXT("Grass_tall_low_001")};
 int Total=0;
 for(int Variant=0;Variant<5;++Variant){
  const FString Path=FString::Printf(TEXT("/Game/Garden/Meadow/Meshes/%s.%s"),Names[Variant],Names[Variant]);
  auto* Mesh=LoadObject<UStaticMesh>(nullptr,*Path);
  if(!Mesh){UE_LOG(LogTemp,Warning,TEXT("GARDEN_MEADOW missing %s; procedural lawn retained"),*Path);continue;}
  auto* Instances=NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
  AddInstanceComponent(Instances);Instances->SetupAttachment(RootComponent);
  Instances->SetStaticMesh(Mesh);Instances->SetMobility(EComponentMobility::Movable);
  Instances->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  Instances->SetCanEverAffectNavigation(false);
  // WPO animated cards receive scene shadows; avoid frozen RT card silhouettes.
  Instances->SetVisibleInRayTracing(false);Instances->SetCastShadow(false);
  Instances->SetCullDistances(5000,6500);Instances->SetBoundsScale(1.15f);
  Instances->RegisterComponent();
  const auto B=Mesh->GetBounds();
  const FVector Pivot(B.Origin.X,B.Origin.Y,B.Origin.Z-B.BoxExtent.Z);
  FRandomStream Random(12072026+Variant*173);
  auto Add=[&](FVector P,float Height){
   const float S=Height/FMath::Max(1.f,float(B.BoxExtent.Z*2));
   const FQuat Rotation=FRotator(0,Random.FRandRange(0,360),0).Quaternion();
   Instances->AddInstance(FTransform(Rotation,P-Rotation.RotateVector(Pivot*S),FVector(S)));
   ++Total;
  };
  if(Variant<3){
   for(int R=0;R<NumRows;++R)for(int C=0;C<NumColumns;++C)
    for(int I=Variant;I<PerTile;I+=3){
     // Jittered strata avoid dense accidental piles and keep cell borders readable.
     const int Side=FMath::CeilToInt(FMath::Sqrt(float(PerTile)));
     const float Step=(TileSize-14)/Side;
     FVector P(C*TileSize-TileSize*.5f+7+(I%Side+Random.FRand())*Step,
               R*TileSize-TileSize*.5f+7+(I/Side+Random.FRand())*Step,.4f);
     Add(P,Random.FRandRange(19,32));
    }
  }else{
   // Taller silhouettes live outside the planting surface, away from plant faces.
   for(int I=0;I<240;++I){
    float X=Random.FRandRange(-70,(NumColumns-1)*TileSize+70);
    float Y=(I%2)?-105.f:(NumRows-1)*TileSize+105.f;
    Add(FVector(X,Y+Random.FRandRange(-17,17),0),Random.FRandRange(30,44));
   }
  }
 }
 UE_LOG(LogTemp,Display,TEXT("GARDEN_MEADOW instances=%d quality=%d material=PBR_WIND"),Total,Quality);
}

