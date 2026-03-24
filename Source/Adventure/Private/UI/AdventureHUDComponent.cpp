#include "UI/AdventureHUDComponent.h"
#include "GAS/AdventureAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/PlayerController.h"
#include "AbilitySystemInterface.h"

USVGLND_HUDComponent::USVGLND_HUDComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USVGLND_HUDComponent::BeginPlay()
{
    Super::BeginPlay();

    if (HUDClass)
    {
        APlayerController *PC = Cast<APlayerController>(GetOwner());
        if (PC)
        {
            HUDWidget = CreateWidget<USVGLND_HUDWidget>(PC, HUDClass);
            if (HUDWidget)
            {
                HUDWidget->AddToViewport();
            }
        }
    }

    if (UAbilitySystemComponent *ASC = GetASC())
    {
        ASC->GetGameplayAttributeValueChangeDelegate(
               USVGLND_AttributeSet::GetHealthAttribute())
            .AddUObject(this, &USVGLND_HUDComponent::OnHealthChanged);

        ASC->GetGameplayAttributeValueChangeDelegate(
               USVGLND_AttributeSet::GetStaminaAttribute())
            .AddUObject(this, &USVGLND_HUDComponent::OnStaminaChanged);

        ASC->GetGameplayAttributeValueChangeDelegate(
               USVGLND_AttributeSet::GetRitualEnergyAttribute())
            .AddUObject(this, &USVGLND_HUDComponent::OnMagicChanged);

        ASC->GetGameplayAttributeValueChangeDelegate(
               USVGLND_AttributeSet::GetRageAttribute())
            .AddUObject(this, &USVGLND_HUDComponent::OnRageChanged);

        ASC->GetGameplayAttributeValueChangeDelegate(
               USVGLND_AttributeSet::GetShieldAttribute())
            .AddUObject(this, &USVGLND_HUDComponent::OnShieldChanged);
    }
}

const USVGLND_AttributeSet *USVGLND_HUDComponent::GetAttributes() const
{
    if (UAbilitySystemComponent *ASC = GetASC())
    {
        return ASC->GetSet<USVGLND_AttributeSet>();
    }
    return nullptr;
}

UAbilitySystemComponent *USVGLND_HUDComponent::GetASC() const
{
    if (AActor *Owner = GetOwner())
    {
        IAbilitySystemInterface *ASCInterface = Cast<IAbilitySystemInterface>(Owner);
        if (ASCInterface)
        {
            return ASCInterface->GetAbilitySystemComponent();
        }
    }
    return nullptr;
}

void USVGLND_HUDComponent::OnHealthChanged(const FOnAttributeChangeData &Data)
{
    if (HUDWidget)
    {
        if (const USVGLND_AttributeSet *Attr = GetAttributes())
        {
            HUDWidget->SetHealth(Data.NewValue, Attr->GetMaxHealth());
        }
    }
}

void USVGLND_HUDComponent::OnStaminaChanged(const FOnAttributeChangeData &Data)
{
    if (HUDWidget)
    {
        if (const USVGLND_AttributeSet *Attr = GetAttributes())
        {
            HUDWidget->SetStamina(Data.NewValue, Attr->GetMaxStamina());
        }
    }
}

void USVGLND_HUDComponent::OnMagicChanged(const FOnAttributeChangeData &Data)
{
    if (HUDWidget)
    {
        HUDWidget->SetRitualEnergy(Data.NewValue);
    }
}

void USVGLND_HUDComponent::OnRageChanged(const FOnAttributeChangeData &Data)
{
    if (HUDWidget)
    {
        if (const USVGLND_AttributeSet *Attr = GetAttributes())
        {
            HUDWidget->SetRage(Data.NewValue, Attr->GetMaxRage());
        }
    }
}

void USVGLND_HUDComponent::OnShieldChanged(const FOnAttributeChangeData &Data)
{
    if (HUDWidget)
    {
        if (const USVGLND_AttributeSet *Attr = GetAttributes())
        {
            HUDWidget->SetShield(Data.NewValue, Attr->GetMaxShield());
        }
    }
}
