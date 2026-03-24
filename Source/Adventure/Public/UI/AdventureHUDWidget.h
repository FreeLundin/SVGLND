#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "Blueprint/UserWidget.h"
#include "AdventureHUDWidget.generated.h"

/**
 * Base HUD widget for SVGLND_.  Blueprint subclasses should bind visuals to the
 * exposed events/slots.
 */
UCLASS()
class SVGLND__API USVGLND_HUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    /** Update current Ritual Energy (0-100). */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetRitualEnergy(float NewValue);

    /** Display current camera mode name (TopDown/ThirdPerson/FirstPerson) */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetCameraMode(const FString &ModeName);

    /** Update Rage bar. */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetRage(float NewValue, float MaxValue);

    /** Update Shield bar. */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetShield(float NewValue, float MaxValue);

    /** Update Health bar. */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetHealth(float NewHealth, float MaxHealth);

    /** Update Stamina bar. */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetStamina(float NewStamina, float MaxStamina);

    /** Update ammo count or similar. */
    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void SetAmmo(int32 CurrentAmmo, int32 MaxAmmo);
};