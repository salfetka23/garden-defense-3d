#include "GameModePVZ.h"
#include "VoxelActor.h"

namespace {
float LandscapeHeight(float X,float Y){
 float T=FMath::Clamp((-Y-430.f)/2500.f,0.f,1.f);
 float Fade=FMath::SmoothStep(0.f,.18f,T);
 float Ridges=.5f+.26f*FMath::Sin(X*.0022f+T*7)+.16f*FMath::Cos(X*.0041f-T*5);
 return -10+Fade*(30+T*310*Ridges+24*FMath::Sin(X*.006f+Y*.004f));
}
}
void AVoxelActor::LandscapeTerrain(){
 const int NX=144,NY=100,Start=Vertices.Num();
 for(int J=0;J<=NY;++J)for(int I=0;I<=NX;++I){
  const float X=-1500+4400.f*I/NX,Y=-3275+3000.f*J/NY,Z=LandscapeHeight(X,Y);
  const float DX=(LandscapeHeight(X+2,Y)-LandscapeHeight(X-2,Y))/4;
  const float DY=(LandscapeHeight(X,Y+2)-LandscapeHeight(X,Y-2))/4;
  const float Distance=FMath::Clamp((-Y-430)/2700.f,0.f,1.f);
  const float Patch=1+.075f*FMath::Sin(X*.017f)*FMath::Cos(Y*.013f)+.04f*FMath::Sin(X*.043f+Y*.037f);
  FVector C=FMath::Lerp(FVector(75,112,62),FVector(110,143,132),Distance)*Patch;
  Vertices.Add(FVector(X,Y,Z));Normals.Add(FVector(-DX,-DY,1).GetSafeNormal());
  Colors.Add(FColor(uint8(C.X),uint8(C.Y),uint8(C.Z)));UVs.Add(FVector2D(.96f,0));
 }
 for(int J=0;J<NY;++J)for(int I=0;I<NX;++I){
  int A=Start+J*(NX+1)+I,B=A+NX+1;
  Indices.Append({A,A+1,B+1,A,B+1,B});
 }
}


void AGameModePVZ::BuildLandscapeBackdrop(AVoxelActor* S){
 // Depth layers continue beyond the playable diorama; nothing enters the grid.
 FRandomStream R(7319);S->Surface(.94f);
 // A broken stone boundary and wildflower meadow behind the fence.
 for(int I=0;I<28;++I){
  float X=-650+I*85;
  for(int J=0;J<3;++J)S->RoundedBox(FVector(X+(J%2)*12,-410,8+J*15),FVector(79,31,14),3,
   I%3?FColor(135,145,119):FColor(155,157,132),FRotator(0,(I%3-1)*2,0));
 }
 for(int I=0;I<85;++I){
  FVector P(R.FRandRange(-650,1650),R.FRandRange(-390,-290),-8);
  float H=R.FRandRange(18,36);
  S->CurvedStem(P,P+FVector(3,1,H*.6f),P+FVector(0,0,H),.9f,.4f,FColor(78,120,58));
  for(int J=0;J<5;++J){float A=J*2*PI/5;
   S->Ellipsoid(P+FVector(FMath::Cos(A)*3,FMath::Sin(A)*3,H),FVector(3,2,1.5),I%3?FColor(223,205,142):FColor(170,144,194),FRotator(0,J*72,0),8,6);
  }
 }
 // One continuous surface avoids intersecting spherical hills.
 S->LandscapeTerrain();
 if(!bImportedVegetation)for(int I=0;I<25;++I){
  FVector P(-900+I*135+R.FRandRange(-45,45),-510-R.FRandRange(0,340),-10);float H=R.FRandRange(150,330);P.Z=LandscapeHeight(P.X,P.Y);
  S->CurvedStem(P,P+FVector(12,-8,H*.55f),P+FVector(0,0,H),10,4,FColor(106,82,59));
  for(int J=0;J<6;++J){float A=J*PI/3;
   FVector Crown=P+FVector(FMath::Cos(A)*37,FMath::Sin(A)*32,H-15+(J%2)*34);
   S->CurvedStem(P+FVector(0,0,H*.6f),Crown-FVector(0,0,55),Crown,4,1,FColor(106,82,59));
   S->FoliageCluster(Crown,FVector(48,45,60),J%2?FColor(57,111,63):FColor(79,137,69),I*113+J*17);
   S->FoliageCluster(Crown+FVector(-10,12,32),FVector(27,25,30),FColor(91,141,72),I*91+J*23);
   // Small leaf sprays break the spherical crown outline and catch the sun.
   for(int K=0;K<22;++K){
    float Az=R.FRandRange(0,2*PI),Z=R.FRandRange(-.7f,1.f),Rad=FMath::Sqrt(1-Z*Z);
    FVector Tip=Crown+FVector(FMath::Cos(Az)*49*Rad,FMath::Sin(Az)*46*Rad,Z*60);
    S->LeafBlade(Tip,R.FRandRange(12,22),R.FRandRange(4,7),5,K%3?FColor(69,125,57):FColor(118,155,72),FRotator(R.FRandRange(-20,45),FMath::RadiansToDegrees(Az),0));
   }
  }
 }
 // Meadow outside the fence, with uneven patches of taller grass and stones.
 for(int I=0;I<4800;++I){
  FVector P(R.FRandRange(-700,1750),R.FRandRange(-550,-285),-8);
  P.Z=LandscapeHeight(P.X,P.Y);float H=R.FRandRange(12,34);FColor C(R.RandRange(60,94),R.RandRange(105,143),R.RandRange(42,66));
  S->GrassBlade(P,H,1.1f,R.FRandRange(0,2*PI),C);
 }
 for(int I=0;I<32;++I){FVector P(R.FRandRange(-650,1650),R.FRandRange(-510,-320),0);
  P.Z=LandscapeHeight(P.X,P.Y);S->Ellipsoid(P,FVector(R.FRandRange(9,25),R.FRandRange(8,18),R.FRandRange(6,13)),FColor(127,133,113),FRotator(0,R.FRandRange(0,180),0),24,16);
 }
}
