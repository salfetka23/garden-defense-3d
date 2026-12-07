#include "VoxelActor.h"
void AVoxelActor::OrientedBox(FVector Center,FVector Size,FColor Color,FRotator Rotation){
 int Start=Vertices.Num();Box(FVector::ZeroVector,Size,Color);
 for(int I=Start;I<Vertices.Num();++I){Vertices[I]=Center+Rotation.RotateVector(Vertices[I]);Normals[I]=Rotation.RotateVector(Normals[I]);}
}
void AVoxelActor::Ring(FVector Center,float Radius,float TubeRadius,FColor Color,FRotator Rotation){
 const int Around=DetailSteps(24),Across=DetailSteps(8);
 auto P=[&](int A,int B){float U=A*2*PI/Around,V=B*2*PI/Across;return Center+Rotation.RotateVector(FVector((Radius+TubeRadius*FMath::Cos(V))*FMath::Cos(U),(Radius+TubeRadius*FMath::Cos(V))*FMath::Sin(U),TubeRadius*FMath::Sin(V)));};
 for(int A=0;A<Around;++A)for(int B=0;B<Across;++B){
  int Start=Vertices.Num();
  Triangle(P(A,B),P(A+1,B),P(A,B+1),Color);Triangle(P(A+1,B),P(A+1,B+1),P(A,B+1),Color);
  for(int K=Start;K<Vertices.Num();++K){FVector Local=Rotation.UnrotateVector(Vertices[K]-Center);FVector Circle=FVector(Local.X,Local.Y,0).GetSafeNormal()*Radius;Normals[K]=Rotation.RotateVector((Local-Circle).GetSafeNormal());}
 }
}
void AVoxelActor::Triangle(FVector A,FVector B,FVector C,FColor Color)
{
 FVector N=FVector::CrossProduct(B-A,C-A).GetSafeNormal();
 if(N.IsNearlyZero())return;
 int Base=Vertices.Num();
 for(FVector P:{A,B,C}){Vertices.Add(P);Normals.Add(N);Colors.Add(Color);UVs.Add(SurfaceData);}
 Indices.Append({Base,Base+1,Base+2});
}
void AVoxelActor::Ellipsoid(FVector Center,FVector Radius,FColor Color,FRotator Rotation,int Segments,int Rings)
{
 if(Segments<3||Rings<2||Radius.GetMin()<=0)return;
 Segments=DetailSteps(Segments);Rings=DetailSteps(Rings);
 auto SurfaceTriangle=[&](FVector A,FVector B,FVector C){
  int Start=Vertices.Num();Triangle(A,B,C,Color);
  for(int K=Start;K<Vertices.Num();++K){
   FVector Local=Rotation.UnrotateVector(Vertices[K]-Center);
   FVector Smooth=Rotation.RotateVector(FVector(Local.X/(Radius.X*Radius.X),Local.Y/(Radius.Y*Radius.Y),Local.Z/(Radius.Z*Radius.Z))).GetSafeNormal();
   Normals[K]=Segments>=20?Smooth:(Normals[K]*.08f+Smooth*.92f).GetSafeNormal();
  }
 };
 auto Point=[&](int I,int J){
  float A=PI*I/Rings,B=2*PI*J/Segments;
  return Center+Rotation.RotateVector(FVector(FMath::Sin(A)*FMath::Cos(B)*Radius.X,FMath::Sin(A)*FMath::Sin(B)*Radius.Y,FMath::Cos(A)*Radius.Z));
 };
 for(int I=0;I<Rings;++I)for(int J=0;J<Segments;++J){
  FVector A=Point(I,J),B=Point(I+1,J),C=Point(I,J+1),D=Point(I+1,J+1);
  if(I>0)SurfaceTriangle(A,B,C);
  if(I<Rings-1)SurfaceTriangle(C,B,D);
 }
}
void AVoxelActor::Limb(FVector From,FVector To,float R1,float R2,FColor Color,int Sides)
{
 Sides=DetailSteps(Sides);
 FVector Axis=(To-From).GetSafeNormal(),U,V;Axis.FindBestAxisVectors(U,V);
 if(FVector::DotProduct(FVector::CrossProduct(U,V),Axis)<0)V=-V;
 for(int I=0;I<Sides;++I){
  float A=I*2*PI/Sides,B=(I+1)*2*PI/Sides;
  FVector D1=U*FMath::Cos(A)+V*FMath::Sin(A),D2=U*FMath::Cos(B)+V*FMath::Sin(B);
  FVector P=From+D1*R1,Q=From+D2*R1,R=To+D1*R2,S=To+D2*R2;
  int Start=Vertices.Num();Triangle(P,Q,R,Color);Triangle(Q,S,R,Color);
  if(Sides>=12)for(int K=Start;K<Vertices.Num();++K){
   FVector Delta=Vertices[K]-From;FVector Radial=Delta-Axis*FVector::DotProduct(Delta,Axis);
   if(!Radial.IsNearlyZero())Normals[K]=(Radial.GetSafeNormal()+Axis*((R1-R2)/FMath::Max(.01f,float((To-From).Size())))).GetSafeNormal();
  }
  Triangle(From,Q,P,Color);Triangle(To,R,S,Color);
 }
}
