#include "LawnMower.h"
#include "GameModePVZ.h"
#include "ZombieBase.h"
#include "GardenRules.h"
#include "Engine/World.h"
ALawnMower::ALawnMower(){PrimaryActorTick.bCanEverTick=true;}
void ALawnMower::BeginPlay(){
 Super::BeginPlay();Surface(.38f,.15f);
 Ellipsoid(FVector(0,0,23),FVector(45,34,16),FColor(206,45,34));
 Box(FVector(0,0,16),FVector(76,57,12),FColor(162,32,28));
 Surface(.55f,.45f);Ellipsoid(FVector(-8,0,43),FVector(23,20,16),FColor(56,67,73));
 for(int I=0;I<5;++I)Box(FVector(-20+I*6,0,56),FVector(3,27,3),FColor(139,154,155));
 Surface(.9f);
 for(int X:{-1,1})for(int Y:{-1,1}){
  Limb(FVector(X*29,Y*31,13),FVector(X*29,Y*43,13),14,14,FColor(28,33,30),12);
  Surface(.35f,.65f);Ellipsoid(FVector(X*29,Y*44,13),FVector(7,2,7),FColor(157,170,170));
  Surface(.9f);
 }
 Surface(.35f,.65f);
 for(int Y:{-1,1})Limb(FVector(-28,Y*24,30),FVector(-61,Y*25,92),3,3,FColor(157,177,175),8);
 Surface(.82f);Limb(FVector(-61,-28,92),FVector(-61,28,92),5,5,FColor(32,49,41),10);
 Surface(.4f,.2f);Ellipsoid(FVector(21,0,36),FVector(9,11,3),FColor(250,211,100));
 Bake();
}
void ALawnMower::Activate(){bActivated=true;}
void ALawnMower::Tick(float D){
 Super::Tick(D);auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning()||!bActivated)return;
 float X=GetActorLocation().X,End=X+Speed*D;
 for(auto& W:G->Zombies)if(auto* Z=W.Get())if(Z->Row==Row&&GardenRules::SegmentHit(X-65,End+65,Z->GetActorLocation().X,30))Z->TakeDamageFromPlant(10000);
 AddActorWorldOffset(FVector(Speed*D,0,0));if(End>1700)Destroy();
}
