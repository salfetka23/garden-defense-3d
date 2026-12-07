using UnrealBuildTool;
public class plantvssombie : ModuleRules {
 public plantvssombie(ReadOnlyTargetRules Target) : base(Target) {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  // Keep the small gameplay module easy to inspect and compile independently.
  bUseUnity = false;
  PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent", "SlateCore", "DLSSBlueprint" });
 }
}
