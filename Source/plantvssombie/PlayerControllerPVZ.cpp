#include "PlayerControllerPVZ.h"
#include "GameModePVZ.h"
#include "GardenHUD.h"
#include "GridManager.h"
#include "PlantBase.h"
#include "SunPickup.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "InputCoreTypes.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
APlayerControllerPVZ::APlayerControllerPVZ(){bShowMouseCursor=true;bEnableClickEvents=true;}
void APlayerControllerPVZ::BeginPlay(){
 Super::BeginPlay();FInputModeGameAndUI Mode;Mode.SetHideCursorDuringCapture(false);Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);SetInputMode(Mode);
 FVector Target(630,320,0),Position=Target+FVector(0,1780,1550)*3;
 if(FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview"))){Target=FVector(350,240,80);Position=Target+FVector(0,1780,1550)*3;}
 if(FParse::Param(FCommandLine::Get(),TEXT("GardenBackdropReview"))){Target=FVector(650,-650,80);Position=Target+FVector(0,1780,1550)*3;}
 GardenCamera=GetWorld()->SpawnActor<ACameraActor>(Position,(Target-Position).Rotation());
 auto* Camera=GardenCamera->GetCameraComponent();Camera->ProjectionMode=ECameraProjectionMode::Perspective;
 Camera->SetFieldOfView(19.86f);
 Camera->bConstrainAspectRatio=false;Camera->bOverrideAspectRatioAxisConstraint=true;
 Camera->AspectRatioAxisConstraint=AspectRatio_MaintainXFOV;
 Camera->bAutoCalculateOrthoPlanes=false;Camera->OrthoNearClipPlane=10;Camera->OrthoFarClipPlane=10000;SetViewTarget(GardenCamera);
}
void APlayerControllerPVZ::PlayerTick(float D){
 Super::PlayerTick(D);if(GardenCamera){int W,H;GetViewportSize(W,H);if(H>0){
  float Width=FMath::Max(2480.f,1395.f*float(W)/H);
  if(FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview")))Width=FMath::Max(1180.f,664.f*float(W)/H);
  if(FParse::Param(FCommandLine::Get(),TEXT("GardenBackdropReview")))Width=FMath::Max(3000.f,1688.f*float(W)/H);
  float Distance=FVector(0,1780,1550).Size()*3;
  GardenCamera->GetCameraComponent()->SetFieldOfView(FMath::RadiansToDegrees(2*FMath::Atan(Width/(2*Distance))));
 }}
}
void APlayerControllerPVZ::SetupInputComponent(){
 Super::SetupInputComponent();
 InputComponent->BindKey(EKeys::LeftMouseButton,IE_Pressed,this,&APlayerControllerPVZ::OnLeftClick);
 InputComponent->BindKey(EKeys::RightMouseButton,IE_Pressed,this,&APlayerControllerPVZ::OnRightClick);
 InputComponent->BindKey(EKeys::Escape,IE_Pressed,this,&APlayerControllerPVZ::PauseGame);
 InputComponent->BindKey(EKeys::SpaceBar,IE_Pressed,this,&APlayerControllerPVZ::PauseGame);
 InputComponent->BindKey(EKeys::R,IE_Pressed,this,&APlayerControllerPVZ::Restart);
 InputComponent->BindKey(EKeys::F,IE_Pressed,this,&APlayerControllerPVZ::Faster);
 InputComponent->BindKey(EKeys::One,IE_Pressed,this,&APlayerControllerPVZ::One);InputComponent->BindKey(EKeys::Two,IE_Pressed,this,&APlayerControllerPVZ::Two);
 InputComponent->BindKey(EKeys::Three,IE_Pressed,this,&APlayerControllerPVZ::Three);InputComponent->BindKey(EKeys::Four,IE_Pressed,this,&APlayerControllerPVZ::Four);
 InputComponent->BindKey(EKeys::Seven,IE_Pressed,this,&APlayerControllerPVZ::Seven);
 InputComponent->BindKey(EKeys::Eight,IE_Pressed,this,&APlayerControllerPVZ::Eight);
 InputComponent->BindKey(EKeys::Nine,IE_Pressed,this,&APlayerControllerPVZ::Nine);
 InputComponent->BindKey(EKeys::Q,IE_Pressed,this,&APlayerControllerPVZ::Food);
 InputComponent->BindKey(EKeys::Five,IE_Pressed,this,&APlayerControllerPVZ::Five);InputComponent->BindKey(EKeys::Six,IE_Pressed,this,&APlayerControllerPVZ::Six);
}
bool APlayerControllerPVZ::HoverCell(int& R,int& C)const{
 auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->Grid)return false;
 FVector O,D;if(!DeprojectMousePositionToWorld(O,D)||FMath::Abs(D.Z)<.001)return false;
 double T=-O.Z/D.Z;if(T<0)return false;return G->Grid->WorldPositionToTile(O+D*T,R,C);
}
void APlayerControllerPVZ::SelectPlant(TSubclassOf<APlantBase> P,int32 Cost){SelectedPlantClass=P;SelectedPlantCost=Cost;}
void APlayerControllerPVZ::CancelSelection(){SelectedPlantClass=nullptr;SelectedPlantCost=0;if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())G->Selected=-1;}
void APlayerControllerPVZ::OnLeftClick(){
 float X,Y;if(!GetMousePosition(X,Y))return;
 if(auto* H=Cast<AGardenHUD>(GetHUD()))if(H->HandleClick(X,Y))return;
 auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G||!G->IsRunning())return;
 int ViewW,ViewH;GetViewportSize(ViewW,ViewH);
 ASunPickup* Best=nullptr;float Distance=42*FMath::Max(.6f,ViewH/900.f);
 for(TActorIterator<ASunPickup> It(GetWorld());It;++It){
  FVector2D Screen;if(ProjectWorldLocationToScreen(It->GetActorLocation(),Screen)){
   float D=FVector2D::Distance(Screen,FVector2D(X,Y));if(D<Distance){Distance=D;Best=*It;}
  }
 }
 if(Best){Best->Collect();return;}int R,C;if(!HoverCell(R,C))return;
 if(G->Selected==8)G->Shovel(R,C);else if(G->Selected==9)G->FeedPlant(R,C);else G->Place(G->Selected,R,C);
}
void APlayerControllerPVZ::OnRightClick(){CancelSelection();}
void APlayerControllerPVZ::PauseGame(){if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())G->PauseToggle();}
void APlayerControllerPVZ::Restart(){if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())if(G->Phase==EGardenPhase::Won||G->Phase==EGardenPhase::Lost)G->StartGame();}
void APlayerControllerPVZ::Faster(){if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())if(G->IsRunning()){G->Speed=G->Speed==1?2:1;UGameplayStatics::SetGlobalTimeDilation(GetWorld(),G->Speed);}}
#define GARDEN_SELECT(Method,Value) void APlayerControllerPVZ::Method(){if(auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>())if(G->IsRunning())G->Selected=Value;}
GARDEN_SELECT(One,0)
GARDEN_SELECT(Two,1)
GARDEN_SELECT(Three,2)
GARDEN_SELECT(Four,3)
GARDEN_SELECT(Five,4)
GARDEN_SELECT(Six,5)
GARDEN_SELECT(Seven,6)
GARDEN_SELECT(Eight,7)
GARDEN_SELECT(Nine,8)
GARDEN_SELECT(Food,9)
