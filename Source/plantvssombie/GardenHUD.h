#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GardenHUD.generated.h"
struct FGardenButton {FVector2D P,S;int Action;};
UCLASS()
class PLANTVSSOMBIE_API AGardenHUD : public AHUD {
 GENERATED_BODY()
public:
 static constexpr float PlayAreaTop=108.f;
 static constexpr float PlayAreaBottom=824.f;
 virtual void DrawHUD() override;
 int PortraitCount() const { return Portraits.Num(); }
private:
 UPROPERTY() TArray<class UTextureRenderTarget2D*> Portraits;
 void CreatePortraits();
public:
 bool HandleClick(float X,float Y);
private:
 TArray<FGardenButton> Buttons;
 float Scale=1,OX=0,OY=0,MX=0,MY=0;
 void Rect(float X,float Y,float W,float H,FLinearColor C);
 void Text(const FString& T,float X,float Y,float Size,FLinearColor C);
 void Button(float X,float Y,float W,float H,const FString& Label,int Action,bool Accent=false);
 void Icon(int Kind,float X,float Y,float Size);
 void WorldIndicators();
};


