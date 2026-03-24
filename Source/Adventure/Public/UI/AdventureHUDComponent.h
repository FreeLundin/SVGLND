#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "Components/ActorComponent.h"
#include "AdventureHUDWidget.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "AdventureHUDComponent.generated.h"

class UAbilitySystemComponent;
class USVGLND_AttributeSet;
class IAbilitySystemInterface;

/**
 * Component that automatically creates a HUD widget and binds it to
 * attributes on the owner's AbilitySystemComponent.  Drop this on a
 * PlayerController (or Pawn) and set HUDClass; the component handles
 * wiring health/stamina/magic updates for you.
 */
UCLASS(ClassGroup = (UI), meta = (BlueprintSpawnableComponent))
class SVGLND__API USVGLND_HUDComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USVGLND_HUDComponent();

    /** Widget class to instantiate and add to viewport. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "HUD")
    TSubclassOf<USVGLND_HUDWidget> HUDClass;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    USVGLND_HUDWidget *HUDWidget;

    // callbacks for attribute changes
    void OnHealthChanged(const FOnAttributeChangeData &Data);

    void OnStaminaChanged(const FOnAttributeChangeData &Data);

    void OnMagicChanged(const FOnAttributeChangeData &Data);

    void OnRageChanged(const FOnAttributeChangeData &Data);

    void OnShieldChanged(const FOnAttributeChangeData &Data);

    const USVGLND_AttributeSet *GetAttributes() const;
    UAbilitySystemComponent *GetASC() const;
};