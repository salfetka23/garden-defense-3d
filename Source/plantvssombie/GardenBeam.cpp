#include "VoxelActor.h"
#include "GameModePVZ.h"
#include "Engine/World.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
AGardenBeam::AGardenBeam(){PrimaryActorTick.bCanEverTick=true;}
void AGardenBeam::Init(FVector Start,FVector End,FColor Color,float Radius){
 SetActorLocation(Start);Surface(.2f);Limb(FVector::ZeroVector,End-Start,Radius,Radius*.6f,Color,8);
 Limb(FVector::ZeroVector,End-Start,Radius*.35f,Radius*.22f,FColor(244,255,237),6);Bake();
 if(auto* Material=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Garden/Art/M_Energy.M_Energy")))Visual->SetMaterial(0,Material);
 Visual->SetCastShadow(false);
}
void AGardenBeam::Tick(float D){Super::Tick(D);auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning())return;Remaining-=D;if(Remaining<=0)Destroy();}
