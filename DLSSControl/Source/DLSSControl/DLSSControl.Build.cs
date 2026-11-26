using UnrealBuildTool;
public class DLSSControl : ModuleRules { public DLSSControl(ReadOnlyTargetRules Target):base(Target) { PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs; PublicDependencyModuleNames.AddRange(new string[]{"Core","CoreUObject","Engine"}); } }
