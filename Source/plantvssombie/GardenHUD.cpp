#include "GardenHUD.h"
#include "GameModePVZ.h"
#include "GardenSave.h"
#include "GardenRules.h"
#include "PlayerControllerPVZ.h"
#include "PlantBase.h"
#include "ZombieBase.h"
#include "GridManager.h"
#include "SunManager.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "CanvasItem.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/PrimitiveComponent.h"
#include "ProceduralMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "Fonts/SlateFontInfo.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
namespace {
const FLinearColor Ink(.075f,.13f,.12f,1),Panel(.055f,.105f,.093f,.96f),Cream(.94f,.94f,.81f,1),Muted(.57f,.69f,.61f,1),Gold(1,.77f,.29f,1),Mint(.55f,.86f,.47f,1);
const TCHAR* Names[]={TEXT("Горохострел"),TEXT("Подсолнух"),TEXT("Орех-страж"),TEXT("Ледострел"),TEXT("Вишня-бомба"),TEXT("Огнецвет"),TEXT("Лазер-боб"),TEXT("Бок-чой"),TEXT("Лопата"),TEXT("Усиление")};
const TCHAR* Tips[]={TEXT("Стреляет вперёд по своей дорожке."),TEXT("Даёт 25 солнца каждые 10 секунд."),TEXT("Задерживает зомби: 1200 здоровья."),TEXT("Замедляет врага вдвое на 3,5 секунды."),TEXT("Взрывается через 1,4 секунды. Радиус: 280 см."),TEXT("Огненная атака: 45 урона группе на дорожке."),TEXT("Луч: 35 урона всем зомби впереди на дорожке."),TEXT("Ближний бой: 50 урона каждые 0,65 с."),TEXT("Удаляет растение. Солнце не возвращается."),TEXT("Нажмите на растение: усиление на 7 секунд. Заряд за каждые 12 побед.")};
}
void AGardenHUD::Rect(float X,float Y,float W,float H,FLinearColor C){DrawRect(C,OX+X*Scale,OY+Y*Scale,W*Scale,H*Scale);}
void AGardenHUD::Text(const FString& T,float X,float Y,float Size,FLinearColor C){
 const FSlateFontInfo FontInfo(GEngine->GetMediumFont(),FMath::Max(8,FMath::RoundToInt(Size*Scale*.75f)));
 FCanvasTextItem Item(FVector2D(OX+X*Scale,OY+Y*Scale),FText::FromString(T),FontInfo,C);
 Item.bOutlined=false;Canvas->DrawItem(Item);
}
void AGardenHUD::Button(float X,float Y,float W,float H,const FString& Label,int Action,bool Accent){
 bool Hover=MX>=X&&MX<X+W&&MY>=Y&&MY<Y+H;
 Rect(X,Y+4,W,H,FLinearColor(0,0,0,.15f));Rect(X,Y,W,H,Accent?(Hover?Mint:Gold):(Hover?FLinearColor(.19f,.30f,.24f,1):FLinearColor(.13f,.22f,.18f,1)));
 Rect(X,Y,3,H,Accent?Cream:Muted);Text(Label,X+18,Y+(H-21)/2,20,Accent?Ink:Cream);
 Buttons.Add({FVector2D(X,Y),FVector2D(W,H),Action});
}
void AGardenHUD::CreatePortraits(){
 if(!Portraits.IsEmpty())return;
 // One-shot captures: no scene capture or model survives after rendering.
 for(int K=0;K<8;++K){
  FTransform T(FVector(K*500,20000,0));
  auto* Model=GetWorld()->SpawnActorDeferred<APlantBase>(APlantBase::StaticClass(),T);
  if(!Model)continue;
  Model->Kind=K;Model->SetActorTickEnabled(false);Model->FinishSpawning(T);
  Model->SetActorTickEnabled(false);Model->SetActorEnableCollision(false);
  FBox Bounds(ForceInit);
  if(Model->Visual->IsVisible())Bounds+=Model->Visual->Bounds.GetBox();
  if(Model->ImportedVisual->IsVisible())Bounds+=Model->ImportedVisual->Bounds.GetBox();
  const FVector Center=Bounds.GetCenter();
  auto* Target=NewObject<UTextureRenderTarget2D>(this);
  Target->ClearColor=FLinearColor(.055f,.115f,.08f,1);Target->InitCustomFormat(256,256,PF_B8G8R8A8,false);
  Target->UpdateResourceImmediate(true);Portraits.Add(Target);
  auto* Capture=NewObject<USceneCaptureComponent2D>(this);
  Capture->bCaptureEveryFrame=false;Capture->bCaptureOnMovement=false;
  Capture->TextureTarget=Target;Capture->CaptureSource=ESceneCaptureSource::SCS_FinalColorLDR;
  Capture->PrimitiveRenderMode=ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
  Capture->ProjectionType=ECameraProjectionMode::Orthographic;
  Capture->OrthoWidth=FMath::Max(100.f,Bounds.GetSize().GetMax()*1.35f);
  Capture->ShowFlags.SetAtmosphere(false);Capture->ShowFlags.SetFog(false);
  Capture->ShowFlags.SetBloom(false);Capture->ShowFlags.SetMotionBlur(false);
  Capture->PostProcessSettings.bOverride_AutoExposureMethod=true;
  Capture->PostProcessSettings.AutoExposureMethod=EAutoExposureMethod::AEM_Manual;
  Capture->PostProcessSettings.bOverride_AutoExposureBias=true;Capture->PostProcessSettings.AutoExposureBias=1;
  Capture->RegisterComponent();
  FVector Camera=Center+FVector(160,320,140);
  Capture->SetWorldLocationAndRotation(Camera,(Center-Camera).Rotation());
  Capture->ShowOnlyActorComponents(Model);
  FTimerHandle CaptureDelay;
  GetWorldTimerManager().SetTimer(CaptureDelay,FTimerDelegate::CreateWeakLambda(this,[Capture](){
   if(IsValid(Capture))Capture->CaptureScene();
  }),.5f,false);
  // Keep proxies alive through the render submission, then release temporary actors.
  FTimerHandle Cleanup;
  GetWorldTimerManager().SetTimer(Cleanup,FTimerDelegate::CreateWeakLambda(this,[Model,Capture](){
   if(IsValid(Capture))Capture->DestroyComponent();if(IsValid(Model))Model->Destroy();
  }),.8f,false);
 }
 UE_LOG(LogTemp,Display,TEXT("GARDEN_PORTRAITS count=%d resolution=256 one_shot=1"),Portraits.Num());
}
void AGardenHUD::Icon(int K,float X,float Y,float S){
 if(Portraits.IsValidIndex(K)){
  DrawTexture(Portraits[K],OX+(X-4)*Scale,OY+(Y-8)*Scale,52*S*Scale,52*S*Scale,0,0,1,1,FLinearColor::White,BLEND_Opaque);
  return;
 }
 auto B=[&](float A,float B,float W,float H,FLinearColor C){Rect(X+A*S,Y+B*S,W*S,H*S,C);};
 FLinearColor Green(.29f,.57f,.27f,1),Leaf(.58f,.81f,.35f,1);
 if(K==8){B(14,0,5,22,Gold);B(8,21,18,14,Muted);B(12,34,10,5,Muted);return;}
 B(2,32,32,6,Green);B(15,19,7,17,Green);
 if(K==1){
  B(5,3,29,26,Gold);B(12,-2,15,35,Gold);B(10,8,19,17,FLinearColor(.46f,.27f,.13f,1));
  B(14,12,3,4,Ink);B(23,12,3,4,Ink);B(17,21,6,2,Cream);
 }else if(K==2){
  B(5,1,28,35,FLinearColor(.64f,.41f,.21f,1));B(9,-3,21,40,FLinearColor(.76f,.52f,.27f,1));B(13,11,5,7,Cream);B(24,11,5,7,Cream);B(16,14,2,4,Ink);B(27,14,2,4,Ink);
 }else if(K==4){
  B(1,10,18,24,FLinearColor(.88f,.23f,.29f,1));B(22,12,19,24,FLinearColor(.96f,.32f,.29f,1));B(17,-2,5,19,Green);B(18,-4,18,5,Leaf);
 }else{
  FLinearColor C=K==3?FLinearColor(.42f,.8f,.91f,1):K==5?FLinearColor(1,.35f,.07f,1):K==6?FLinearColor(.2f,.9f,.7f,1):K==7?FLinearColor(.7f,.3f,.8f,1):Leaf;
  B(4,0,27,25,C);B(25,9,16,17,C);B(35,12,6,11,Ink);B(13,4,8,8,Cream);B(18,6,4,6,Ink);
 }
}
void AGardenHUD::WorldIndicators(){
 auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();auto* PC=Cast<APlayerControllerPVZ>(PlayerOwner);if(!G||!PC)return;
 auto Bar=[&](FVector P,float Ratio,FLinearColor C){
  FVector2D V;if(!PC->ProjectWorldLocationToScreen(P,V))return;
  DrawRect(FLinearColor(.03f,.06f,.05f,.8f),V.X-23*Scale,V.Y,46*Scale,5*Scale);
  DrawRect(C,V.X-22*Scale,V.Y+Scale,44*Scale*FMath::Clamp(Ratio,0.f,1.f),3*Scale);
 };
 for(TActorIterator<APlantBase> It(GetWorld());It;++It)if(It->ArrivalPose>0||It->UpgradePose>0){
  const bool Upgrade=It->UpgradePose>0;const float T=Upgrade?It->UpgradePose/.8f:It->ArrivalPose/.6f;
  FLinearColor C=Upgrade?Gold:Mint;C.A=T;
  FVector Center=It->GetActorLocation()+FVector(0,0,12+(!Upgrade?0:45*(1-T)));
  for(int I=0;I<32;++I){
   const float A=I*2*PI/32,B=(I+1)*2*PI/32,R=35+(1-T)*42;
   FVector2D P,Q;
   if(PC->ProjectWorldLocationToScreen(Center+FVector(FMath::Cos(A)*R,FMath::Sin(A)*R,0),P)&&PC->ProjectWorldLocationToScreen(Center+FVector(FMath::Cos(B)*R,FMath::Sin(B)*R,0),Q))
    DrawLine(P.X,P.Y,Q.X,Q.Y,C,(Upgrade?3:2)*Scale);
  }
 }
 for(TActorIterator<APlantBase> It(GetWorld());It;++It)if(It->CurrentHealth<It->MaxHealth)Bar(It->GetActorLocation()+FVector(0,0,142),It->CurrentHealth/It->MaxHealth,Mint);
 for(TActorIterator<APlantBase> It(GetWorld());It;++It)if(It->PowerTime>0){
  FVector2D V;if(PC->ProjectWorldLocationToScreen(It->GetActorLocation()+FVector(0,0,160),V))Text(FString::Printf(TEXT("⚡ %.0f с"),It->PowerTime),(V.X-OX)/Scale-20,(V.Y-OY)/Scale,15,FLinearColor(.4f,1,.85f,1));
 }
 for(TActorIterator<APlantBase> It(GetWorld());It;++It)if(It->Kind==0&&It->Level>1){
  FVector2D V;if(PC->ProjectWorldLocationToScreen(It->GetActorLocation()+FVector(0,0,164),V)){
   float X=(V.X-OX)/Scale,Y=(V.Y-OY)/Scale;
   Rect(X-15,Y-5,30,20,Panel);Text(It->Level==2?TEXT("II"):TEXT("III"),X-7,Y-4,15,Gold);
  }
 }
 for(auto& W:G->Zombies)if(auto* Z=W.Get())if(Z->CurrentHealth<Z->MaxHealth)Bar(Z->GetActorLocation()+FVector(0,0,220),Z->CurrentHealth/Z->MaxHealth,Z->SlowRemaining>0?FLinearColor(.3f,.8f,1,1):Gold);
 for(auto& W:G->Zombies)if(auto* Z=W.Get())if(Z->IsBoss()&&Z->CurrentHealth>0){
  Rect(530,201,540,35,Panel);Rect(535,226,530*Z->CurrentHealth/Z->MaxHealth,6,Gold);
  Text(FString::Printf(TEXT("%s  %d / %d"),Z->Variant==6?TEXT("ФАРАОН ПЕСКОВ"):TEXT("МЕДНЫЙ КОЛОСС"),int(Z->CurrentHealth),int(Z->MaxHealth)),548,204,17,Cream);
  if(Z->WarningRow>=0){
   int R0=Z->Variant==6?Z->WarningRow:FMath::Max(0,Z->WarningRow-1),R1=Z->Variant==6?Z->WarningRow:FMath::Min(4,Z->WarningRow+1);
   for(int R=R0;R<=R1;++R)for(int C=0;C<9;++C)if(Z->Variant==6||C==Z->WarningColumn){
    FVector2D V[4];FVector Center(C*160,R*160,5);
    const FVector Off[]={FVector(-72,-72,0),FVector(72,-72,0),FVector(72,72,0),FVector(-72,72,0)};
    for(int I=0;I<4;++I)PC->ProjectWorldLocationToScreen(Center+Off[I],V[I]);
    for(int I=0;I<4;++I)DrawLine(V[I].X,V[I].Y,V[(I+1)%4].X,V[(I+1)%4].Y,FLinearColor(1,.12f,.04f,1),4*Scale);
   }
  }
 }
 int R,C;if(!G->IsRunning()||G->Selected<0||MY<PlayAreaTop||MY>PlayAreaBottom||!PC->HoverCell(R,C))return;
 auto* Existing=Cast<APlantBase>(G->Grid->PlantAt(R,C));
 bool Upgrade=G->Selected==0&&Existing&&Existing->Kind==0&&Existing->Level<GardenRules::MaxPeaLevel;
 int Cost=Upgrade?GardenRules::UpgradeCost(Existing->Level):GardenRules::Cost(G->Selected);
 bool OK=G->Selected==9?(Existing&&Existing->Kind!=4&&Existing->PowerTime<=0&&G->PlantFood>0):G->Selected==8?G->Grid->IsTileOccupied(R,C):(!G->Grid->IsTileOccupied(R,C)||Upgrade)&&G->Cooldowns[G->Selected]<=0&&G->Sun->CurrentSun>=Cost;
 FLinearColor Color=OK?Mint:FLinearColor(1,.35f,.25f,1);FVector Center=G->Grid->GetTileWorldPosition(R,C)+FVector(0,0,3);
 FVector2D V[4];const FVector Offset[]={FVector(-77,-77,0),FVector(77,-77,0),FVector(77,77,0),FVector(-77,77,0)};
 for(int I=0;I<4;++I)PC->ProjectWorldLocationToScreen(Center+Offset[I],V[I]);
 for(int I=0;I<4;++I)DrawLine(V[I].X,V[I].Y,V[(I+1)%4].X,V[(I+1)%4].Y,Color,3*Scale);
}
void AGardenHUD::DrawHUD(){
 Super::DrawHUD();if(!Canvas)return;auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G)return;
 if(FParse::Param(FCommandLine::Get(),TEXT("GardenModelReview"))||FParse::Param(FCommandLine::Get(),TEXT("GardenBackdropReview")))return;
 Scale=FMath::Min(Canvas->SizeX/1600.f,Canvas->SizeY/900.f);OX=(Canvas->SizeX-1600*Scale)/2;OY=(Canvas->SizeY-900*Scale)/2;
 CreatePortraits();
 PlayerOwner->GetMousePosition(MX,MY);MX=(MX-OX)/Scale;MY=(MY-OY)/Scale;Buttons.Reset();
 if(G->Phase!=EGardenPhase::Menu){
  WorldIndicators();
  const FLinearColor Glass(.035f,.075f,.057f,.88f);
  Rect(20,14,155,88,Glass);Rect(1226,14,354,88,Glass);
  Text(TEXT("СОЛНЦЕ"),36,23,12,Muted);Text(FString::FromInt(G->Sun->CurrentSun),35,41,34,Gold);
  Text(TEXT("+25 за сбор"),37,81,11,Muted);
  for(int I=0;I<8;++I){
   float X=190+I*128;bool Selected=G->Selected==I;
   bool Cooling=G->Cooldowns[I]>0,Affordable=G->Sun->CurrentSun>=GardenRules::Cost(I);
   bool Hover=MX>=X&&MX<X+120&&MY>=14&&MY<102;
   Rect(X,18,120,88,FLinearColor(0,0,0,.25f));
   Rect(X,14,120,88,Selected?Gold:Hover?Mint:Muted);
   Rect(X+2,16,116,84,FLinearColor(.055f,.115f,.08f,.96f));
   Rect(X+3,17,114,21,Selected?FLinearColor(.32f,.32f,.12f,1):FLinearColor(.1f,.2f,.13f,1));
   Text(FString::FromInt(I+1),X+7,20,12,Selected?Gold:Muted);
   Text(Names[I],X+22,20,12,Cream);Icon(I,X+12,48,.94f);
   Text(FString::FromInt(GardenRules::Cost(I)),X+66,44,22,Affordable?Gold:FLinearColor(1,.43f,.3f,1));
   Text(Cooling?FString::Printf(TEXT("%.1f с"),G->Cooldowns[I]):Affordable?TEXT("ГОТОВО"):TEXT("МАЛО ☀"),X+65,76,10,Cooling?Cream:Affordable?Mint:FLinearColor(1,.53f,.4f,1));
   if(Cooling){
    float Remaining=FMath::Clamp(G->Cooldowns[I]/GardenRules::Recharge(I),0.f,1.f);
    Rect(X+3,40,55,54,FLinearColor(0,0,0,.28f));
    Rect(X+3,96,114,4,FLinearColor(.02f,.04f,.03f,1));Rect(X+3,96,114*(1-Remaining),4,Mint);
   }
   if(Selected)Rect(X+35,102,50,3,Gold);
   Buttons.Add({FVector2D(X,14),FVector2D(120,88),I});
  }
  Button(1234,22,145,34,G->Speed==1?TEXT("Скорость x1"):TEXT("Скорость x2"),16);
  Button(1391,22,166,34,TEXT("Пауза  [Esc]"),11);
  Text(FString::Printf(TEXT("ВОЛНА  %d / %d"),G->WaveNumber,G->TotalWaves),1240,66,17,Cream);
  Rect(1400,74,154,7,FLinearColor(.02f,.04f,.03f,1));
  Rect(1400,74,154*FMath::Clamp(float(G->WaveNumber)/FMath::Max(1,G->TotalWaves),0.f,1.f),7,Mint);
  Rect(20,830,1118,52,Glass);Rect(1150,830,430,52,Glass);
  Text(G->Selected>=0?Names[G->Selected]:TEXT("Выберите растение"),36,835,17,Cream);
  FString Hint=G->Selected>=0?Tips[G->Selected]:TEXT("1–8: растения. 9: лопата. Q: усиление. Собирайте солнце щелчком.");
  if(G->Selected==0){
   Hint=TEXT("Повторная посадка улучшает горохострел: уровень 2 — 150 солнца, уровень 3 — 250.");
   int HR,HC;auto* PC=Cast<APlayerControllerPVZ>(PlayerOwner);
   if(PC&&PC->HoverCell(HR,HC))if(auto* P=Cast<APlantBase>(G->Grid->PlantAt(HR,HC)))if(P->Kind==0){
    Hint=P->Level>=GardenRules::MaxPeaLevel?TEXT("Уровень 3 — максимальный. Залп из трёх горошин."):
     FString::Printf(TEXT("Улучшить до уровня %d: %d солнца. Залп из %d горошин. Нажмите на растение."),P->Level+1,GardenRules::UpgradeCost(P->Level),P->Level+1);
   }
  }
  Text(Hint,36,859,14,Muted);
  Button(1160,837,170,34,TEXT("Лопата [9]"),8,G->Selected==8);
  Button(1340,837,217,34,FString::Printf(TEXT("Усиление [Q] ×%d"),G->PlantFood),9,G->Selected==9);
  if(G->MessageTime>0){Rect(410,151,780,42,Panel);Text(G->Message,430,161,18,Cream);}
  else if(G->RemainingSpawns==0&&G->Zombies.IsEmpty()&&G->IsRunning()){
   Rect(565,151,470,42,Panel);Text(FString::Printf(TEXT("Следующая волна через %d с"),FMath::CeilToInt(G->NextWave)),590,161,19,Gold);
  }
 }
 if(G->Phase==EGardenPhase::Menu){
  Rect(0,0,1600,900,FLinearColor(.025f,.065f,.05f,.18f));Rect(65,74,560,751,Panel);
  Rect(98,111,42,5,Gold);Text(TEXT("GARDEN DEFENSE  /  VOXEL EDITION"),153,103,14,Muted);
  Text(TEXT("САД ПРОТИВ"),99,156,46,Cream);Text(TEXT("ТЬМЫ"),99,214,67,Gold);
  Text(TEXT("Маленький сад. Большая оборона."),101,305,21,Cream);
  Text(TEXT("Собирайте солнце, выращивайте защитников"),101,349,17,Muted);
  Text(TEXT("Пройдите три миссии и победите боссов."),101,375,17,Muted);
  Button(100,427,490,65,TEXT("Защитить сад     →"),10,true);
  const TCHAR* Ds[]={TEXT("Спокойно"),TEXT("Обычная"),TEXT("Сложно")};const TCHAR* Qs[]={TEXT("Низкая"),TEXT("Средняя"),TEXT("Высокая")};
  Button(100,516,490,45,FString(TEXT("Сложность:  "))+Ds[G->Difficulty],14);
  Button(100,573,490,45,FString(TEXT("Графика:  "))+Qs[G->Quality],13);
  Button(100,630,237,45,G->bSound?TEXT("Звук: вкл."):TEXT("Звук: выкл."),15);
  Button(351,630,239,45,TEXT("Выход"),17);
  Text(TEXT("Мышь — посадка и сбор  •  1–8 — растения"),101,707,16,Muted);
  Text(TEXT("Esc / пробел — пауза  •  F — скорость"),101,733,16,Muted);
  Text(FString::Printf(TEXT("Побед: %d    /    Лучший результат: %d"),G->Save?G->Save->Wins:0,G->Save?G->Save->BestKills:0),101,782,14,Gold);
  Rect(710,230,780,470,Panel);
  Text(TEXT("ЭКСПЕДИЦИЯ"),745,262,32,Gold);
  Text(TEXT("8 растений • 6 рядовых врагов • 2 босса"),745,310,20,Cream);
  const TCHAR* Info[]={TEXT("8 волн • классическая оборона сада"),TEXT("6 волн • мумии и Фараон песков"),TEXT("8 волн • щитоносцы и Медный колосс")};
  for(int I=0;I<3;++I){
   bool Locked=G->Save&&I>G->Save->UnlockedMission;
   Button(745,359+I*95,700,48,FString::Printf(TEXT("%d. %s%s"),I+1,GardenRules::MissionName(I),Locked?TEXT(" — закрыто"):G->Mission==I?TEXT(" — выбрано"):TEXT("")),20+I,G->Mission==I);
   Text(Info[I],762,414+I*95,16,Muted);
  }
  Text(TEXT("Победа открывает следующую миссию."),745,665,16,Muted);
 }else if(G->Phase!=EGardenPhase::Playing){
  Buttons.Reset();
  Rect(0,0,1600,900,FLinearColor(.02f,.045f,.04f,.66f));Rect(470,210,660,487,Panel);
  bool Paused=G->Phase==EGardenPhase::Paused,Won=G->Phase==EGardenPhase::Won;
  Text(Paused?TEXT("ПЕРЕДЫШКА"):Won?TEXT("САД СПАСЁН!"):TEXT("ЗОМБИ ПРОШЛИ"),520,253,40,Won?Gold:Cream);
  Text(Paused?TEXT("Ваши защитники ждут."):FString::Printf(TEXT("Волна %d / %d   •   Побеждено %d зомби"),G->WaveNumber,G->TotalWaves,G->Kills),521,315,20,Muted);
  Button(520,371,560,60,Paused?TEXT("Продолжить"):TEXT("Сыграть ещё раз"),Paused?11:10,true);
  Button(520,450,560,48,TEXT("В главное меню"),12);
  Button(520,516,270,46,FString(TEXT("Графика: "))+FString::FromInt(G->Quality+1),13);
  Button(810,516,270,46,G->bSound?TEXT("Звук: вкл."):TEXT("Звук: выкл."),15);
  if(Won&&G->Mission<2)Button(520,576,560,44,TEXT("Следующая миссия →"),23,true);
  Text(Paused?TEXT("Esc / пробел — вернуться в игру"):Won?TEXT("Все волны отражены. Миссия пройдена."):TEXT("Совет: подсолнухи в тылу, орехи перед стрелками."),520,639,17,Muted);
 }
}
bool AGardenHUD::HandleClick(float X,float Y){
 auto* G=GetWorld()->GetAuthGameMode<AGameModePVZ>();if(!G)return false;X=(X-OX)/Scale;Y=(Y-OY)/Scale;
 for(int I=Buttons.Num()-1;I>=0;--I){const auto& B=Buttons[I];if(X<B.P.X||X>B.P.X+B.S.X||Y<B.P.Y||Y>B.P.Y+B.S.Y)continue;
  int A=B.Action;
  if(A<10){if(G->IsRunning())G->Selected=A;return true;}
  if(A>=20&&A<=22)G->SelectMission(A-20);else if(A==23)G->NextMission();else if(A==10)G->StartGame();else if(A==11)G->PauseToggle();else if(A==12)G->ToMenu();
  else if(A==13)G->CycleQuality();else if(A==14)G->CycleDifficulty();else if(A==15)G->ToggleSound();
  else if(A==16){if(auto* PC=Cast<APlayerControllerPVZ>(PlayerOwner))PC->Faster();}
  else if(A==17)PlayerOwner->ConsoleCommand(TEXT("quit"));
  return true;
 }
 return G->Phase!=EGardenPhase::Playing||Y<PlayAreaTop||Y>PlayAreaBottom;
}


