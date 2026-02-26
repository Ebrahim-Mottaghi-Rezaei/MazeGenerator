// Copyright (c) Raja Haris Nauman. All Rights Reserved.
// Original implementation: Raja Haris Nauman
// UE5.x compatibility updates and maintenance: Ebrahim Mottaghi Rezaei
// https://www.linkedin.com/in/ebrahim-mr/

using UnrealBuildTool;

public class Mazes : ModuleRules
{
    public Mazes(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}