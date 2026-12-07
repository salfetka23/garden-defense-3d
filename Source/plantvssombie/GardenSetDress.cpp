#include "GameModePVZ.h"
#include "VoxelActor.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"

void AGameModePVZ::DecorateGarden(AVoxelActor* S)
{
 // Architectural detail remains outside the lawn and mower corridor.
 S->Surface(.88f);
 // Layered perennial beds: irregular flower heights, folded petals and leaf pairs.
 FRandomStream Flowers(231026);
 for(int I=0;I<110;++I){
  float X=Flowers.FRandRange(-70,1350),Y=I%2?Flowers.FRandRange(810,851):Flowers.FRandRange(-217,-190);
  FVector Root(X,Y,0);float H=Flowers.FRandRange(14,34);
  FColor Petal=I%4==0?FColor(174,137,213):I%4==1?FColor(245,215,160):I%4==2?FColor(231,126,153):FColor(239,176,63);
  S->Surface(.82f);
  S->CurvedStem(Root,Root+FVector(3,0,H*.5f),Root+FVector(0,0,H),.8f,.35f,FColor(55,105,43));
  for(int Side:{-1,1})S->LeafBlade(Root+FVector(0,0,H*.3f),11,3,4,FColor(69,126,48),FRotator(24,Side*87+I*19,0));
  for(int K=0;K<7;++K){float A=K*360.f/7;
   float Angle=FMath::DegreesToRadians(A+I*13);
   // Closed petals have continuous outward normals and no dark leaf underside.
   S->Ellipsoid(Root+FVector(FMath::Cos(Angle)*5,FMath::Sin(Angle)*5,H),FVector(5.5f,2.8f,1.6f),Petal,FRotator(8,A+I*13,0),16,10);
  }
  S->Ellipsoid(Root+FVector(0,0,H+1.5f),FVector(2.5,2.5,2),FColor(173,106,32),FRotator::ZeroRotator,10,6);
 }
 // Low stone edging and inset soil make the foreground planting bed feel grounded.
 for(int I=0;I<48;++I){
  S->RoundedBox(FVector(-84+I*31,936,-1),FVector(29,21,17),3,I%3?FColor(139,130,108):FColor(166,153,125),FRotator(0,(I%5-2)*2,0));
 }
 S->Box(FVector(640,880,-10),FVector(1490,93,8),FColor(82,73,57));
 // Roadside cobbles and small weathered seams add detail without entering cells.
 FRandomStream Stone(241026);
 S->Surface(.92f);
 for(int I=0;I<42;++I){
  float Y=-345+I*32;
  S->RoundedBox(FVector(1432,Y,8),FVector(24,29,9),2.5f,
   I%3?FColor(145,149,134):FColor(173,170,146),FRotator(0,Stone.FRandRange(-2,2),0));
  if(I%3==0){
   for(int J=0;J<5;++J)S->Ellipsoid(FVector(1418+Stone.FRandRange(-3,3),Y+Stone.FRandRange(-10,10),5),FVector(2.5f,3.5f,1.5f),FColor(72,106,51),FRotator::ZeroRotator,8,6);
  }
 }
 // Irregular fine cracks and sand inclusions on the sandstone borders.
 for(int I=0;I<32;++I){
  FVector P(-70+I*45,I%2?-105:745,16.6f);
  S->CurvedStem(P+FVector(-5,-10,0),P+FVector(2,-2,.1f),P+FVector(-1,7,0),.38f,.18f,FColor(121,115,91));
  for(int J=0;J<4;++J)S->Ellipsoid(P+FVector(Stone.FRandRange(-12,12),Stone.FRandRange(-12,12),0),FVector(.8f,1.3f,.22f),FColor(153,143,115),FRotator::ZeroRotator,6,4);
 }
 if(!bImportedCottage){ for(int Row=0;Row<3;++Row)for(int J=0;J<7;++J){
  S->RoundedBox(FVector(-579+J*46+(Row%2)*6,613,12+Row*12),FVector(43,9,11),1.5f,
   (J+Row)%3?FColor(144,128,104):FColor(168,148,118));
 }
 for(int X:{-579,-301})S->RoundedBox(FVector(X,602,171),FVector(15,12,263),2,FColor(113,79,48));
 S->RoundedBox(FVector(-440,603,301),FVector(294,14,17),2,FColor(125,89,52));
 for(int Side:{-1,1}){
  S->CurvedStem(FVector(-440,605,425),FVector(-440+Side*72,605,370),FVector(-440+Side*146,605,310),5,5,FColor(123,85,49));
  for(int J=0;J<3;++J)S->RoundedBox(FVector(-440+Side*(40+J*30),604,315+J*4),FVector(7,10,33+J*15),1,FColor(143,101,58));
 }
 // Gutters, downpipe and a rain barrel add a recognisable house silhouette.
 S->Surface(.4f,.45f);
 S->Limb(FVector(-256,-37,318),FVector(-256,642,318),5,5,FColor(87,105,104),16);
 S->CurvedStem(FVector(-256,620,318),FVector(-253,637,302),FVector(-253,637,278),5,5,FColor(87,105,104));
 S->Limb(FVector(-253,637,278),FVector(-253,637,83),5,5,FColor(87,105,104),16);
 S->Surface(.84f);
 S->Ellipsoid(FVector(-255,662,35),FVector(23,23,33),FColor(123,82,47),FRotator::ZeroRotator,24,18);
 for(int Z:{15,49}){S->Surface(.42f,.5f);S->Ring(FVector(-255,662,Z),21,2,FColor(75,84,79));}
 } S->Surface(.94f);
 FRandomStream Border(16017);
 for(int I=0;I<36;++I){
  float X=-65+I*39;
  S->Ellipsoid(FVector(X,877+Border.FRandRange(-5,5),-13),FVector(29,Border.FRandRange(23,31),4),FColor(97,96,74),FRotator(0,I*23,0),16,10);
  for(int J=0;J<14;++J){
   FVector P(X+Border.FRandRange(-18,18),Border.FRandRange(787,807),-10);
   S->GrassBlade(P,Border.FRandRange(12,23),1.1f,Border.FRandRange(0,2*PI),FColor(93,142,57));
  }
  if(I%3==0)S->Ellipsoid(FVector(X,798,-7),FVector(8,5,4),FColor(153,148,123),FRotator(0,I*31,0),16,10);
 }
 // Ferns and mushroom clusters reuse the game's leaf and curved stem vocabulary.
 for(int I=0;I<12;++I){
  FVector P(-40+I*105,865,0);
  S->Surface(.78f);
  for(int J=0;J<7;++J){
   float A=J*360.f/7;
   S->LeafBlade(P,29+(I%3)*6,6,16,FColor(55,126+I%3*12,51),FRotator(14,A,0));
  }
  if(I%3==0)for(int J=0;J<3;++J){
   FVector M=P+FVector(35+J*12,8-J*9,0);float H=12+J*5;
   S->CurvedStem(M,M+FVector(-3,0,H*.6f),M+FVector(0,0,H),3,2,FColor(230,214,172));
   S->Ellipsoid(M+FVector(0,0,H),FVector(9+J*2,9+J*2,5+J),FColor(189,68+I*5,43),FRotator::ZeroRotator,24,16);
   for(int K=0;K<4;++K){float A=K*PI/2;S->Ellipsoid(M+FVector(FMath::Cos(A)*5,FMath::Sin(A)*5,H+4+J),FVector(1.7,1.7,.6),FColor(248,225,173));}
  }
 }
 // Separate sandstone overlays so the visible paving uses the stone material.
 auto* Paving=GetWorld()->SpawnActor<AVoxelActor>();
 Paving->Surface(.9f);
 for(int I=0;I<24;++I)for(int Side:{-1,1}){
  float Y=Side<0?-105:745;
  Paving->RoundedBox(FVector(-89+I*63,Y,12+(I%3)*.35f),FVector(60,39,8),2,I%3?FColor(204,188,142):FColor(226,208,163),FRotator(0,(I%3-1)*.7f,0));
 }
 for(int I=0;I<14;++I)for(int J=0;J<2;++J)
  Paving->RoundedBox(FVector(-205+J*51,-211+I*78,11),FVector(48,74,6),2,(I+J)%3?FColor(175,177,160):FColor(194,193,172));
 Paving->Bake();
 if(auto* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Garden/Art/M_GardenStone.M_GardenStone")))Paving->Visual->SetMaterial(0,Mat);
 // Keep the procedural house detail only with the procedural house.
 if(!bImportedCottage){
 S->Triangle(FVector(-590,596,306),FVector(-440,596,432),FVector(-290,596,306),FColor(229,194,131));
 S->Triangle(FVector(-590,4,306),FVector(-290,4,306),FVector(-440,4,432),FColor(229,194,131));
 S->Box(FVector(-440,599,202),FVector(101,10,112),FColor(247,225,168));
 S->Surface(.2f);
 S->Box(FVector(-440,606,202),FVector(80,5,91),FColor(82,152,169));
 S->OrientedBox(FVector(-454,610,211),FVector(43,2,5),FColor(162,213,211),FRotator(48,0,0));
 S->Surface(.8f);
 S->Box(FVector(-440,610,202),FVector(5,5,94),FColor(245,223,165));
 S->Box(FVector(-440,610,202),FVector(82,5,5),FColor(245,223,165));
 S->Box(FVector(-440,612,144),FVector(118,23,12),FColor(179,118,72));
 S->Ellipsoid(FVector(-440,600,361),FVector(23,4,23),FColor(243,222,168));
 S->Ellipsoid(FVector(-440,605,361),FVector(17,2,17),FColor(67,123,141));
 S->Box(FVector(-440,608,361),FVector(4,3,34),FColor(235,211,152));
 S->Box(FVector(-440,608,361),FVector(34,3,4),FColor(235,211,152));
 for(int I=0;I<9;++I)S->Box(FVector(-287,300,45+I*29),FVector(3,580,3),FColor(195,168,119));
 for(int Y:{110,490})for(int Side:{-1,1}){
  S->Box(FVector(-270,Y+Side*70,188),FVector(12,27,117),FColor(60,107,92));
  for(int I=0;I<6;++I)S->Box(FVector(-262,Y+Side*70,142+I*18),FVector(7,25,4),FColor(91,143,116));
 }
 for(int I=0;I<6;++I){
  S->Box(FVector(-505,150,445+I*13),FVector(64,67,12),I%2?FColor(139,64,44):FColor(160,82,53));
  S->Box(FVector(-471,150+(I%2?15:-15),445+I*13),FVector(2,2,12),FColor(222,187,144));
 }
 S->Box(FVector(-505,150,523),FVector(79,81,10),FColor(93,67,51));
 S->Box(FVector(-505,150,529),FVector(48,50,3),FColor(35,34,30));
 } // A garden hose with a brass fitting next to the house.
 S->Surface(.48f);
 for(int I=0;I<3;++I)S->Ring(FVector(-236,664,7+I*5),23-I*4,3,FColor(39,93,65));
 S->Limb(FVector(-211,664,8),FVector(-185,675,8),3,3,FColor(57,112,69),8);
 S->Surface(.35f,.65f);S->Limb(FVector(-185,675,8),FVector(-174,678,8),4,3,FColor(198,147,53),8);
 // Mailbox and a small path lamp stay outside the playable grid.
 S->Surface(.7f);S->Limb(FVector(1430,-185,0),FVector(1430,-185,110),7,7,FColor(97,70,43),8);
 S->Surface(.4f,.25f);
 S->Ellipsoid(FVector(1430,-185,122),FVector(31,22,24),FColor(54,102,120));
 S->Box(FVector(1430,-185,110),FVector(60,44,16),FColor(54,102,120));
 S->Box(FVector(1430,-162,117),FVector(39,3,20),FColor(35,68,77));
 S->Limb(FVector(1448,-160,121),FVector(1448,-160,155),2,2,FColor(212,78,42),6);
 S->Box(FVector(1456,-160,154),FVector(17,4,11),FColor(223,70,40));
 // Irregular shrubs, stones and grass around the lawn instead of empty borders.
 S->Surface(.82f);
 for(int I=0;I<18;++I){
  float X=-60+I*77,Y=(I%2)?897:-335;
  for(int K=0;K<7;++K){float A=K*2.39996f;
   FVector C(X+FMath::Cos(A)*19,Y+FMath::Sin(A)*15,10+(K%3)*9);
   S->FoliageCluster(C,FVector(18,15,17),K%2?FColor(58,115,48):FColor(83,137,55),I*71+K);
   S->LeafBlade(C+FVector(0,0,12),17,5,4,FColor(113,162,65),FRotator(10,K*51,0));
  }
  for(int J=0;J<3;++J){
   FVector P(X+J*14-18,Y+30,0);
   S->Limb(P,P+FVector(-5+J*4,4,17+J*3),2,0,FColor(101,159,58),4);
  }
  S->Ellipsoid(FVector(X+34,Y-3,0),FVector(12,9,6),FColor(154,154,126),FRotator(0,I*19,0),8,5);
 }
 if(!bImportedVegetation)for(FVector P:{FVector(-380,900,0),FVector(1310,900,0),FVector(80,-410,0)}){
  S->Surface(.9f);
  for(int I=0;I<4;++I){float A=I*PI/2;S->Limb(P+FVector(FMath::Cos(A)*40,FMath::Sin(A)*35,-4),P+FVector(0,0,50),8,12,FColor(117,76,39),7);}
  S->Surface(.75f);
  S->FoliageCluster(P+FVector(-42,55,216),FVector(40,33,34),FColor(66,128,43),int(P.X));
  S->FoliageCluster(P+FVector(47,51,207),FVector(37,31,30),FColor(89,143,47),int(P.X)+9);
  S->Surface(.4f);
  for(int I=0;I<5;++I){
   float A=I*2*PI/5;
   FVector Fruit=P+FVector(FMath::Cos(A)*91,FMath::Sin(A)*83,204+(I%2)*23);
   S->Ellipsoid(Fruit,FVector(10,10,12),FColor(210,50+I*7,30),FRotator::ZeroRotator,10,6);
   S->Limb(Fruit+FVector(0,0,10),Fruit+FVector(2,0,18),1.5f,1,FColor(91,60,30),5);
  }
 }
}


