#include "SunPickup.h"
#include "GameModePVZ.h"
#include "SunManager.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"
ASunPickup::ASunPickup(){PrimaryActorTick.bCanEverTick=true;}
void ASunPickup::BeginPlay(){
 Super::BeginPlay();Ellipsoid(FVector::ZeroVector,FVector(21,10,21),FColor(255,245,164),FRotator::ZeroRotator,24,16);
 for(int I=0;I<10;++I){float A=I*PI/5;Limb(FVector(FMath::Cos(A)*25,0,FMath::Sin(A)*25),FVector(FMath::Cos(A)*37,0,FMath::Sin(A)*37),5,0,FColor(255,184,20),4);}Bake();Visual->SetCastShadow(false);
 if(auto* Glow=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Garden/Art/M_Energy.M_Energy")))Visual->SetMaterial(0,Glow);
}
void ASunPickup::Tick(float D){
 Super::Tick(D);auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning())return;
 Age+=D;FVector P=GetActorLocation();P.Z=FMath::Max(58.f,P.Z-D*FallSpeed);SetActorLocation(P);
 Visual->SetRelativeRotation(FRotator(0,Age*35,0));Visual->SetRelativeLocation(FVector(0,0,FMath::Sin(Age*3)*5));if(Age>LifeTime)Destroy();
}
void ASunPickup::Collect(){
 if(bCollected)return;auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning()||!G->Sun)return;
 bCollected=true;G->Sun->AddSun(SunValue);G->Sound(TEXT("Collect"),.55f);G->Burst(GetActorLocation(),FColor(255,222,92),.7f);Destroy();
}
