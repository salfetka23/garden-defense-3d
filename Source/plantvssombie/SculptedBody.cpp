#include "VoxelActor.h"

// Continuous silhouettes with sculpted volume, instead of stacked spheres.
void AVoxelActor::SculptedBody(FVector Center,FVector Radius,FColor Color,int Shape,FRotator Rotation){
 const int Rows=Shape==1?96:DetailSteps(32),Columns=Shape==1?144:DetailSteps(48);
 // Irregular recessed channels belong to the shell itself, not floating strips.
 auto ShellRelief=[](float A,float B){
  float S=FMath::Sin(A);
  float Face=1-.85f*FMath::Pow(FMath::Max(0.f,FMath::Sin(B)),8.f);
  float Channel=FMath::Pow(.5f+.5f*FMath::Cos(B*12+1.2f*FMath::Sin(A*5)+.4f*FMath::Sin(B*3)),10.f);
  float Pores=FMath::Sin(A*51+B*7)*FMath::Sin(B*39-A*9);
  return Face*S*S*(-.085f*Channel+.006f*Pores);
 };
 auto Local=[&](float A,float B){
  float Z=FMath::Cos(A),S=FMath::Sin(A);
  FVector P(S*FMath::Cos(B),S*FMath::Sin(B),Z);
  if(Shape==0){ // Full cheeks taper into the rear of the pea head.
   float Cheek=1+.07f*FMath::Cos(B)*S-.04f*Z;
   P.Y*=Cheek;P.Z*=1+.035f*FMath::Cos(B)*S;
  }else if(Shape==1){ // Walnut lobes and a narrow longitudinal seam.
   float Lobe=1+.055f*FMath::Cos(B*10)*S*S+.023f*FMath::Sin(A*12+B*3)*S;
   // Fine shell relief is suppressed around the face to keep the eyes readable.
   Lobe+=ShellRelief(A,B);
   float Seam=1-.035f*FMath::Pow(FMath::Abs(FMath::Cos(B)),32.f)*S;
   P.X*=Lobe*Seam;P.Y*=Lobe;P.X*=1-.16f*Z;P.Z+=.018f*FMath::Sin(B*3)*S*S;
  }else if(Shape==2){ // Broad brow, narrower jaw and slightly uneven skull.
   float Jaw=1-.24f*FMath::Max(0.f,-Z);
   P.X*=Jaw;P.Y*=Jaw*(1+.045f*FMath::Sin(B*3)*S);
   P.X-=.045f*(1-Z*Z);P.Z+=.025f*FMath::Sin(B*2)*S*S;
  }else if(Shape==4){ // Waxy ribbed plant body, with a fuller base and a tapered crown.
   float Rib=1+.055f*FMath::Cos(B*7)*S*S;
   P.X*=Rib*(1-.10f*Z);P.Y*=Rib*(1-.10f*Z);
   P.Z+=.025f*FMath::Cos(B*7)*S*S;
  }else if(Shape==5){ // Cherry's stem dimple and two soft fruit lobes.
   P.X*=1+.065f*FMath::Cos(B*2)*S;
   P.Z-=.15f*FMath::Pow(FMath::Max(0.f,Z),12.f);
  }else{ // Jacket shoulder line and soft vertical cloth folds.
   float Fold=1+.028f*FMath::Sin(B*12+A*2)*S*S;
   P.X*=Fold;P.Y*=Fold*(1+.13f*Z);P.X+=.06f*S*S;
  }
  return P*Radius;
 };
 auto Emit=[&](float A,float B){
  FVector P=Local(A,B);float E=.0004f;
  FVector N=FVector::CrossProduct(Local(A+E,B)-Local(A-E,B),Local(A,B+E)-Local(A,B-E)).GetSafeNormal();
  if(N.IsNearlyZero())N=FVector(0,0,FMath::Cos(A)>0?1:-1);
  Vertices.Add(Center+Rotation.RotateVector(P));Normals.Add(Rotation.RotateVector(N));
  float Shade=.88f+.12f*(FMath::Cos(A)*.5f+.5f)+.025f*FMath::Sin(B*7)*FMath::Sin(A*9);
  if(Shape==1)Shade=FMath::Clamp(.98f+ShellRelief(A,B)*3.2f+.035f*FMath::Sin(A*17+B*9),.68f,1.08f);
  FLinearColor Tint=FLinearColor(Color)*Shade;Tint.A=1;
  Colors.Add(Tint.ToFColor(true));UVs.Add(SurfaceData);
 };
 for(int I=0;I<Rows;++I)for(int J=0;J<Columns;++J){
  float A=PI*I/Rows,B=2*PI*J/Columns,DA=PI/Rows,DB=2*PI/Columns;
  if(I>0){int K=Vertices.Num();Emit(A,B);Emit(A+DA,B);Emit(A,B+DB);Indices.Append({K,K+1,K+2});}
  if(I<Rows-1){int K=Vertices.Num();Emit(A,B+DB);Emit(A+DA,B);Emit(A+DA,B+DB);Indices.Append({K,K+1,K+2});}
 }
}
