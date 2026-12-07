#include "PlantBase.h"
#include "ZombieBase.h"
#include "GameModePVZ.h"
#include "GridManager.h"
#include "Engine/World.h"

void APlantBase::BuildSpecialModel(){
 FColor Green(52,145,69),Cream(255,250,218),Ink(28,40,36);
 Surface(.48f);
 CurvedStem(FVector(0,0,8),FVector(-12,0,38),FVector(0,0,65),10,8,Green);
 if(Kind==5){
  // Fire blossom: layered curled petals, an amber throat and a dark seed core.
  for(int I=0;I<9;++I){float A=I*40.f;
   LeafBlade(FVector(0,0,52),58,16,21,I%2?FColor(244,75,24):FColor(255,155,32),FRotator(38,A,0));
  }
  SculptedBody(FVector(0,0,83),FVector(29,27,33),FColor(236,88,28),0);
  Trumpet(FVector(10,0,81),38,20,FColor(255,170,41));
  for(int S:{-1,1})CurvedStem(FVector(-9,S*15,108),FVector(-22,S*20,132),FVector(-4,S*13,139),6,0,FColor(255,200,67));
 }else if(Kind==6){
  SculptedBody(FVector(0,0,78),FVector(27,25,58),FColor(78,177,112),4,FRotator(-12,0,0));
  for(int I=0;I<3;++I)Ellipsoid(FVector(4,19,48+I*27),FVector(14,9,12),FColor(145,216,132),FRotator::ZeroRotator,16,12);
  Surface(.22f,.35f);Ring(FVector(19,0,104),16,5,FColor(68,215,218),FRotator(90,0,0));
  Ellipsoid(FVector(22,0,104),FVector(6,12,12),FColor(148,255,238),FRotator::ZeroRotator,20,14);
  LeafBlade(FVector(-3,0,124),38,14,10,Green,FRotator(40,165,0));
  // Folded sepals frame the lens without obscuring its firing direction.
  Surface(.56f);
  for(int I=0;I<8;++I){float A=I*PI/4;
   FVector Root(9,FMath::Cos(A)*17,104+FMath::Sin(A)*17);
   LeafBlade(Root,19,5,7,I%2?FColor(66,148,108):FColor(107,196,139),FRotator(0,I*45,90));
  }
  for(int Side:{-1,1}){
   Surface(.67f);
   CurvedStem(FVector(-8,Side*18,35),FVector(-19,Side*23,68),FVector(-11,Side*14,108),1.3f,.5f,FColor(159,216,133));
   for(int I=0;I<3;++I)LeafBlade(FVector(-9,Side*12,30+I*18),24-I*3,7,8,FColor(63,140+I*9,87),FRotator(22,Side*(120+I*12),0));
  }
  Surface(.18f,.12f);
  Ring(FVector(26,0,104),10.5f,1.2f,FColor(205,255,236),FRotator(90,0,0));

 }else{
  SculptedBody(FVector(0,0,67),FVector(29,26,43),FColor(153,73,161),4);
  for(int S:{-1,1}){
   CurvedStem(FVector(0,S*20,72),FVector(5,S*43,88),FVector(31,S*33,85),7,8,Green);
   Ellipsoid(FVector(34,S*33,88),FVector(21,15,18),FColor(181,88,188),FRotator::ZeroRotator,20,14);
   for(int I=0;I<3;++I)CurvedStem(FVector(43,S*33-8+I*7,84),FVector(50,S*33-8+I*7,88),FVector(46,S*33-8+I*7,96),1.1f,1,FColor(117,45,124));
  }
  // Overlapping folded leaves give the crown a cabbage-like silhouette.
  for(int Layer=0;Layer<2;++Layer)for(int I=0;I<7;++I){
   float A=I*360.f/7+Layer*26;
   Surface(.62f);
   LeafBlade(FVector(-4,0,96+Layer*10),40-Layer*9,11-Layer*2,17,
    Layer?FColor(122,189,78):FColor(56,137,65),FRotator(30+Layer*18,A,0));
  }
  for(int Side:{-1,1}){
   Surface(.8f);
   Ring(FVector(21,Side*33,85),10,2,FColor(226,211,160),FRotator(90,0,0));
   for(int I=0;I<3;++I)Ellipsoid(FVector(47,Side*33-8+I*8,92),FVector(6,4.6,6),FColor(197,109,201),FRotator::ZeroRotator,18,12);
   Ellipsoid(FVector(32,Side*46,80),FVector(10,7,9),FColor(163,72,172),FRotator(0,0,Side*18),20,14);
   Surface(.72f);
   CurvedStem(FVector(Side*12,18,38),FVector(Side*18,23,58),FVector(Side*15,20,77),1.4f,.6f,FColor(196,131,194));
  }

 }
 Surface(.22f);
 for(int S:{-1,1}){
  Ellipsoid(FVector(S*10,24,Kind==6?116:93),FVector(7,5,10),Cream,FRotator::ZeroRotator,18,12);
  Ellipsoid(FVector(S*10+2,28,Kind==6?116:93),FVector(3,2,6),Ink);
  Ellipsoid(FVector(S*10+1,30,Kind==6?120:97),FVector(1.3,1,2),FColor::White);
 }
 CurvedStem(FVector(-8,26,Kind==6?99:75),FVector(0,30,Kind==6?94:69),FVector(8,26,Kind==6?99:75),1.4f,1.4f,Ink);
}

void AZombieBase::AddSpecialModel(){
 if(Variant==4||Variant==6){
  Surface(.86f);
  for(int I=0;I<6;++I){
   Ring(FVector(-10,0,113+I*8),29-I*.25f,3,FColor(225-I*5,209-I*5,160-I*4));
  }
  for(int I=0;I<4;++I)Ring(FVector(0,0,64+I*11),25,4,FColor(222,207,166));
  OrientedBox(FVector(-3,30,91),FVector(13,4,57),FColor(227,215,182),FRotator(0,0,17));
 }
 if(Variant==5){
  Surface(.36f,.7f);
  Ellipsoid(FVector(-10,0,156),FVector(32,29,16),FColor(88,114,131),FRotator::ZeroRotator,24,16);
  Ring(FVector(-10,0,157),30,3,FColor(192,202,194));
  if(Shield>0){
   Ellipsoid(FVector(-70,6,78),FVector(9,34,49),FColor(83,119,145),FRotator::ZeroRotator,20,16);
   Ring(FVector(-78,6,78),28,3,FColor(233,186,72),FRotator(90,0,0));
   Ellipsoid(FVector(-81,6,78),FVector(5,12,12),FColor(231,178,69));
   for(int I=0;I<8;++I){float A=I*PI/4;Ellipsoid(FVector(-78,6+FMath::Cos(A)*25,78+FMath::Sin(A)*34),FVector(3),FColor(216,221,210));}
  }
 }
 if(Variant==6){
  Surface(.3f,.65f);
  for(int S:{-1,1}){
   Ellipsoid(FVector(2,S*31,148),FVector(23,13,48),FColor(42,93,141),FRotator(0,0,S*12),20,14);
   for(int I=0;I<6;++I)Box(FVector(-15,S*34,118+I*12),FVector(9,28,5),FColor(236,181,55));
  }
  Limb(FVector(-10,0,161),FVector(-10,0,217),22,3,FColor(245,188,59),16);
  Ellipsoid(FVector(-29,15,180),FVector(6,8,11),FColor(44,230,218));
  Limb(FVector(-42,-38,24),FVector(-42,-38,196),4,4,FColor(235,184,69),12);
  Ring(FVector(-42,-38,204),15,4,FColor(244,197,85),FRotator(0,0,90));
  // Gold edging follows the curved headdress instead of floating square bands.
  for(int Side:{-1,1}){
   Surface(.38f,.65f);
   CurvedStem(FVector(-13,Side*34,111),FVector(-18,Side*43,149),FVector(-7,Side*29,189),2.3f,1.5f,FColor(235,186,72));
   Surface(.55f,.2f);
   for(int I=0;I<5;++I)Ellipsoid(FVector(-18,Side*35,121+I*12),FVector(2,4,2.5),FColor(47,173,169),FRotator::ZeroRotator,12,8);
  }
  // Layered ceremonial collar and inset scarab on the chest.
  Surface(.42f,.55f);
  for(int I=0;I<7;++I){float A=(I-3)*.22f;
   Ellipsoid(FVector(-27, FMath::Sin(A)*31,91-FMath::Cos(A)*9),FVector(4,5,7),I%2?FColor(47,138,165):FColor(228,178,61),FRotator::ZeroRotator,16,10);
  }
  Ellipsoid(FVector(-33,0,84),FVector(4,7,9),FColor(38,186,171),FRotator::ZeroRotator,20,14);
  Surface(.65f);
  for(int I=0;I<6;++I)Ring(FVector(-42,-38,100+I*7),4.3f,.9f,FColor(123,75,37));

 }
 if(Variant==7){
  Surface(.34f,.7f);
  Ellipsoid(FVector(4,0,80),FVector(42,43,49),FColor(69,90,106),FRotator::ZeroRotator,24,18);
  for(int S:{-1,1}){
   RoundedBox(FVector(0,S*43,109),FVector(56,50,38),10,FColor(181,107,53));
   RoundedBox(FVector(-4,S*24,33),FVector(39,29,48),6,FColor(98,121,131));
   Ellipsoid(FVector(-17,S*24,12),FVector(33,20,13),FColor(64,81,91));
   Limb(FVector(-28,S*43,102),FVector(-89,S*43,102),13,17,FColor(88,107,118),16);
   Ring(FVector(-88,S*43,102),16,4,FColor(229,148,66),FRotator(90,0,0));
   Ellipsoid(FVector(-90,S*43,102),FVector(2,11,11),FColor(42,229,238));
  }
  Ellipsoid(FVector(1,0,161),FVector(37,34,23),FColor(166,113,64),FRotator::ZeroRotator,24,16);
  for(int I=0;I<3;++I)Limb(FVector(24,-18+I*18,168),FVector(24,-18+I*18,195),5,5,FColor(62,76,85));
  // Fasteners, barrel cooling collars and joint pistons break up broad armour.
  for(int Side:{-1,1}){
   Surface(.45f,.65f);
   for(int I=0;I<3;++I)Ring(FVector(-43-I*15,Side*43,102),14+I,1.6f,FColor(176,185,174),FRotator(90,0,0));
   for(int X:{-17,17})for(int Z:{99,119})Ellipsoid(FVector(X,Side*66,Z),FVector(2.8,1.6,2.8),FColor(228,182,102),FRotator::ZeroRotator,12,8);
   Surface(.3f,.8f);
   Limb(FVector(10,Side*33,50),FVector(12,Side*39,83),3.8f,3.8f,FColor(177,191,187),16);
   Surface(.68f,.2f);
   Ring(FVector(11,Side*36,65),5.4f,1.6f,FColor(50,62,67));
   for(int I=0;I<4;++I)RoundedBox(FVector(6+I*7,Side*67,108),FVector(3,1.5,13),.6f,FColor(59,68,70));
  }
  Surface(.5f,.65f);
  for(int I=0;I<3;++I){
   Ring(FVector(24,-18+I*18,188),5.6f,1.4f,FColor(164,143,107));
   Ellipsoid(FVector(24,-18+I*18,195.4f),FVector(3.8,3.8,.7f),FColor(22,28,31),FRotator::ZeroRotator,16,8);
  }

  Ellipsoid(FVector(-33,13,137),FVector(5,24,8),FColor(245,99,54),FRotator::ZeroRotator,20,12);
 }
}

void AZombieBase::TickSpecial(float D){
 if(!IsBoss())return;
 auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->Grid)return;
 if(WarningTime>0){
  WarningTime-=D;if(WarningTime>0)return;
  if(Variant==6){
   for(int C=0;C<9;++C)if(auto* P=Cast<APlantBase>(G->Grid->PlantAt(WarningRow,C)))P->TakeDamageFromZombie(100);
   if(G->Zombies.Num()<24)for(int R:{FMath::Max(0,Row-1),FMath::Min(4,Row+1)}){auto* Z=G->SpawnZombieInLane(R,4);Z->SetActorLocation(FVector(1380,R*160,0));}
  }else{
   for(int R=FMath::Max(0,WarningRow-1);R<=FMath::Min(4,WarningRow+1);++R)
    if(auto* P=Cast<APlantBase>(G->Grid->PlantAt(R,WarningColumn)))P->TakeDamageFromZombie(150);
  }
  G->Burst(FVector(WarningColumn*160,WarningRow*160,60),Variant==6?FColor(255,202,64):FColor(255,95,38),4);
  G->Sound(TEXT("Explosion"),.5f);WarningRow=-1;AbilityClock=CurrentHealth<MaxHealth*.5f?9:13;
 }else{
  AbilityClock-=D;if(AbilityClock>0)return;
  WarningRow=G->Random.RandRange(0,4);WarningColumn=4;
  for(int C=8;C>=0;--C)if(G->Grid->IsTileOccupied(WarningRow,C)){WarningColumn=C;break;}
  WarningTime=2.5f;G->Notify(Variant==6?TEXT("Фараон: проклятие дорожки через 2,5 с!"):TEXT("Колосс: ракетный удар по отмеченным клеткам!"));
 }
}
