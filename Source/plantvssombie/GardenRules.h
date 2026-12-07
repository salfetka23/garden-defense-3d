#pragma once
#include "CoreMinimal.h"
// Pure rules shared by simulation, UI and tests. Units are centimetres and seconds.
namespace GardenRules
{
constexpr int Rows=5, Columns=9;
constexpr float Tile=160.f;
inline bool Cell(const FVector& P,int& Row,int& Col) {
 Col=FMath::FloorToInt((P.X+Tile*.5f)/Tile); Row=FMath::FloorToInt((P.Y+Tile*.5f)/Tile);
 return Row>=0&&Row<Rows&&Col>=0&&Col<Columns;
}
constexpr int PlantCount=8,Shovel=8,Food=9;
inline int Cost(int Kind) { const int Values[]={100,50,50,175,150,200,225,150}; return Kind>=0&&Kind<PlantCount?Values[Kind]:0; }
inline float Recharge(int Kind) { const float Values[]={3,4,12,6,18,5,7,5}; return Kind>=0&&Kind<PlantCount?Values[Kind]:0; }
inline int MissionWaves(int Mission){return Mission==1?6:8;}
inline const TCHAR* MissionName(int Mission){return Mission==1?TEXT("Пески времени"):Mission==2?TEXT("Медная цитадель"):TEXT("Солнечный сад");}
 constexpr int MaxPeaLevel=3;
 inline int UpgradeCost(int Level) { return Level==1?150:Level==2?250:0; }
 inline float PeaHealth(int Level) { return Level==3?320:Level==2?240:180; }
 inline float PeaDamage(int Level) { return 30+4*(FMath::Clamp(Level,1,3)-1); }
 inline float PeaInterval(int Level) { return 1.25f+.1f*(FMath::Clamp(Level,1,3)-1); }
inline int WaveCount(int Wave) { return 4+Wave*2; }
inline bool SegmentHit(float Start,float End,float Target,float Radius) { return Target+Radius>=Start&&Target-Radius<=End; }
}

