#include "VoxelActor.h"

void AVoxelActor::FoliageCluster(FVector Center,FVector Radius,FColor Color,int Seed){
 FRandomStream R(Seed);
 // Short forked twigs provide an internal structure visible through canopy gaps.
 Surface(.94f);
 for(int J=0;J<5;++J){
  float A=J*2.39996f+Seed*.01f;
  FVector Tip=Center+FVector(FMath::Cos(A)*Radius.X*.7f,FMath::Sin(A)*Radius.Y*.7f,Radius.Z*.25f);
  CurvedStem(Center-FVector(0,0,Radius.Z*.5f),Center+FVector(0,0,Radius.Z*.1f),Tip,Radius.X*.023f,.25f,FColor(107,83,48));
 }
 Surface(.88f);
 const float LeafScale=FMath::Clamp(Radius.GetMin()/38.f,.48f,1.15f);
 // Overlapping folded leaves form a porous canopy rather than a smooth ball.
 for(int I=0;I<170;++I){
  float Z=R.FRandRange(-1,1),A=R.FRandRange(0,2*PI),S=FMath::Sqrt(1-Z*Z);
  FVector N(S*FMath::Cos(A),S*FMath::Sin(A),Z);
  float Lobe=1+.12f*FMath::Sin(A*3+Seed)+.06f*FMath::Cos(A*7);
  FVector P=Center+N*Radius*R.FRandRange(.45f,1.f)*Lobe;
  float Yaw=R.FRandRange(0,2*PI),L=R.FRandRange(9,17)*LeafScale,W=L*.39f;
  FVector U(FMath::Cos(Yaw)*L,FMath::Sin(Yaw)*L,R.FRandRange(-4,7));
  FVector V(-FMath::Sin(Yaw)*W,FMath::Cos(Yaw)*W,0);
  FVector Ridge=P+FVector(0,0,2.1f*LeafScale);
  FLinearColor Tint=FLinearColor(Color)*R.FRandRange(.78f,1.12f)*(1+.10f*Z);Tint.B*=1.08f;Tint.A=1;
  FColor C=Tint.ToFColor(true);int Start=Normals.Num();
  // Six-point tapered outline with a raised central fold, visible from both sides.
  FVector Edge[]={P-U,P-U*.35f+V*.9f,P+U*.35f+V,P+U+FVector(0,0,LeafScale),P+U*.35f-V,P-U*.35f-V*.9f};
  for(int J=0;J<6;++J){Triangle(Edge[J],Edge[(J+1)%6],Ridge,C);Triangle(Ridge,Edge[(J+1)%6],Edge[J],C);}
  for(int K=Start;K<Normals.Num();++K)Normals[K]=(N*.35f+FVector(0,0,1)).GetSafeNormal();
 }
}

void AVoxelActor::GrassBlade(FVector Base,float Height,float Width,float Angle,FColor Color){
 const FVector Side(FMath::Cos(Angle),FMath::Sin(Angle),0);
 const FVector Bend(-FMath::Sin(Angle),FMath::Cos(Angle),0);
 auto Point=[&](int Row,float Edge){
  float T=Row/4.f;
  return Base+Bend*(Height*.38f*T*T)+FVector(0,0,Height*T)+Side*(Width*(1-T)*Edge);
 };
 // Four tapered sections, with two faces so blades remain visible from either side.
 for(int I=0;I<4;++I){
  FLinearColor Tint=FLinearColor(Color)*(.77f+.23f*(I+1)/4.f);Tint.A=1;
  FColor C=Tint.ToFColor(true);
  FVector A=Point(I,-1),B=Point(I,1),D=Point(I+1,-1),E=Point(I+1,1);
  int Start=Normals.Num();
  Triangle(A,B,D,C);Triangle(D,B,A,C);
  if(I<3){Triangle(B,E,D,C);Triangle(D,E,B,C);}
  // Up-biased foliage normals avoid black pin-like silhouettes under overhead light.
  for(int K=Start;K<Normals.Num();++K)Normals[K]=(Normals[K]*.25f+FVector(0,0,1)).GetSafeNormal();
 }
}
