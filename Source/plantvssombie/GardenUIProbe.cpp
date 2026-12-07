#include "GameModePVZ.h"
#include "GardenHUD.h"
#include "GardenRules.h"
#include "GardenSave.h"
#include "GridManager.h"
#include "PlayerControllerPVZ.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/PlatformMisc.h"

// Opt-in renderer/UI integration check. Normal launches never execute this code.
void AGameModePVZ::RunUIProbe()
{
 auto* PC=Cast<APlayerControllerPVZ>(UGameplayStatics::GetPlayerController(GetWorld(),0));
 auto* HUD=PC?Cast<AGardenHUD>(PC->GetHUD()):nullptr;
 if(!PC||!HUD){++UIProbeFailures;return;}
 int W,H;PC->GetViewportSize(W,H);
 const float S=FMath::Min(W/1600.f,H/900.f),OX=(W-1600*S)/2,OY=(H-900*S)/2;
 auto Click=[&](float X,float Y){return HUD->HandleClick(OX+X*S,OY+Y*S);};
 auto Check=[&](bool OK,const TCHAR* Name){
  UE_LOG(LogTemp,Display,TEXT("GARDEN_UI %s %s"),OK?TEXT("PASS"):TEXT("FAIL"),Name);
  if(!OK)++UIProbeFailures;
 };
 switch(UIProbeStep++){
 case 0:
  Check(Phase==EGardenPhase::Menu,TEXT("starts at menu"));
  Check(HUD->PortraitCount()==8,TEXT("eight model portraits generated"));
  Click(345,458);Check(IsRunning(),TEXT("start button"));break;
 case 1:{
  bool AllCards=true;for(int I=0;I<8;++I){Click(250+I*128,58);AllCards&=Selected==I;}
  Check(AllCards,TEXT("all eight compact seed card hit boxes"));
  Check(Click(180,80),TEXT("top strip blocks board clicks"));
  Check(!Click(800,AGardenHUD::PlayAreaTop+2),TEXT("exposed garden accepts board clicks"));
  Click(350,75);Check(Selected==1,TEXT("seed card selection"));
  Click(1030,75);Check(Selected==6,TEXT("laser card selection"));
  PC->Eight();Check(Selected==7,TEXT("new plant keyboard selection"));
  Click(1430,847);Check(Selected==9,TEXT("plant food button"));
  PC->Nine();Check(Selected==8,TEXT("shovel keyboard selection"));
  bool AllCells=true;
  for(int R=0;R<5;++R)for(int C=0;C<9;++C){
   FVector2D Screen;FVector Origin,Direction;int Row=-1,Col=-1;
   bool Projected=PC->ProjectWorldLocationToScreen(Grid->GetTileWorldPosition(R,C),Screen);
   bool Ray=PC->DeprojectScreenPositionToWorld(Screen.X,Screen.Y,Origin,Direction);
   bool Cell=Ray&&FMath::Abs(Direction.Z)>.001&&GardenRules::Cell(Origin+Direction*(-Origin.Z/Direction.Z),Row,Col);
   AllCells&=Projected&&Cell&&Row==R&&Col==C&&Screen.X>0&&Screen.X<W&&Screen.Y>OY+AGardenHUD::PlayAreaTop*S&&Screen.Y<OY+AGardenHUD::PlayAreaBottom*S;
  }
  Check(AllCells,TEXT("camera screen-to-cell round trip for all 45 cells"));
  break;}
 case 2:Click(1460,50);Check(Phase==EGardenPhase::Paused,TEXT("pause button"));break;
 case 3:Click(790,400);Check(IsRunning(),TEXT("resume button"));break;
 case 4:PC->PauseGame();break;
 case 5:Click(790,470);Check(Phase==EGardenPhase::Menu&&Zombies.IsEmpty(),TEXT("return to menu"));break;
 case 6:{
  int Previous=Save->UnlockedMission;Save->UnlockedMission=0;SelectMission(1);Check(Mission==0,TEXT("locked mission cannot be selected"));
  Save->UnlockedMission=2;Click(1050,580);Check(Mission==2,TEXT("unlocked mission menu selection"));
  Save->UnlockedMission=Previous;SelectMission(0);break;
 }
 default:
  GetWorldTimerManager().ClearTimer(UIProbeTimer);
  UE_LOG(LogTemp,Display,TEXT("GARDEN_UI_FAILURES=%d"),UIProbeFailures);
  if(UIProbeFailures)FPlatformMisc::RequestExitWithStatus(false,1);
  break;
 }
}

