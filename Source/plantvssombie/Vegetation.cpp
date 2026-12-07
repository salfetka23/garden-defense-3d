#include "GameModePVZ.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"

bool AGameModePVZ::BuildVegetation(){
 auto* Oak=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Garden/Hero/Oak/SM_Oak.SM_Oak"));
 if(!Oak)return false;
 auto Place=[&](UStaticMesh* Mesh,FVector P,float Height,float Yaw){
  if(!Mesh)return;
  auto* A=GetWorld()->SpawnActor<AStaticMeshActor>();auto* C=A->GetStaticMeshComponent();
  C->SetMobility(EComponentMobility::Movable);C->SetStaticMesh(Mesh);C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  const auto B=Mesh->GetBounds();const float Scale=Height/FMath::Max(1.f,float(B.BoxExtent.Z*2));
  const FRotator R(0,Yaw,0);FVector Pivot(B.Origin.X,B.Origin.Y,B.Origin.Z-B.BoxExtent.Z);
  A->SetActorTransform(FTransform(R,P-R.RotateVector(Pivot*Scale),FVector(Scale)));
  C->SetBoundsScale(1.04f);
 };
 int I=0;
 for(FVector P:{FVector(-390,-430,0),FVector(90,-485,0),FVector(1200,-490,0),FVector(-420,960,0),FVector(1370,970,0)})
  { Place(Oak,P,300+(I%3)*24,I*73.f); ++I; }
 // Lighter textured variants form the second depth layer.
 FRandomStream R(7122026);
 for(int J=0;J<24;++J){
  const FString N=FString::Printf(TEXT("main_%03d"),6+J%5);
  auto* Tree=LoadObject<UStaticMesh>(nullptr,*FString::Printf(TEXT("/Game/Garden/Vegetation/Trees/%s.%s"),*N,*N));
  FVector P(-850+J*135+R.FRandRange(-30,30),-650-R.FRandRange(0,400),0);
  float T=FMath::Clamp((-P.Y-430.f)/2500.f,0.f,1.f),Fade=FMath::SmoothStep(0.f,.18f,T);
  float Ridge=.5f+.26f*FMath::Sin(P.X*.0022f+T*7)+.16f*FMath::Cos(P.X*.0041f-T*5);
  P.Z=-10+Fade*(30+T*310*Ridge+24*FMath::Sin(P.X*.006f+P.Y*.004f));
  Place(Tree,P,R.FRandRange(250,400),R.FRandRange(0,360));
 }
 for(int J=0;J<120;++J){
  const FString N=FString::Printf(TEXT("Bush_%s_%03d_LOD0"),J%3?TEXT("small"):TEXT("medium"),1+J%5);
  auto* Bush=LoadObject<UStaticMesh>(nullptr,*FString::Printf(TEXT("/Game/Garden/Vegetation/Bushes/%s.%s"),*N,*N));
  FVector P(-60+(J/2)*24+R.FRandRange(-9,9),(J%2)?880.f+R.FRandRange(-25,25):-345.f+R.FRandRange(-35,35),0);
  Place(Bush,P,R.FRandRange(55,100),R.FRandRange(0,360));
 }
 auto* Bush=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/Garden/Vegetation/Bushes/Bush_medium_001_LOD0.Bush_medium_001_LOD0"));
 for(int J=0;J<16;++J)Place(Bush,FVector(-285+R.FRandRange(-12,12),-140+J*57,0),55+J%4*12,J*62);
 UE_LOG(LogTemp,Display,TEXT("GARDEN_VEGETATION hero_oaks=5 backdrop_trees=24 bushes=136"));
 return true;
}


