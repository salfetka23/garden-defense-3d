#include "VoxelActor.h"

void AVoxelActor::LeafBlade(FVector Center,float Length,float Width,float Curl,FColor Color,FRotator Rotation)
{
 const int Along=DetailSteps(12),Across=DetailSteps(6);
 FVector2D PreviousSurface=SurfaceData;SurfaceData.X=FMath::Max(SurfaceData.X,.68);
 auto P=[&](float T,float U,float Side){
  float W=FMath::Pow(FMath::Max(0.f,FMath::Sin(PI*T)),.72f);
  return Center+Rotation.RotateVector(FVector(Length*T,Width*W*U,Curl*T*T+W*(1-U*U)*(4+Side*2)));
 };
 for(int Side:{-1,1})for(int I=0;I<Along;++I)for(int J=0;J<Across;++J){
  float T=float(I)/Along,U=-1+2.f*J/Across;
  FVector A=P(T,U,Side),B=P(T+1.f/Along,U,Side),C=P(T,U+2.f/Across,Side),D=P(T+1.f/Along,U+2.f/Across,Side);
  FColor Shade=FMath::Lerp(FLinearColor(Color),FLinearColor(FColor(164,213,72)),T*.18f+(1-FMath::Abs(U))*.12f).ToFColor(true);
  int Start=Vertices.Num();
  if(Side>0){Triangle(A,B,C,Shade);Triangle(C,B,D,Shade);}
  else{Triangle(A,C,B,Color);Triangle(C,D,B,Color);}
  for(int K=Start;K<Vertices.Num();++K){
   FVector Local=Rotation.UnrotateVector(Vertices[K]-Center);
   float T0=FMath::Clamp(float(Local.X/Length),.001f,.999f);
   float U0=FMath::Clamp(float(Local.Y/(Width*FMath::Pow(FMath::Sin(PI*T0),.72f))),-1.f,1.f);
   Normals[K]=FVector::CrossProduct(P(T0+.0005f,U0,Side)-P(T0-.0005f,U0,Side),P(T0,U0+.0005f,Side)-P(T0,U0-.0005f,Side)).GetSafeNormal()*Side;
  }
 }
 FColor Vein=FMath::Lerp(FLinearColor(Color),FLinearColor(FColor(243,238,153)),.28f).ToFColor(true);
 CurvedStem(Center+Rotation.RotateVector(FVector(0,0,2)),Center+Rotation.RotateVector(FVector(Length*.5f,0,7)),Center+Rotation.RotateVector(FVector(Length*.93f,0,Curl+1)),1.2f,.35f,Vein);
 for(int I=1;I<=3;++I)for(int Sign:{-1,1}){
  float T=I*.2f;
  Limb(P(T,0,1)+Rotation.RotateVector(FVector(0,0,1)),P(T+.13f,Sign*.72f,1),.65f,.25f,Vein,5);
 }
 SurfaceData=PreviousSurface;
}

void AVoxelActor::CurvedStem(FVector Start,FVector Bend,FVector End,float BaseRadius,float TipRadius,FColor Color)
{
 const int Steps=DetailSteps(10),Sides=DetailSteps(12);
 auto Center=[&](float T){return Start*FMath::Square(1-T)+Bend*(2*T*(1-T))+End*T*T;};
 FVector U,V; (End-Start).GetSafeNormal().FindBestAxisVectors(U,V);
 if(FVector::DotProduct(FVector::CrossProduct(U,V),End-Start)<0)V=-V;
 auto P=[&](int I,int J){float T=float(I)/Steps,A=J*2*PI/Sides;return Center(T)+(U*FMath::Cos(A)+V*FMath::Sin(A))*FMath::Lerp(BaseRadius,TipRadius,T);};
 for(int I=0;I<Steps;++I)for(int J=0;J<Sides;++J){
  int N=Vertices.Num();
  Triangle(P(I,J),P(I,J+1),P(I+1,J),Color);Triangle(P(I,J+1),P(I+1,J+1),P(I+1,J),Color);
  const int RingIndex[]={I,I,I+1,I,I+1,I+1};
  const int AngleIndex[]={J,J+1,J,J+1,J+1,J};
  for(int K=N;K<Vertices.Num();++K){
   float T=float(RingIndex[K-N])/Steps,A=AngleIndex[K-N]*2*PI/Sides;
   FVector Radial=U*FMath::Cos(A)+V*FMath::Sin(A);
   FVector Along=(Bend-Start)*(2*(1-T))+(End-Bend)*(2*T)+Radial*(TipRadius-BaseRadius);
   FVector Around=-U*FMath::Sin(A)+V*FMath::Cos(A);
   Normals[K]=FVector::CrossProduct(Around,Along).GetSafeNormal();
  }
  if(I==0)Triangle(Start,P(0,J+1),P(0,J),Color);
  if(I==Steps-1)Triangle(End,P(Steps,J),P(Steps,J+1),Color);
 }
}

void AVoxelActor::Trumpet(FVector Center,float Length,float Radius,FColor Color)
{
 const int Steps=DetailSteps(10),Sides=DetailSteps(24);
 auto P=[&](int I,int J){float T=float(I)/Steps,A=J*2*PI/Sides,R=Radius*(.62f+.38f*T*T*T);return Center+FVector(Length*T,R*FMath::Cos(A),R*FMath::Sin(A));};
 for(int I=0;I<Steps;++I)for(int J=0;J<Sides;++J){
  int N=Vertices.Num();Triangle(P(I,J),P(I,J+1),P(I+1,J),Color);Triangle(P(I,J+1),P(I+1,J+1),P(I+1,J),Color);
  for(int K=N;K<Vertices.Num();++K){
   FVector D=Vertices[K]-Center;float T=D.X/Length;
   Normals[K]=FVector(-Radius*1.14f*T*T/Length,D.Y/FMath::Max(.01f,FVector2D(D.Y,D.Z).Size()),D.Z/FMath::Max(.01f,FVector2D(D.Y,D.Z).Size())).GetSafeNormal();
  }
 }
 Ring(Center+FVector(Length,0,0),Radius-1,3,Color,FRotator(90,0,0));
 FColor Inner=Color;
 Inner.R/=3;Inner.G/=3;Inner.B/=3;
 for(int J=0;J<Sides;++J){
  float A=J*2*PI/Sides,B=(J+1)*2*PI/Sides;
  FVector P0=Center+FVector(Length, (Radius-3)*FMath::Cos(A),(Radius-3)*FMath::Sin(A));
  FVector P1=Center+FVector(Length, (Radius-3)*FMath::Cos(B),(Radius-3)*FMath::Sin(B));
  FVector Q0=Center+FVector(Length-18,(Radius-6)*.66f*FMath::Cos(A),(Radius-6)*.66f*FMath::Sin(A));
  FVector Q1=Center+FVector(Length-18,(Radius-6)*.66f*FMath::Cos(B),(Radius-6)*.66f*FMath::Sin(B));
  int Start=Vertices.Num();
  Triangle(P0,Q0,P1,Inner);Triangle(P1,Q0,Q1,Inner);
  for(int K=Start;K<Vertices.Num();++K){FVector D=Vertices[K]-Center;Normals[K]=FVector(.3f,-D.Y,-D.Z).GetSafeNormal();}
  Triangle(Q0,Center+FVector(Length-21,0,0),Q1,FColor(13,28,18));
 }
}
