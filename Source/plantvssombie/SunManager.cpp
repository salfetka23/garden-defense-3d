#include "SunManager.h"
ASunManager::ASunManager(){PrimaryActorTick.bCanEverTick=false;}
bool ASunManager::TrySpendSun(int32 A){if(A<0||A>CurrentSun)return false;CurrentSun-=A;OnSunChanged.Broadcast(CurrentSun);return true;}
void ASunManager::AddSun(int32 A){if(A<=0)return;CurrentSun=FMath::Min(9999,CurrentSun+A);OnSunChanged.Broadcast(CurrentSun);}
