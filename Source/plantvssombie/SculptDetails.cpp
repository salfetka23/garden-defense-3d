#include "PlantBase.h"
#include "ZombieBase.h"

void AVoxelActor::RoundedBox(FVector Center,FVector Size,float Bevel,FColor Color,FRotator Rotation){
 FVector Half=Size*.5;Bevel=FMath::Clamp(Bevel,.1f,float(Half.GetMin())*.95f);FVector Core=Half-FVector(Bevel);
 // Each face samples the flat centre and the curved bevel separately.
 auto Coord=[&](int I,int Axis){float C=Core[Axis];const float Values[]={-C-Bevel,-C-Bevel*.7071f,-C-Bevel*.2929f,-C,0,C,C+Bevel*.2929f,C+Bevel*.7071f,C+Bevel};return Values[I];};
 for(int Axis=0;Axis<3;++Axis)for(int Side:{-1,1}){
  int U=(Axis+1)%3,V=(Axis+2)%3;
  auto P=[&](int I,int J){FVector Raw(0);Raw[Axis]=Half[Axis]*Side;Raw[U]=Coord(I,U);Raw[V]=Coord(J,V);FVector Q=Raw.BoundToBox(-Core,Core);return Center+Rotation.RotateVector(Q+(Raw-Q).GetSafeNormal()*Bevel);};
  for(int I=0;I<8;++I)for(int J=0;J<8;++J){int Start=Vertices.Num();
   if(Side>0){Triangle(P(I,J),P(I+1,J),P(I,J+1),Color);Triangle(P(I+1,J),P(I+1,J+1),P(I,J+1),Color);}
   else{Triangle(P(I,J),P(I,J+1),P(I+1,J),Color);Triangle(P(I+1,J),P(I,J+1),P(I+1,J+1),Color);}
   for(int K=Start;K<Vertices.Num();++K){FVector Local=Rotation.UnrotateVector(Vertices[K]-Center);Normals[K]=Rotation.RotateVector((Local-Local.BoundToBox(-Core,Core)).GetSafeNormal());}
  }
 }
}

void APlantBase::AddSculptDetails(){
 FColor Green(51,132,48),Dark(34,83,34),Cream(245,241,194);
 Surface(.66f);
 // Broad folded leaves join the stem to the ground instead of a stack of discs.
 for(int S:{-1,1})LeafBlade(FVector(-4,S*5,10),57,16,16,FColor(64,151,52),FRotator(7,S*112,0));
 // Raised midribs give the leaf rosette a readable surface at close range.
 for(int S:{-1,1}){
  FRotator R(7,S*112,0);FVector Root(-4,S*5,11);
  CurvedStem(Root,Root+R.RotateVector(FVector(28,0,3)),Root+R.RotateVector(FVector(54,0,15)),.9f,.15f,FColor(133,184,68));
 }
 if(Kind==0||Kind==3){
  float Y=28+(Kind==0?Level-1:0)*5;
  FColor Skin=Kind==3?FColor(102,205,230):FColor(105,185,54);
  CurvedStem(FVector(-23,Y-2,110),FVector(-10,Y+7,127),FVector(0,Y-1,111),2.6f,2,Skin);
  CurvedStem(FVector(-19,Y+1,86),FVector(-9,Y+5,83),FVector(-1,Y,88),1.2f,.9f,Dark);
  Ellipsoid(FVector(-24,Y-4,77),FVector(12,5,8),Skin,FRotator::ZeroRotator,20,14);
  for(int I=0;I<3;++I)Ellipsoid(FVector(-29+I*6,Y+1,79+(I%2)*3),FVector(1.2,1,1.4),Kind==3?FColor(55,145,179):FColor(63,134,34),FRotator::ZeroRotator,8,6);
  for(int I=0;I<3;++I)LeafBlade(FVector(-34,0,73),37,11,13,Green,FRotator(18+I*18,150+I*22,0));
  if(Kind==3){
   Surface(.24f,.15f);
   for(int I=0;I<7;++I){float A=I*2*PI/7;FVector P(-15+FMath::Cos(A)*20,FMath::Sin(A)*16,110);Limb(P,P+FVector(FMath::Cos(A)*9,FMath::Sin(A)*6,16+(I%3)*5),4,0,FColor(163,233,248),5);}
  }
 }else if(Kind==1){
  FVector Center(0,0,96);FRotator Tilt(0,0,-23);int Start=Vertices.Num();
  Surface(.76f);
  for(int I=0;I<34;++I){float A=I*2*PI/34,R=21+(I%2)*3;
   Ellipsoid(Center+FVector(FMath::Cos(A)*R,20,FMath::Sin(A)*R),FVector(1.1,1.2,2.1),I%2?FColor(126,77,31):FColor(225,170,82),FRotator(0,0,-I*10),8,6);
  }
  for(int S:{-1,1})CurvedStem(Center+FVector(S*10-4,23,16),Center+FVector(S*10,25,19),Center+FVector(S*10+4,23,16),.9f,.7f,FColor(106,67,29));
  for(int K=Start;K<Vertices.Num();++K){Vertices[K]=Center+Tilt.RotateVector(Vertices[K]-Center);Normals[K]=Tilt.RotateVector(Normals[K]);}
 }else if(Kind==2){
  Surface(.9f);
  for(int S:{-1,1}){
   CurvedStem(FVector(S*15-10,30,94),FVector(S*15,36,103),FVector(S*15+10,30,96),3,1.8f,FColor(167,104,49));
   CurvedStem(FVector(S*15-8,32,66),FVector(S*15,38,62),FVector(S*15+9,32,67),1.4f,.7f,FColor(155,95,42));
  }
 }else if(Kind==4){
  for(int S:{-1,1}){for(int I=0;I<4;++I)LeafBlade(FVector(S*25,0,62),13,4,2,Green,FRotator(0,I*90,0));
   Surface(.5f);Ellipsoid(FVector(S*25-15,22,34),FVector(3.5,1.2,2),FColor(247,110,79),FRotator::ZeroRotator,12,8);
  }
 }else if(Kind==5){
  for(int I=0;I<7;++I)LeafBlade(FVector(-8,0,62),44,9,21,FColor(255,196,54),FRotator(57,I*51,0));
 }else if(Kind==6){
  Surface(.4f,.35f);
  Ring(FVector(22,0,104),13,2,FColor(190,252,224),FRotator(90,0,0));
  for(int S:{-1,1})CurvedStem(FVector(-14,S*17,45),FVector(-24,S*23,83),FVector(-12,S*18,120),1.6f,1.1f,FColor(43,124,76));
 }else if(Kind==7){
  Surface(.8f);
  for(int S:{-1,1}){
   for(int I=0;I<3;++I)Ring(FVector(18+I*4,S*33,85),10,1.3f,Cream,FRotator(90,0,0));
   CurvedStem(FVector(S*10-6,27,102),FVector(S*10,29,106),FVector(S*10+6,27,103),2,1.3f,FColor(90,43,99));
  }
 }
}

void AZombieBase::AddSculptDetails(){
 FColor Steel(108,130,143),Gold(223,166,73),Seam(67,46,36);
 Surface(.85f);
 if(Variant<6){
  // Lower lids and cheek volumes soften the skull, while retaining the gaunt jaw.
  Surface(.72f);
  Ellipsoid(FVector(-25,22,120),FVector(10,7,8),FColor(123,153,90),FRotator(0,0,-15),24,16);
  CurvedStem(FVector(-29,23,135),FVector(-20,31,130),FVector(-11,25,133),1.8f,.8f,FColor(91,125,68));
  // A stitched breast pocket, rolled cuffs and trouser creases catch side light.
  RoundedBox(FVector(3,28,84),FVector(16,4,15),2,FColor(122,82,54),FRotator(0,0,-8));
  for(int I=0;I<5;++I){
   Limb(FVector(-3+I*3,30.5,79),FVector(-2+I*3,30.5,80),.45f,.45f,FColor(190,153,105),5);
  }
  for(int S:{-1,1}){
   Surface(.9f);
   CurvedStem(FVector(-39,S*35-6,83),FVector(-43,S*35,91),FVector(-39,S*35+6,83),2.2f,2.2f,FColor(139,102,67));
   CurvedStem(FVector(-8,S*17+7,26),FVector(-9,S*17+10,42),FVector(-7,S*17+7,53),1.3f,.7f,FColor(65,100,128));
   RoundedBox(FVector(-12,S*17,5),FVector(49,28,7),2,FColor(43,35,30));
   for(int I=0;I<3;++I)CurvedStem(FVector(-24+I*6,S*17-6,17),FVector(-23+I*6,S*17,21),FVector(-24+I*6,S*17+6,17),.85f,.7f,FColor(160,131,96));
   CurvedStem(FVector(0,S*27,57),FVector(13,S*31,78),FVector(4,S*24,105),.9f,.7f,Seam);
   for(int I=0;I<3;++I)Ellipsoid(FVector(-64,S*35+(I-1)*5,83),FVector(2,1.7,1),FColor(182,192,141),FRotator::ZeroRotator,8,6);
  }
  CurvedStem(FVector(-20,24,111),FVector(-8,31,116),FVector(0,25,119),1.1f,.7f,FColor(91,125,68));
  for(int I=0;I<3;++I)CurvedStem(FVector(-17+I*4,21,153),FVector(-10+I*4,25,155),FVector(-5+I*3,22,154),.65f,.4f,FColor(98,132,76));
 }
 if(Variant==1){
  Surface(.7f);
  for(int I=0;I<3;++I)CurvedStem(FVector(-20+I*9,17,172),FVector(-17+I*8,18,176),FVector(-15+I*7,16,179),.65f,.45f,FColor(191,70,16));
 }
 if(Variant==2){Surface(.32f,.75f);Ring(FVector(-7,0,161),30,2.3f,FColor(203,215,220));Ring(FVector(-7,0,193),25,2,FColor(221,226,222));}
 if(Variant==6){
  Surface(.28f,.65f);
  for(int S:{-1,1}){
   RoundedBox(FVector(-6,S*30,102),FVector(25,12,14),4,Gold);
   for(int I=0;I<3;++I)Ellipsoid(FVector(-17,S*31,99+I*3),FVector(2),FColor(63,216,211),FRotator::ZeroRotator,10,8);
  }
  for(int I=0;I<5;++I)CurvedStem(FVector(-28,-18+I*9,101),FVector(-35,-18+I*9,90),FVector(-26,-18+I*9,78),1.5f,1.1f,Gold);
 }else if(Variant==7){
  Surface(.38f,.7f);
  for(int S:{-1,1}){
   for(int I=0;I<3;++I)RoundedBox(FVector(-10+I*9,S*66,109),FVector(5,2,12),1,FColor(54,65,70));
   for(int I=0;I<3;++I)Ring(FVector(-39-I*17,S*43,102),14.5,2,Gold,FRotator(90,0,0));
   for(int I=0;I<5;++I){float A=I*2*PI/5;Ellipsoid(FVector(-90,S*43+FMath::Cos(A)*13,102+FMath::Sin(A)*13),FVector(2),FColor(205,211,199),FRotator::ZeroRotator,8,6);}
   CurvedStem(FVector(21,S*30,87),FVector(43,S*48,67),FVector(9,S*24,43),3,3,FColor(44,54,60));
  }
  RoundedBox(FVector(-33,0,81),FVector(11,57,32),5,FColor(51,73,85));
  for(int I=0;I<4;++I)RoundedBox(FVector(-40,-18+I*12,81),FVector(3,5,20),1,Gold);
 }
}
