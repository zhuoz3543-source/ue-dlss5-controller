#pragma once
#include "CoreMinimal.h"
#include "Engine/PostProcessVolume.h"
#include "DLSSControlVolume.generated.h"
UCLASS(Blueprintable, meta=(DisplayName="DLSS 5 Control Volume"))
class DLSSCONTROL_API ADLSSControlVolume : public APostProcessVolume
{
 GENERATED_BODY()
public:
 ADLSSControlVolume(const FObjectInitializer& ObjectInitializer);
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5", meta=(ToolTip="Global DLSS control. Use one controller per world. Not spatially blended.")) bool EnableDLSS5=false;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5", meta=(ClampMin="1",ClampMax="4")) int32 PassCount=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5", meta=(ClampMin="0",ClampMax="1")) float Intensity=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Stability") bool EnableSceneGuides=true;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Stability") bool FeedSceneGuides=true;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Stability") bool UseDepth=true;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Stability") bool UseMotionVectors=true;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering", meta=(ClampMin="0",ClampMax="3",ToolTip="Opaque runtime hint; distinct networks are not guaranteed.")) int32 NRPreset=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering", meta=(ClampMin="0",ClampMax="1",ToolTip="0 Natural; 1 Cinematic/alternate")) int32 NRStyle=0;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering", meta=(ClampMin="0",ClampMax="2")) float LocalToneIntensity=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering", meta=(ClampMin="0",ClampMax="2")) float StructureIntensity=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering", meta=(ClampMin="-1",ClampMax="2")) float SkinStructureIntensity=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering") bool AutomaticCharacterMask=true;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="DLSS 5|Neural Rendering", meta=(ToolTip="Native NR hint only. Does not mask UE Slate UI, which renders downstream.")) bool NRUICorrection=false;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Film Grain") bool EnableFilmGrain=false;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Film Grain",meta=(ClampMin="0",ClampMax="1",EditCondition="EnableFilmGrain")) float GrainIntensity=0.2f;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Vignette") bool EnableVignette=false;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Vignette",meta=(ClampMin="0",ClampMax="1",EditCondition="EnableVignette")) float VignetteStrength=0.4f;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Color Grading",meta=(ToolTip="UE color grading alternative, not the ReShade Curves/Tonemap algorithm.")) bool EnableColorGrading=false;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Color Grading",meta=(ClampMin="0",ClampMax="2",EditCondition="EnableColorGrading")) float GlobalSaturation=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Color Grading",meta=(ClampMin="0",ClampMax="2",EditCondition="EnableColorGrading")) float GlobalContrast=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Color Grading",meta=(ClampMin="0.1",ClampMax="3",EditCondition="EnableColorGrading")) float GlobalGamma=1;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Post Effects|UE Color Grading",meta=(ClampMin="0",ClampMax="3",EditCondition="EnableColorGrading")) float GlobalGain=1;
 UFUNCTION(CallInEditor, BlueprintCallable, Category="DLSS 5") void ApplyDLSSSettings();
 UFUNCTION(CallInEditor, BlueprintCallable, Category="DLSS 5") void DisableDLSS5();
 virtual void OnConstruction(const FTransform& Transform) override;
 virtual void BeginPlay() override;
#if WITH_EDITOR
 virtual void PostEditChangeProperty(FPropertyChangedEvent& Event) override;
#endif
};


