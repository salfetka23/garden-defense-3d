#include "GameModePVZ.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"

bool AGameModePVZ::BuildCottage(){
 const TCHAR* Parts[]={
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Column_Main_01.IGN_Column_Main_01"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Column_Main_02.IGN_Column_Main_02"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Column_Main_03.IGN_Column_Main_03"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Column_Main_04.IGN_Column_Main_04"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Column_Main_05.IGN_Column_Main_05"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Column_Main_06.IGN_Column_Main_06"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Floor_Base.IGN_Floor_Base"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Gable_Back.IGN_Gable_Back"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Gable_Front.IGN_Gable_Front"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Longitudinal_beam_Left.IGN_Longitudinal_beam_Left"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Longitudinal_beam_Right.IGN_Longitudinal_beam_Right"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Oven_System.IGN_Oven_System"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Porch.IGN_Porch"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Porch_Column_Left.IGN_Porch_Column_Left"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Porch_Column_Right.IGN_Porch_Column_Right"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Porch_Roof.IGN_Porch_Roof"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Beam_Back.IGN_Roof_Beam_Back"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Beam_Front.IGN_Roof_Beam_Front"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Flashing_Left.IGN_Roof_Flashing_Left"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Flashing_Right.IGN_Roof_Flashing_Right"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Rafter_01.IGN_Roof_Rafter_01"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Rafter_02.IGN_Roof_Rafter_02"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Rafter_03.IGN_Roof_Rafter_03"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Rafter_04.IGN_Roof_Rafter_04"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Ridge_Beam.IGN_Roof_Ridge_Beam"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Side_Left.IGN_Roof_Side_Left"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Roof_Side_Right.IGN_Roof_Side_Right"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Wall_Back.IGN_Wall_Back"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Wall_Front.IGN_Wall_Front"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Wall_Left.IGN_Wall_Left"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Wall_Right.IGN_Wall_Right"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Window.IGN_Window"),
 TEXT("/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes/IGN_Wooden_door_cluster.IGN_Wooden_door_cluster")
 };
 TArray<UStaticMesh*> Meshes;for(const TCHAR* P:Parts){auto* M=LoadObject<UStaticMesh>(nullptr,P);if(!M)return false;Meshes.Add(M);}
 const float Scale=0.08888240f;const FRotator Rotation(0,-90,0);const FVector Pivot(-211.29718f,259.10669f,1137.96509f);
 for(auto* Mesh:Meshes){auto* A=GetWorld()->SpawnActor<AStaticMeshActor>();auto* C=A->GetStaticMeshComponent();C->SetMobility(EComponentMobility::Movable);C->SetStaticMesh(Mesh);C->SetCollisionEnabled(ECollisionEnabled::NoCollision);A->SetActorTransform(FTransform(Rotation,FVector(-490,300,0)-Rotation.RotateVector(Pivot*Scale),FVector(Scale)));}
 UE_LOG(LogTemp,Display,TEXT("GARDEN_COTTAGE parts=%d"),Meshes.Num());return true;
}

