#include "VoxelActor.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
AVoxelActor::AVoxelActor()
{
 RootComponent=CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
 Visual=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("VoxelVisual"));
 Visual->SetupAttachment(RootComponent);
 Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 Visual->bUseAsyncCooking=true;
 Visual->SetCastShadow(true);
 ImportedVisual=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ImportedVisual"));
 ImportedVisual->SetupAttachment(Visual);ImportedVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 ImportedVisual->SetVisibility(false);
}
bool AVoxelActor::UseImportedModel(const TCHAR* Name,float Yaw,float Height){
 ImportedVisual->SetVisibility(false);
 FString Path=FString::Printf(TEXT("/Game/Garden/Imported/%s/SM_%s.SM_%s"),Name,Name,Name);
 auto* Mesh=LoadObject<UStaticMesh>(nullptr,*Path);if(!Mesh)return false;
 Visual->ClearAllMeshSections();ImportedVisual->SetStaticMesh(Mesh);
 const auto Bounds=Mesh->GetBounds();float Scale=Height>0?Height/FMath::Max(1.e-4f,float(Bounds.BoxExtent.Z*2)):1.f;
 ImportedVisual->SetRelativeScale3D(FVector(Scale));
 ImportedVisual->SetRelativeLocation(FRotator(0,Yaw,0).RotateVector(FVector(-Bounds.Origin.X,-Bounds.Origin.Y,-Bounds.Origin.Z+Bounds.BoxExtent.Z)*Scale));
 ImportedVisual->SetRelativeRotation(FRotator(0,Yaw,0));ImportedVisual->SetVisibility(true);
 return true;
}
void AVoxelActor::ClearVoxels() { Vertices.Reset(); Normals.Reset(); Indices.Reset(); UVs.Reset(); Colors.Reset(); }
void AVoxelActor::Box(FVector C,FVector S,FColor Color)
{
 S*=.5;
 const FVector P[]={C+FVector(-S.X,-S.Y,-S.Z),C+FVector(S.X,-S.Y,-S.Z),C+FVector(S.X,S.Y,-S.Z),C+FVector(-S.X,S.Y,-S.Z),
 C+FVector(-S.X,-S.Y,S.Z),C+FVector(S.X,-S.Y,S.Z),C+FVector(S.X,S.Y,S.Z),C+FVector(-S.X,S.Y,S.Z)};
 const int Faces[6][4]={{0,3,2,1},{4,5,6,7},{0,1,5,4},{1,2,6,5},{2,3,7,6},{3,0,4,7}};
 const FVector Ns[]={FVector(0,0,-1),FVector(0,0,1),FVector(0,-1,0),FVector(1,0,0),FVector(0,1,0),FVector(-1,0,0)};
 const FVector2D UV[]={FVector2D(0,0),FVector2D(1,0),FVector2D(1,1),FVector2D(0,1)};
 for(int F=0;F<6;++F) {
  int B=Vertices.Num();
  for(int I=0;I<4;++I) { Vertices.Add(P[Faces[F][I]]); Normals.Add(Ns[F]); Colors.Add(Color); UVs.Add(SurfaceData); }
  Indices.Append({B,B+1,B+2,B,B+2,B+3});
 }
}
void AVoxelActor::Bake()
{
 if(bDenseGeometry && FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview")))
  UE_LOG(LogTemp,Display,TEXT("GARDEN_MESH %s triangles=%d vertices=%d"),*GetName(),Indices.Num()/3,Vertices.Num());
 // Unreal's front-face winding is clockwise. The geometry helpers compute
 // outward normals with a right-handed cross product, so reverse the indices.
 for(int I=0;I+2<Indices.Num();I+=3)Swap(Indices[I+1],Indices[I+2]);
 // Palette values are authored in sRGB; vertex colours are consumed as linear.
 for(FColor& Color:Colors)Color=FLinearColor(Color).ToFColor(false);
 Visual->CreateMeshSection(0,Vertices,Indices,Normals,UVs,Colors,TArray<FProcMeshTangent>(),false);
 if(auto* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Garden/Art/M_Voxel.M_Voxel"))) Visual->SetMaterial(0,Mat);
 ClearVoxels();
}
AGardenBurst::AGardenBurst() { PrimaryActorTick.bCanEverTick=true; }
void AGardenBurst::Init(FColor Color,float Size) {
 Scale=Size;
 Surface(.3f);Ring(FVector(0,0,5),22,1.8f,Color);
 for(int I=0;I<12;++I) {
 float A=I*PI/6.f;
 Ellipsoid(FVector(FMath::Cos(A)*25,FMath::Sin(A)*25,(I%3)*12),FVector(4+(I%3)*2),Color,FRotator::ZeroRotator,6,4);
 }
 Bake(); Visual->SetCastShadow(false); SetLifeSpan(.65f);
}
void AGardenBurst::Tick(float Delta) {
 Super::Tick(Delta); Age+=Delta; SetActorScale3D(FVector(Scale*(.5f+Age*2.5f)));
 AddActorWorldOffset(FVector(0,0,Delta*65)); Visual->SetRelativeRotation(FRotator(0,Age*90,0));
}

