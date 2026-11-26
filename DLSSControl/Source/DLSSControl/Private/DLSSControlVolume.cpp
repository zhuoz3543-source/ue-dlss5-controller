#include "DLSSControlVolume.h"
#include "HAL/IConsoleManager.h"
#include "Modules/ModuleManager.h"
IMPLEMENT_MODULE(FDefaultModuleImpl, DLSSControl)
ADLSSControlVolume::ADLSSControlVolume(const FObjectInitializer& O):Super(O){bUnbound=true; Priority=100;}
void ADLSSControlVolume::ApplyDLSSSettings(){
 if(IsTemplate() || !GetWorld()) return;
 Settings.bOverride_FilmGrainIntensity=EnableFilmGrain;
 Settings.FilmGrainIntensity=GrainIntensity;
 Settings.bOverride_VignetteIntensity=EnableVignette;
 Settings.VignetteIntensity=VignetteStrength;
 Settings.bOverride_ColorSaturation=EnableColorGrading;
 Settings.bOverride_ColorContrast=EnableColorGrading;
 Settings.bOverride_ColorGamma=EnableColorGrading;
 Settings.bOverride_ColorGain=EnableColorGrading;
 Settings.ColorSaturation=FVector4(1,1,1,GlobalSaturation);
 Settings.ColorContrast=FVector4(1,1,1,GlobalContrast);
 Settings.ColorGamma=FVector4(1,1,1,GlobalGamma);
 Settings.ColorGain=FVector4(1,1,1,GlobalGain);
 auto Set=[](const TCHAR* N,float V){if(auto* C=IConsoleManager::Get().FindConsoleVariable(N)) C->Set(V,ECVF_SetByConsole);};
 Set(TEXT("r.DLSS5.Preset"),NRPreset);
 Set(TEXT("r.DLSS5.Style"),NRStyle);
 Set(TEXT("r.DLSS5.LocalTone"),LocalToneIntensity);
 Set(TEXT("r.DLSS5.LocalStructure"),StructureIntensity);
 Set(TEXT("r.DLSS5.SkinStructure"),SkinStructureIntensity);
 Set(TEXT("r.DLSS5.AutoMask"),AutomaticCharacterMask);
 Set(TEXT("r.DLSS5.UICorrection"),NRUICorrection);
 Set(TEXT("r.DLSS5.PassCount"),FMath::Clamp(PassCount,1,4));
 Set(TEXT("r.DLSS5.Intensity"),Intensity);
 Set(TEXT("r.DLSS5.EnableSceneGuides"),EnableSceneGuides);
 Set(TEXT("r.DLSS5.FeedSceneGuides"),FeedSceneGuides);
 Set(TEXT("r.DLSS5.UseDepth"),UseDepth);
 Set(TEXT("r.DLSS5.UseMotionVectors"),UseMotionVectors);
 Set(TEXT("r.DLSS5.Enable"),EnableDLSS5 && bEnabled);
}
void ADLSSControlVolume::DisableDLSS5(){EnableDLSS5=false;ApplyDLSSSettings();}
void ADLSSControlVolume::OnConstruction(const FTransform& T){Super::OnConstruction(T);ApplyDLSSSettings();}
void ADLSSControlVolume::BeginPlay(){Super::BeginPlay();ApplyDLSSSettings();}
#if WITH_EDITOR
void ADLSSControlVolume::PostEditChangeProperty(FPropertyChangedEvent& E){Super::PostEditChangeProperty(E);ApplyDLSSSettings();}
#endif


