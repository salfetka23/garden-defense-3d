#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoxelActor.generated.h"
class UProceduralMeshComponent;
class UStaticMeshComponent;
UCLASS()
class PLANTVSSOMBIE_API AVoxelActor : public AActor
{
 GENERATED_BODY()
public:
 AVoxelActor();
 UPROPERTY(VisibleAnywhere) UProceduralMeshComponent* Visual;
 UPROPERTY(VisibleAnywhere) UStaticMeshComponent* ImportedVisual;
 bool UseImportedModel(const TCHAR* Name,float Yaw=0,float Height=0);
 void Box(FVector Center,FVector Size,FColor Color);
 void RoundedBox(FVector Center,FVector Size,float Bevel,FColor Color,FRotator Rotation=FRotator::ZeroRotator);
 void OrientedBox(FVector Center,FVector Size,FColor Color,FRotator Rotation);
 void Ring(FVector Center,float Radius,float TubeRadius,FColor Color,FRotator Rotation=FRotator::ZeroRotator);
 void LeafBlade(FVector Center,float Length,float Width,float Curl,FColor Color,FRotator Rotation=FRotator::ZeroRotator);
 void CurvedStem(FVector Start,FVector Bend,FVector End,float BaseRadius,float TipRadius,FColor Color);
 void Trumpet(FVector Center,float Length,float Radius,FColor Color);
 void SculptedBody(FVector Center,FVector Radius,FColor Color,int Shape,FRotator Rotation=FRotator::ZeroRotator);
 void Ellipsoid(FVector Center,FVector Radius,FColor Color,FRotator Rotation=FRotator::ZeroRotator,int Segments=12,int Rings=8);
 void Limb(FVector From,FVector To,float RadiusFrom,float RadiusTo,FColor Color,int Sides=10);
 void Triangle(FVector A,FVector B,FVector C,FColor Color);
 void GrassBlade(FVector Base,float Height,float Width,float Angle,FColor Color);
 void LandscapeTerrain();
 void FoliageCluster(FVector Center,FVector Radius,FColor Color,int Seed);
 void Bake();
 void Surface(float Roughness,float Metallic=0) { SurfaceData=FVector2D(Roughness,Metallic); }
 void ClearVoxels();
protected:
 bool bDenseGeometry=false;
 int DetailSteps(int Base) const { return bDenseGeometry ? (Base*3+1)/2 : Base; }
 // UV0 carries surface response; the art uses vertex colours rather than textures.
 FVector2D SurfaceData=FVector2D(.82f,0);
 TArray<FVector> Vertices,Normals;
 TArray<int32> Indices;
 TArray<FVector2D> UVs;
 TArray<FColor> Colors;
};
UCLASS()
class PLANTVSSOMBIE_API AGardenBurst : public AVoxelActor
{
 GENERATED_BODY()
public:
 AGardenBurst();
 void Init(FColor Color,float Size=1.f);
 virtual void Tick(float Delta) override;
 float Age=0,Scale=1;
};

UCLASS()
class PLANTVSSOMBIE_API AGardenBeam : public AVoxelActor
{
 GENERATED_BODY()
public:
 AGardenBeam();
 void Init(FVector Start,FVector End,FColor Color,float Radius);
 virtual void Tick(float Delta) override;
 float Remaining=.22f;
};

