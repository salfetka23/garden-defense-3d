#include "Projectile.h"
#include "GameModePVZ.h"
#include "ZombieBase.h"
#include "GardenRules.h"
#include "Engine/World.h"
AProjectile::AProjectile(){PrimaryActorTick.bCanEverTick=true;}
void AProjectile::BuildModel(){Ellipsoid(FVector::ZeroVector,FVector(10),bFrost?FColor(124,226,255):FColor(140,224,44),FRotator::ZeroRotator,8,6);Ellipsoid(FVector(-13,0,0),FVector(7,4,4),FColor(231,249,168),FRotator::ZeroRotator,6,4);Bake();}
void AProjectile::Tick(float D){
 Super::Tick(D);auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning())return;
 float X=GetActorLocation().X,End=X+Speed*D;AZombieBase* Best=nullptr;float BestX=FLT_MAX;
 for(auto& W:G->Zombies)if(auto* Z=W.Get())if(Z->CurrentHealth>0&&Z->Row==Row&&GardenRules::SegmentHit(X,End,Z->GetActorLocation().X,35)&&Z->GetActorLocation().X<BestX){Best=Z;BestX=Z->GetActorLocation().X;}
 if(Best){if(bFrost)Best->SlowRemaining=3.5f;Best->TakeDamageFromPlant(Damage);G->Burst(Best->GetActorLocation()+FVector(-30,0,90),bFrost?FColor(130,224,255):FColor(185,237,74),.45f);Destroy();return;}
 SetActorLocation(FVector(End,GetActorLocation().Y,GetActorLocation().Z));LifeTime-=D;if(LifeTime<=0||End>1630)Destroy();
}
