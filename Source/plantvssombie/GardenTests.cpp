#include "GardenRules.h"
#include "Misc/AutomationTest.h"
#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGardenRulesTest,"Garden.Rules.BoundariesAndCombat",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FGardenRulesTest::RunTest(const FString& Parameters) {
 int R,C;
 TestTrue(TEXT("first cell"),GardenRules::Cell(FVector(0,0,0),R,C)&&R==0&&C==0);
 TestTrue(TEXT("last cell"),GardenRules::Cell(FVector(1359.9,719.9,0),R,C)&&R==4&&C==8);
 TestFalse(TEXT("right boundary excluded"),GardenRules::Cell(FVector(1360,0,0),R,C));
 TestFalse(TEXT("bottom boundary excluded"),GardenRules::Cell(FVector(0,720,0),R,C));
 TestFalse(TEXT("left outside"),GardenRules::Cell(FVector(-80.1,0,0),R,C));
 TestTrue(TEXT("high speed projectile cannot tunnel"),GardenRules::SegmentHit(100,700,400,30));
 TestFalse(TEXT("target behind shot"),GardenRules::SegmentHit(500,700,400,30));
 TestEqual(TEXT("sunflower cost"),GardenRules::Cost(1),50);
 TestEqual(TEXT("final wave size"),GardenRules::WaveCount(8),20);
 TestTrue(TEXT("defence recharge longer than shooter"),GardenRules::Recharge(2)>GardenRules::Recharge(0));
 return true;
}
#endif
