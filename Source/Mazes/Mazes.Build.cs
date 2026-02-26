using UnrealBuildTool;

public class Mazes : ModuleRules
{
    public Mazes(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "GeometryFramework", "GeometryScriptingEditor" });
        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}