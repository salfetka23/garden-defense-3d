#include "GameModePVZ.h"
#include "GardenRules.h"
#include "GardenSave.h"
#include "PlantBase.h"
#include "ZombieBase.h"
#include "GridManager.h"
#include "SunManager.h"
#include "VoxelActor.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/SpotLight.h"
#include "Components/SpotLightComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

void AGameModePVZ::SelectMission(int Index){
 if(Phase!=EGardenPhase::Menu||Index<0||Index>2)return;
 if(Save&&Index>Save->UnlockedMission){Notify(TEXT("Сначала завершите предыдущую миссию."));return;}
 Mission=Index;TotalWaves=GardenRules::MissionWaves(Mission);ApplyMissionLighting();
}
void AGameModePVZ::NextMission(){
 if(Phase!=EGardenPhase::Won)return;
 Mission=FMath::Min(2,Mission+1);StartGame();
}
bool AGameModePVZ::FeedPlant(int R,int C){
 if(!IsRunning()||PlantFood<=0||!Grid)return false;
 auto* P=Cast<APlantBase>(Grid->PlantAt(R,C));
 if(!IsValid(P)||P->Kind==4||P->PowerTime>0)return false;
 --PlantFood;P->PowerTime=7;P->ActionTimer=0;
 if(P->Kind==2){P->CurrentHealth=P->MaxHealth;P->BuildModel();}
 if(P->Kind==1)for(int I=0;I<4;++I)SpawnSun(P->GetActorLocation()+FVector((I-1.5f)*25,0,130));
 Burst(P->GetActorLocation()+FVector(0,0,90),FColor(140,255,220),2);
 Sound(TEXT("Collect"));Notify(TEXT("Усиление на 7 секунд!"));return true;
}
void AGameModePVZ::ApplyMissionLighting(){
 for(TActorIterator<ASpotLight> It(GetWorld());It;++It)if(It->ActorHasTag(TEXT("GardenShaft")))It->GetLightComponent()->SetVisibility(Quality==2);
 for(TActorIterator<ADirectionalLight> It(GetWorld());It;++It){
  auto* L=Cast<UDirectionalLightComponent>(It->GetLightComponent());
  if(!L||!L->CastShadows)continue;
  L->SetLightColor(Mission==1?FLinearColor(1,.84f,.62f):Mission==2?FLinearColor(1,.79f,.61f):FLinearColor(1,.96f,.88f));
  L->SetEnableLightShaftOcclusion(Quality==2);L->SetVolumetricScatteringIntensity(Quality==2?1.6f:0);
 }
 for(TActorIterator<AExponentialHeightFog> It(GetWorld());It;++It){
  auto* Fog=It->GetComponent();Fog->SetVolumetricFog(Quality==2);
  Fog->SetFogDensity(Mission==1?.006f:.003f);Fog->SetFogMaxOpacity(.18f);
  Fog->SetFogInscatteringColor(Mission==1?FLinearColor(.65f,.47f,.25f):FLinearColor(.32f,.46f,.55f));
 }
 for(TActorIterator<AVoxelActor> It(GetWorld());It;++It)if(It->ActorHasTag(TEXT("MissionDecor")))It->Destroy();
 if(Mission==0)return;
 auto* S=GetWorld()->SpawnActor<AVoxelActor>();S->Tags.Add(TEXT("MissionDecor"));
 for(int I=0;I<5;++I){FVector P(70+I*270,-380,0);
  if(Mission==1){
   S->Surface(.85f);S->Box(P+FVector(0,0,15),FVector(110,85,30),FColor(188,138,65));
   S->Limb(P+FVector(0,0,30),P+FVector(0,0,145),36,25,FColor(231,184,98),4);
   S->Limb(P+FVector(0,0,145),P+FVector(0,0,190),25,0,FColor(244,208,128),4);
   for(int J=0;J<4;++J)S->Box(P+FVector(0,27,50+J*23),FVector(13,3,9),FColor(111,74,40));
  }else{
   S->Surface(.36f,.7f);S->Box(P+FVector(0,0,18),FVector(105,88,36),FColor(62,80,85));
   S->Limb(P+FVector(0,0,30),P+FVector(0,0,167),23,23,FColor(159,101,57),16);
   for(int J=0;J<4;++J)S->Ring(P+FVector(0,0,45+J*32),27,5,FColor(226,174,86));
   S->Ellipsoid(P+FVector(0,0,182),FVector(29),FColor(98,220,227),FRotator::ZeroRotator,18,12);
  }
 }S->Bake();
}
void AGameModePVZ::ExpansionShowcase(){
 Mission=2;FParse::Value(FCommandLine::Get(),TEXT("GardenMission="),Mission);Mission=FMath::Clamp(Mission,1,2);StartGame();Sun->CurrentSun=9999;
 for(int R=0;R<5;++R)for(int C=0;C<4;++C){int K=C==0?1:C==3?7:C==1?5:6;Cooldowns[K]=0;Place(K,R,C);}
 for(int I=0;I<6;++I){auto* Z=SpawnZombieInLane(I%5,4+I%2);Z->SetActorLocation(FVector(980+(I/5)*200,I%5*160,0));}
 auto* Boss=SpawnZombieInLane(2,Mission==1?6:7);Boss->SetActorLocation(FVector(1260,320,0));Boss->AbilityClock=6;
 WaveNumber=TotalWaves;RemainingSpawns=0;Sun->CurrentSun=350;PlantFood=3;MessageTime=0;
}
