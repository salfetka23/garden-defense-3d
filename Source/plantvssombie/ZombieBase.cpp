#include "ZombieBase.h"
#include "PlantBase.h"
#include "GameModePVZ.h"
#include "GridManager.h"
#include "ProceduralMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
AZombieBase::AZombieBase(){
 PrimaryActorTick.bCanEverTick=true;bDenseGeometry=true;
 AnimationPivot=CreateDefaultSubobject<USceneComponent>(TEXT("ZombieAnimationPivot"));
 AnimationPivot->SetupAttachment(RootComponent);
 Visual->SetupAttachment(AnimationPivot);ImportedVisual->SetupAttachment(AnimationPivot);
}
void AZombieBase::BeginPlay(){Super::BeginPlay();CurrentHealth=MaxHealth;BuildModel();}
void AZombieBase::Configure(int T){
 Variant=T;Shield=T==5?240:0;AbilityClock=8;WarningTime=0;WarningRow=-1;MaxHealth=T==1?360:T==2?600:T==3?125:180;MoveSpeed=T==3?43:T==2?18:23;
 if(T>=4){MaxHealth=T==4?270:T==5?360:T==6?4500:6500;MoveSpeed=T==4?20:T==5?19:12;}
 AttackDamage=T>=6?90:35;CurrentHealth=MaxHealth;SetActorScale3D(T>=6?FVector(1.6f):FVector(1));BuildModel();
}
void AZombieBase::BuildModel(){
 ImportedVisual->SetVisibility(false);
 ClearVoxels();FColor Skin(130,163,100),Dark(37,38,29),Cloth=Variant==3?FColor(158,50,32):FColor(103,66,45),Pants(49,83,114);
 if(Variant==2&&UseImportedModel(TEXT("Zombie"),90.f,190.f))return;
 Surface(.8f);
 for(int S:{-1,1}){
  Ellipsoid(FVector(-12,S*17,9),FVector(24,13,10),FColor(62,43,30));
  CurvedStem(FVector(-2-S*5,S*17,15),FVector(7+S*6,S*18,35),FVector(4,S*15,60),9,13,Pants);
  Box(FVector(-8,S*17,24),FVector(5,13,8),Skin);
  for(int I=0;I<3;++I)Box(FVector(-9,S*17-5+I*5,32),FVector(3,2,4),FColor(155,165,132));
 }
 SculptedBody(FVector(0,0,81),FVector(23,29,31),Cloth,3,FRotator(-8,0,0));
 for(int I=0;I<3;++I)Ellipsoid(FVector(-20,22,73+I*10),FVector(2.5,2.5,2.5),FColor(61,43,28),FRotator::ZeroRotator,6,4);
 OrientedBox(FVector(0,28,79),FVector(15,3,13),FColor(132,91,57),FRotator(0,0,-12));
 Ellipsoid(FVector(-19,7,86),FVector(6,19,23),FColor(227,219,173));
 // Folded jacket lapels and deliberately uneven cuffs.
 Limb(FVector(-20,22,105),FVector(-26,13,85),7,2,FColor(137,88,54),4);
 Limb(FVector(-20,-17,105),FVector(-26,2,85),7,2,FColor(137,88,54),4);
 Limb(FVector(-24,8,102),FVector(-27,8,71),4,6,FColor(165,42,28),4);
 for(int S:{-1,1}){
  CurvedStem(FVector(-3,S*26,96),FVector(-18,S*42,73),FVector(-47,S*35,82),10,6,Cloth);
  Ellipsoid(FVector(-54,S*35,82),FVector(13,9,7),Skin,FRotator::ZeroRotator,18,12);
  for(int I=0;I<3;++I)CurvedStem(FVector(-60,S*35+(I-1)*5,82),FVector(-72,S*35+(I-1)*6,85),FVector(-73+(I%2)*3,S*35+(I-1)*5,77),2.6f,1.5f,Skin);
  CurvedStem(FVector(-50,S*40,81),FVector(-57,S*46,76),FVector(-63,S*44,78),3.2f,2,Skin);
 }
 Limb(FVector(-5,0,99),FVector(-9,0,113),9,10,Skin);
 Surface(.64f);
 SculptedBody(FVector(-10,0,132),FVector(31,27,34),Skin,2,FRotator(8,0,0));
 Ellipsoid(FVector(5,25,132),FVector(8,5,12),Skin);
 Ellipsoid(FVector(5,29,132),FVector(4,2,7),FColor(89,119,70));
 Ellipsoid(FVector(-27,7,117),FVector(20,23,15),FColor(151,176,113),FRotator::ZeroRotator,24,16);
 Surface(.23f);
 Ellipsoid(FVector(-25,23,139),FVector(13,8,15),FColor(255,252,211),FRotator::ZeroRotator,24,16);
 Ellipsoid(FVector(-35,-9,138),FVector(8,11,12),FColor(255,252,211));
 Ellipsoid(FVector(-28,30,139),FVector(6,2.5,8),FColor(146,119,42),FRotator::ZeroRotator,18,12);
 Ellipsoid(FVector(-28,32,139),FVector(3.7,1.5,5.5),Dark);
 Ellipsoid(FVector(-42,-10,137),FVector(2,4,5),Dark);
 Ellipsoid(FVector(-29,31,142),FVector(1.8,1,2.2),FColor::White);
 Surface(.65f);
 CurvedStem(FVector(-36,24,147),FVector(-26,33,163),FVector(-14,26,149),3,2,FColor(107,141,80));
 CurvedStem(FVector(-35,26,128),FVector(-26,32,125),FVector(-17,26,128),1.4f,1.2f,FColor(88,118,63));
 Ellipsoid(FVector(-38,13,127),FVector(10,8,7),Skin);
 Ellipsoid(FVector(-32,21,116),FVector(13,3,7),Dark);
 for(int I=0;I<3;++I)Box(FVector(-40+I*7,24,119),FVector(5,3,6),FColor(251,238,183));
 for(int I=0;I<3;++I)Limb(FVector(I*9-9,-3,155),FVector(I*11-13,-4,165),1.6f,0,Dark,4);
 if(Variant==1){
  RoundedBox(FVector(-7,0,157),FVector(70,65,7),3,FColor(225,94,18));
  Limb(FVector(-7,0,160),FVector(-7,0,182),26,17,FColor(255,126,22),12);
  Limb(FVector(-7,0,182),FVector(-7,0,194),17,12,FColor(255,235,184),12);
  Limb(FVector(-7,0,194),FVector(-7,0,220),12,1,FColor(255,126,22),12);
 }else if(Variant==2){
  Surface(.28f,.8f);
  Limb(FVector(-7,0,153),FVector(-7,0,160),32,32,FColor(99,117,126),12);
  Limb(FVector(-7,0,160),FVector(-7,0,194),29,25,FColor(173,193,199),12);
  Limb(FVector(-7,0,193),FVector(-7,0,196),26,26,FColor(218,227,222),12);
  Limb(FVector(-6,29,168),FVector(-6,34,187),2,2,Dark,6);
  for(int S:{-1,1})Ellipsoid(FVector(-7,S*30,177),FVector(4,2,4),FColor(213,226,231),FRotator::ZeroRotator,8,6);
  CurvedStem(FVector(-7,-30,177),FVector(-7,0,233),FVector(-7,30,177),1.7f,1.7f,FColor(84,103,109));
  for(int I=0;I<3;++I)Limb(FVector(-24+I*7,25,171),FVector(-20+I*7,25,177),.7f,.5f,FColor(231,235,215),5);
 }else if(Variant==3){
  Ellipsoid(FVector(-10,0,151),FVector(30,26,9),FColor(222,65,30));
  Ellipsoid(FVector(-30,4,150),FVector(25,25,3),FColor(195,45,23));
 }
 AddSpecialModel();AddSculptDetails();Bake();
}
void AZombieBase::Tick(float D){
 Super::Tick(D);auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning()||CurrentHealth<=0)return;
 TickSpecial(D);BitePose=FMath::Max(0.f,BitePose-D);
 SlowRemaining=FMath::Max(0.f,SlowRemaining-D);Age+=D*(SlowRemaining>0?.55f:1.f);HitFlash=FMath::Max(0.f,HitFlash-D);CurrentTarget=nullptr;
 if(G->Grid)for(int C=8;C>=0;--C){
  auto* P=Cast<APlantBase>(G->Grid->PlantAt(Row,C));if(!IsValid(P))continue;
  float DX=GetActorLocation().X-P->GetActorLocation().X;if(DX>=-20&&DX<84){CurrentTarget=P;break;}
 }
 bIsBlocked=IsValid(CurrentTarget);
 if(bIsBlocked){AttackClock-=D;if(AttackClock<=0){CurrentTarget->TakeDamageFromZombie(AttackDamage);AttackClock=AttackInterval;BitePose=.32f;}}
 else if(!IsBoss()||GetActorLocation().X>1180){AttackClock=0;AddActorWorldOffset(FVector(-MoveSpeed*(SlowRemaining>0?.5f:1.f)*D,0,0));}
 const float Bite=FMath::Sin(PI*BitePose/.32f),Stride=bIsBlocked?.25f:1.f;
 AnimationPivot->SetRelativeRotation(FRotator(FMath::Sin(Age*5)*2*Stride+Bite*6,0,FMath::Sin(Age*4)*3*Stride));
 AnimationPivot->SetRelativeLocation(FVector(-Bite*9+HitFlash*35,0,FMath::Abs(FMath::Sin(Age*4))*3*Stride));
 AnimationPivot->SetRelativeScale3D(FVector(1+HitFlash*.6f,1,1));
 if(GetActorLocation().X<-130)G->Breach(Row);
}
void AZombieBase::TakeDamageFromPlant(float D){
 if(D<=0||CurrentHealth<=0||IsActorBeingDestroyed())return;
 if(Shield>0){float Absorb=FMath::Min(Shield,D);Shield-=Absorb;D-=Absorb;if(Shield<=0)BuildModel();}
 CurrentHealth=FMath::Max(0.f,CurrentHealth-D);HitFlash=.12f;
 if(CurrentHealth<=0){if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>()){++G->Kills;if(G->Kills%12==0)G->PlantFood=FMath::Min(5,G->PlantFood+1);G->Burst(GetActorLocation()+FVector(0,0,65),FColor(142,176,110));G->Sound(TEXT("Hit"),.25f);}Destroy();}
}
