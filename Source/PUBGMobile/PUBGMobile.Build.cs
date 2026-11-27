using UnrealBuildTool;
public class PUBGMobile : ModuleRules
{
    public PUBGMobile(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core", "CoreUObject", "Engine", "InputCore",
            "EnhancedInput", "UMG", "Slate", "SlateCore",
            "AIModule", "GameplayTasks", "NavigationSystem",
            "Niagara", "PhysicsCore", "ChaosVehicles",
            "OnlineSubsystem", "OnlineSubsystemUtils",
            "AndroidPermission", "Voice"
        });

        PrivateDependencyModuleNames.AddRange(new string[] {
            "Slate", "SlateCore", "UMG", "RenderCore",
            "RHI", "Projects"
        });

        if (Target.Platform == UnrealTargetPlatform.Android)
        {
            PublicDependencyModuleNames.Add("AndroidPermission");
        }
    }
}
