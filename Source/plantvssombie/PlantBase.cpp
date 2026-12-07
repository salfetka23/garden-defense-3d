#include "PlantBase.h"
#include "GameModePVZ.h"
#include "GridManager.h"
#include "Projectile.h"
#include "ZombieBase.h"
#include "ProceduralMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GardenRules.h"
APlantBase::APlantBase() {
 PrimaryActorTick.bCanEverTick=true;bDenseGeometry=true;
 AnimationPivot=CreateDefaultSubobject<USceneComponent>(TEXT("PlantAnimationPivot"));
 AnimationPivot->SetupAttachment(RootComponent);
 Visual->SetupAttachment(AnimationPivot);ImportedVisual->SetupAttachment(AnimationPivot);
}
void APlantBase::BeginPlay() {Super::BeginPlay();CurrentHealth=MaxHealth;ActionTimer=Kind==1?5.f:Kind==4?1.4f:.4f;BuildModel();}
bool APlantBase::Upgrade() {
 if(Kind!=0||Level>=GardenRules::MaxPeaLevel||CurrentHealth<=0||IsActorBeingDestroyed())return false;
 float HealthRatio=CurrentHealth/MaxHealth;
 ++Level;MaxHealth=GardenRules::PeaHealth(Level);CurrentHealth=MaxHealth*HealthRatio;
 BuildModel();UpgradePose=.8f;return true;
}
void APlantBase::BuildModel() {
 ImportedVisual->SetVisibility(false);
 ClearVoxels();FColor Green(48,135,43),Light(113,205,48),Dark(28,46,24),Cream(255,252,221);
 if((Kind==3||Kind==5)&&UseImportedModel(Kind==3?TEXT("FrostPeashooter"):TEXT("FirePeashooter"),90.f)){
  if(Kind==3){
   Surface(.22f,.12f);
   for(int I=0;I<7;++I){float A=I*2*PI/7;FVector P(-12+FMath::Cos(A)*14,FMath::Sin(A)*14,98);
    Limb(P,P+FVector(FMath::Cos(A)*7,FMath::Sin(A)*7,20+(I%3)*6),3.5f,0,FColor(157,235,255),6);
   }
  }else{
   Surface(.52f);
   for(int I=0;I<7;++I)LeafBlade(FVector(-24,0,78),34,8,18,I%2?FColor(255,183,35):FColor(235,77,19),FRotator(40,I*51,0));
  }
  Bake();return;
 }
 if((Kind==0||Kind==1)&&UseImportedModel(Kind==0?TEXT("Peashooter"):TEXT("Sunflower"),Kind==0?90.f:180.f)){
  if(Kind==0){
   Surface(.65f);
   for(int I=0;I<5;++I)LeafBlade(FVector(-8,0,5),34,9,12,FColor(67,144,44),FRotator(5,30+I*72,0));
   for(int S:{-1,1}){
    LeafBlade(FVector(-25,S*8,83),24,7,12,FColor(95,166,49),FRotator(28,S*145,0));
    CurvedStem(FVector(-4,S*9,21),FVector(-15,S*17,40),FVector(-7,S*8,62),1.2f,.4f,FColor(135,185,69));
   }
  }
  if(Kind==0&&Level>1){
   Surface(.32f,.45f);
   for(int I=0;I<Level;++I)Ellipsoid(FVector(-12+I*12,0,116),FVector(4,7,7),Level==3?FColor(255,191,40):FColor(126,215,179));
  }
  if(Kind==0)Bake();
  return;
 }
 Surface(.48f);
 auto Leaf=[&](FVector P,FRotator R){
  LeafBlade(P-R.RotateVector(FVector(25,0,0)),55,17,9,Green,R);
 };
 for(int I=0;I<4;++I)LeafBlade(FVector(0,0,6),49,18,8,I%2?Green:Light,FRotator(0,45+I*90,0));
 if(Kind>=5){BuildSpecialModel();AddSculptDetails();Bake();return;}
 if(Kind==2) {
  ShellDamageStage=GetShellDamageStage();
  Surface(.85f);
  SculptedBody(FVector(0,0,57),FVector(43,35,53),FColor(196,139,73),1);
  for(int S:{-1,1}){
   Surface(.24f);Ellipsoid(FVector(S*15,33,79),FVector(11,7,15),Cream,FRotator::ZeroRotator,20,14);
   Ellipsoid(FVector(S*15+2,39,80),FVector(5,2.5,8),FColor(89,58,26),FRotator::ZeroRotator,16,10);
   Ellipsoid(FVector(S*15+2,41,80),FVector(3,1.5,5.5),Dark);
   Ellipsoid(FVector(S*15,42,84),FVector(2,1,2.5),FColor::White);
   Surface(.8f);CurvedStem(FVector(S*15-10,29,97),FVector(S*15,33,102),FVector(S*15+9,29,98),1.4f,1,FColor(126,76,33));
  }
  CurvedStem(FVector(-10,34,51),FVector(0,40,ShellDamageStage?57:44),FVector(10,34,51),1.7f,1.3f,Dark);
  // Cracks follow the shell surface and stay clear of the eyes.
  auto ShellPoint=[](float X,float Z){return FVector(X,35*FMath::Sqrt(FMath::Max(.02f,1-X*X/(43*43)-(Z-57)*(Z-57)/(53*53)))+1.2f,Z);};
  for(int I=0;I<ShellDamageStage+1;++I){
   float Side=I%2?-1.f:1.f;float Z=I==2?28.f:54.f;
   if(ShellDamageStage==0)break;
   Surface(.94f);
   CurvedStem(ShellPoint(Side*30,Z+16),ShellPoint(Side*25,Z+6),ShellPoint(Side*31,Z-6),.85f,1.1f,FColor(91,53,25));
   CurvedStem(ShellPoint(Side*25,Z+6),ShellPoint(Side*17,Z+3),ShellPoint(Side*20,Z-4),.75f,.25f,FColor(105,62,28));
  }
  // Small shell dimples and a softer lower lip add readable facial volume.
  Surface(.84f);
  for(int Side:{-1,1})for(int I=0;I<3;++I)Ellipsoid(ShellPoint(Side*(24+I*2),57-I*4),FVector(1.3,.65,1.7),FColor(159,100,44),FRotator::ZeroRotator,10,6);

 } else if(Kind==1) {
  CurvedStem(FVector(0,0,7),FVector(-13,0,44),FVector(0,0,92),7,5,Green);
  Leaf(FVector(-19,0,39),FRotator(30,0,0));Leaf(FVector(20,0,52),FRotator(-25,0,0));
  int FaceStart=Vertices.Num();FVector FaceCenter(0,0,96);
  for(int I=0;I<14;++I){float A=(I+.5f)*2*PI/14;
   LeafBlade(FaceCenter+FVector(FMath::Cos(A)*20,-8,FMath::Sin(A)*20),39,8,8,FColor(239,155,24),FRotator(FMath::RadiansToDegrees(A),0,90));
  }
  for(int I=0;I<14;++I){float A=I*2*PI/14;
   LeafBlade(FaceCenter+FVector(FMath::Cos(A)*19,-3,FMath::Sin(A)*19),34,10,5,FColor(255,180+(I%2)*25,22),FRotator(FMath::RadiansToDegrees(A),0,90));
  }
  Surface(.64f);Ellipsoid(FaceCenter+FVector(0,5,0),FVector(30,13,30),FColor(148,80,28),FRotator::ZeroRotator,28,18);
  Ellipsoid(FaceCenter+FVector(0,15,0),FVector(25,7,25),FColor(197,128,51),FRotator::ZeroRotator,24,16);
  for(int I=0;I<18;++I){float A=I*2*PI/18;Ellipsoid(FaceCenter+FVector(FMath::Cos(A)*24,17,FMath::Sin(A)*24),FVector(1.5,1.5,2),FColor(114,65,26),FRotator::ZeroRotator,6,4);}
  for(int S:{-1,1}){
   Ellipsoid(FaceCenter+FVector(S*16,22,-5),FVector(5,1.5,3.5),FColor(229,135,61),FRotator::ZeroRotator,12,8);
   Surface(.2f);Ellipsoid(FaceCenter+FVector(S*10,21,7),FVector(5,3,9),Dark,FRotator::ZeroRotator,16,12);
   Ellipsoid(FaceCenter+FVector(S*10-1,24,11),FVector(1.8,1,2.8),Cream);
  }
  CurvedStem(FaceCenter+FVector(-10,22,-8),FaceCenter+FVector(0,26,-20),FaceCenter+FVector(10,22,-8),1.6f,1.6f,Dark);
  FRotator Tilt(0,0,-23);
  for(int I=FaceStart;I<Vertices.Num();++I){Vertices[I]=FaceCenter+Tilt.RotateVector(Vertices[I]-FaceCenter);Normals[I]=Tilt.RotateVector(Normals[I]);}
 } else if(Kind==4) {
  Surface(.25f);
  for(int S:{-1,1}){
   SculptedBody(FVector(S*25,0,35),FVector(28,25,30),S<0?FColor(206,27,37):FColor(239,48,39),5);
   for(int E:{-1,1}){
    Ellipsoid(FVector(S*25+E*9,22,44),FVector(7,4,9),Cream,FRotator::ZeroRotator,18,12);
    Ellipsoid(FVector(S*25+E*9+2,25.5,44),FVector(3,1.5,5),Dark);
    CurvedStem(FVector(S*25+E*9-6,24,54-E*2),FVector(S*25+E*9,26,54),FVector(S*25+E*9+6,24,54+E*2),1.8f,1.8f,Dark);
   }
   CurvedStem(FVector(S*25-7,23,30),FVector(S*25,26,33),FVector(S*25+7,23,30),1.2f,1,Dark);
   CurvedStem(FVector(S*25,0,63),FVector(S*18,-4,97),FVector(0,0,91),3,2,Green);
  } Leaf(FVector(16,0,90),FRotator(15,0,0));
 } else {
  FColor Head=Kind==3?FColor(83,201,239):Light;
  CurvedStem(FVector(0,0,9),FVector(-21,0,43),FVector(-5,0,76),8,6,Green);
  Surface(Kind==3?.27f:.43f);
  int Barrels=Kind==0?Level:1;
  SculptedBody(FVector(-10,0,83),FVector(37,31+(Barrels-1)*5,36),Head,0);
  for(int I=0;I<Barrels;++I){
   float Y=(I-(Barrels-1)*.5f)*25;
   float Radius=Barrels==1?22:15;
   Trumpet(FVector(10,Y,80),40,Radius,Head);
  }
  if(Kind==0&&Level>1){
   Leaf(FVector(-26,-17,47),FRotator(28,-25,0));Leaf(FVector(-24,19,49),FRotator(30,25,0));
   FColor Badge=Level==3?FColor(255,191,40):FColor(126,215,179);
   for(int I=0;I<Level;++I)Ellipsoid(FVector(-22+I*10,0,115),FVector(5,7,9+I*2),Badge,FRotator::ZeroRotator,8,6);
  }
  Surface(.2f);
  float EyeOffset=(Barrels-1)*5;
  Ellipsoid(FVector(-10,28+EyeOffset,99),FVector(12,7,17),Cream,FRotator::ZeroRotator,24,16);
  Ellipsoid(FVector(-5,34+EyeOffset,101),FVector(6,3,10),Kind==3?FColor(37,112,157):FColor(38,98,44),FRotator::ZeroRotator,20,14);
  Ellipsoid(FVector(-4,37+EyeOffset,101),FVector(3.6,1.4,7),Dark,FRotator::ZeroRotator,16,12);
  Ellipsoid(FVector(-6,38.5+EyeOffset,105),FVector(2,1,3),FColor::White);
  Ellipsoid(FVector(-17,-25-EyeOffset,100),FVector(8,5,12),Cream);
  Surface(.48f);
  Leaf(FVector(-28,0,109),FRotator(-35,0,0));
  if(Kind==3)for(int I=0;I<3;++I)Limb(FVector(-20+I*12,0,105),FVector(-28+I*16,0,126+(I%2)*9),6,0,FColor(191,248,255),4);
 } AddSculptDetails();Bake();
}
void APlantBase::Tick(float D) {
 Super::Tick(D);auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning())return;
 PowerTime=FMath::Max(0.f,PowerTime-D);Age+=D;HitFlash=FMath::Max(0.f,HitFlash-D);
 ArrivalPose=FMath::Max(0.f,ArrivalPose-D);UpgradePose=FMath::Max(0.f,UpgradePose-D);
 AttackPose=FMath::Max(0.f,AttackPose-D);CollectPose=FMath::Max(0.f,CollectPose-D);
 const float Impact=HitFlash/.35f;
 const float Recoil=FMath::Square(AttackPose/.28f);
 const float Bloom=FMath::Sin(PI*FMath::Clamp(CollectPose/.6f,0.f,1.f));
 const float Phase=Age*(Kind==1?1.55f:2.1f)+Row*.73f+Column*.41f;
 if(Kind==2){
  const float Breath=FMath::Sin(Phase)*.008f;
  AnimationPivot->SetRelativeScale3D(FVector(1+Impact*.06f,1+Impact*.03f,1+Breath-Impact*.09f));
  AnimationPivot->SetRelativeRotation(FRotator(0,0,FMath::Sin((.35f-HitFlash)*24)*Impact*5));
 }else{
  const float Breath=FMath::Sin(Phase)*.012f;
  const float Lean=Kind==7?Recoil*7.f:-Recoil*4.f;
  AnimationPivot->SetRelativeScale3D(FVector(1-Recoil*.06f+Impact*.035f,1+Recoil*.025f,1+Breath+Bloom*.055f-Impact*.06f));
  AnimationPivot->SetRelativeRotation(FRotator(Lean+FMath::Sin(Phase)*.65f,0,FMath::Sin(Phase*.83f)*(Kind==1?1.4f:.7f)+Impact*FMath::Sin(Age*27)*3));
 }
 const float Grow=1-.3f*FMath::Square(ArrivalPose/.6f);
 const float Pulse=1+.08f*FMath::Sin(PI*UpgradePose/.8f);
 AnimationPivot->SetRelativeScale3D(AnimationPivot->GetRelativeScale3D()*Grow*Pulse);
 ActionTimer-=D*(PowerTime>0?4:1);if(ActionTimer>0)return;
 if(Kind>=5){
  if(auto* Target=G->FindTarget(Row,GetActorLocation().X-30)){
   float Range=Target->GetActorLocation().X-GetActorLocation().X;
   if(Kind==7&&Range>210){ActionTimer=.12f;return;}
   if(Kind==5){
    FVector Hit=Target->GetActorLocation();
    if(auto* Beam=GetWorld()->SpawnActor<AGardenBeam>())Beam->Init(GetActorLocation()+FVector(45,0,82),Hit+FVector(0,0,80),FColor(255,124,32),8);
    for(auto& W:G->Zombies)if(auto* Z=W.Get())if(Z->Row==Row&&FMath::Abs(Z->GetActorLocation().X-Hit.X)<100)Z->TakeDamageFromPlant(PowerTime>0?90:45);
    G->Burst(Hit+FVector(0,0,90),FColor(255,103,28),1.3f);ActionTimer=1.7f;
   }else if(Kind==6){
    if(auto* Beam=GetWorld()->SpawnActor<AGardenBeam>())Beam->Init(GetActorLocation()+FVector(25,0,105),FVector(1550,Row*160,105),FColor(80,250,232),5);
    for(auto& W:G->Zombies)if(auto* Z=W.Get())if(Z->Row==Row&&Z->GetActorLocation().X>GetActorLocation().X){Z->TakeDamageFromPlant(PowerTime>0?70:35);G->Burst(Z->GetActorLocation()+FVector(0,0,95),FColor(86,245,228),.6f);}
    ActionTimer=2.1f;
   }else{Target->TakeDamageFromPlant(PowerTime>0?100:50);G->Burst(Target->GetActorLocation()+FVector(-30,0,90),FColor(195,124,255),.7f);ActionTimer=.65f;}
   G->Sound(TEXT("Shoot"),.2f);AttackPose=.28f;
  }else ActionTimer=.15f;
 }else if(Kind==1){CollectPose=.6f;G->SpawnSun(GetActorLocation()+FVector(0,0,140));ActionTimer=10;G->Burst(GetActorLocation()+FVector(0,0,90),FColor(255,211,71),.6f);}
 else if(Kind==4){
  for(auto& W:G->Zombies)if(auto* Z=W.Get())if(FVector::Dist2D(Z->GetActorLocation(),GetActorLocation())<280)Z->TakeDamageFromPlant(1200);
  G->Burst(GetActorLocation()+FVector(0,0,65),FColor(255,129,45),5);G->Sound(TEXT("Explosion"));Destroy();
 }else if(Kind==0||Kind==3){
  if(G->FindTarget(Row,GetActorLocation().X+20)){
   int Shots=Kind==0?Level:1;
   for(int I=0;I<Shots;++I){
    float Y=(I-(Shots-1)*.5f)*25;
    auto* P=GetWorld()->SpawnActor<AProjectile>(GetActorLocation()+FVector(60,Y,80),FRotator::ZeroRotator);
    if(P){P->Row=Row;P->bFrost=Kind==3;P->Damage=Kind==3?24:GardenRules::PeaDamage(Level);P->BuildModel();}
   }
   ActionTimer=Kind==3?1.6f:GardenRules::PeaInterval(Level);G->Sound(TEXT("Shoot"),.2f);AttackPose=.28f;
  }else ActionTimer=.15f;
 }
}
void APlantBase::TakeDamageFromZombie(float D){
 if(D<=0||IsActorBeingDestroyed())return;CurrentHealth=FMath::Max(0.f,CurrentHealth-D);HitFlash=.35f;
 if(Kind==2&&CurrentHealth>0&&GetShellDamageStage()!=ShellDamageStage)BuildModel();
 if(CurrentHealth<=0){if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())G->Burst(GetActorLocation()+FVector(0,0,50),FColor(129,182,58));OnPlantDied();Destroy();}
}
void APlantBase::EndPlay(const EEndPlayReason::Type R){
 if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())if(G->Grid&&G->Grid->PlantAt(Row,Column)==this)G->Grid->RemovePlant(Row,Column);
 Super::EndPlay(R);
}
