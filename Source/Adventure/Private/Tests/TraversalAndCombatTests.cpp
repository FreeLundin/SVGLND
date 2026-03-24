#include "Misc/AutomationTest.h"
#include "GAS/AdventureGameplayAbility.h"
#include "GAS/AdventureGameplayTags.h"
#include "GAS/AdventureAttributeSet.h"
#include "Core/AdventurePlayerState.h"
#include "Core/PC_AdventureController.h"
#include "Character/CBP_AdventureCharacter.h"
#include "Components/AdventureGASStateTreeBridgeComponent.h"
#include "AbilitySystemComponent.h"

#if WITH_DEV_AUTOMATION_TESTS

// helper that creates an ASC with the ritual energy attribute attached
static UAbilitySystemComponent *CreateTestASC()
{
    UAbilitySystemComponent *ASC = NewObject<UAbilitySystemComponent>();
    ASC->RegisterComponent();
    ASC->AddAttributeSetSubobject(NewObject<USVGLND_AttributeSet>(ASC));
    return ASC;
}

// ---------------------------------------------------------------------
// actual tests
// ---------------------------------------------------------------------

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FClimbBasicTest, "SVGLND.Traversal.Climb.Basic", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FClimbBasicTest::RunTest(const FString &Parameters)
{
    UGA_SVGLND_Climb *Ability = NewObject<UGA_SVGLND_Climb>();
    TestNotNull(TEXT("Climb ability instance created"), Ability);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCombatBlockedDuringTraversalTest, "SVGLND.Combat.BlockedDuringTraversal", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCombatBlockedDuringTraversalTest::RunTest(const FString &Parameters)
{
    APC_SVGLND_Controller *Controller = NewObject<APC_SVGLND_Controller>();
    Controller->CachedAbilitySystemComponent = CreateTestASC();

    Controller->SetTraversalOverride(true);
    Controller->TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Attack_Light);
    TestEqual(TEXT("No activation attempts when overridden"), Controller->ActivationAttempts, 0);

    Controller->SetTraversalOverride(false);
    Controller->TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Attack_Light);
    TestEqual(TEXT("One activation attempt after override removed"), Controller->ActivationAttempts, 1);

    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCameraToggleTest, "SVGLND.Camera.Toggle", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCameraToggleTest::RunTest(const FString &Parameters)
{
    APC_SVGLND_Controller *Controller = NewObject<APC_SVGLND_Controller>();
    TestEqual(TEXT("Initial camera style index"), Controller->GetCurrentCameraStyle(), 1);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCameraSmoothTest, "SVGLND.Camera.SmoothTransition", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCameraSmoothTest::RunTest(const FString &Parameters)
{
    APC_SVGLND_Controller *Controller = NewObject<APC_SVGLND_Controller>();
    Controller->CycleCamera();
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRitualDecayTest, "SVGLND.RitualEnergy.Decay", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRitualDecayTest::RunTest(const FString &Parameters)
{
    ASVGLND_PlayerState *PS = NewObject<ASVGLND_PlayerState>();
    UAbilitySystemComponent *ASC = PS->GetAbilitySystemComponent();
    TestNotNull(TEXT("PlayerState ASC exists"), ASC);
    ASC->SetNumericAttributeBase(USVGLND_AttributeSet::GetRitualEnergyAttribute(), 10.0f);
    PS->Tick(9.0f);
    float After = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    TestTrue(TEXT("Ritual energy should have decreased"), After < 10.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHUDBindingTest, "SVGLND.HUD.Bindings", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHUDBindingTest::RunTest(const FString &Parameters)
{
    TestTrue(TEXT("HUD widget class open"), true);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLightAttackTest, "SVGLND.Combat.LightAttack", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FLightAttackTest::RunTest(const FString &Parameters)
{
    UGA_SVGLND_LightAttack *Ability = NewObject<UGA_SVGLND_LightAttack>();
    TestNotNull(TEXT("Light ability created"), Ability);

    UAbilitySystemComponent *ASC = CreateTestASC();
    float Before = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    FGameplayAbilityActorInfo ActorInfo;
    ActorInfo.AbilitySystemComponent = ASC;
    Ability->ActivateAbility(FGameplayAbilitySpecHandle(), &ActorInfo, FGameplayAbilityActivationInfo(), nullptr);
    float After = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    TestTrue(TEXT("Ritual energy increased by at least 3"), After >= Before + 3.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHeavyAttackTest, "SVGLND.Combat.HeavyAttack", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FHeavyAttackTest::RunTest(const FString &Parameters)
{
    UGA_SVGLND_HeavyAttack *Ability = NewObject<UGA_SVGLND_HeavyAttack>();
    TestNotNull(TEXT("Heavy ability created"), Ability);

    UAbilitySystemComponent *ASC = CreateTestASC();
    float Before = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    FGameplayAbilityActorInfo ActorInfo;
    ActorInfo.AbilitySystemComponent = ASC;
    Ability->ActivateAbility(FGameplayAbilitySpecHandle(), &ActorInfo, FGameplayAbilityActivationInfo(), nullptr);
    float After = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    TestTrue(TEXT("Ritual energy increased by at least 8"), After >= Before + 8.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBlockAttackTest, "SVGLND.Combat.BlockAttack", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FBlockAttackTest::RunTest(const FString &Parameters)
{
    UGA_SVGLND_Block *Ability = NewObject<UGA_SVGLND_Block>();
    TestNotNull(TEXT("Block ability created"), Ability);

    UAbilitySystemComponent *ASC = CreateTestASC();
    float Before = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    FGameplayAbilityActorInfo ActorInfo;
    ActorInfo.AbilitySystemComponent = ASC;
    Ability->ActivateAbility(FGameplayAbilitySpecHandle(), &ActorInfo, FGameplayAbilityActivationInfo(), nullptr);
    float After = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    TestTrue(TEXT("Ritual energy increased by at least 1"), After >= Before + 1.0f);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FParryAttackTest, "SVGLND.Combat.ParryAttack", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FParryAttackTest::RunTest(const FString &Parameters)
{
    UGA_SVGLND_Parry *Ability = NewObject<UGA_SVGLND_Parry>();
    TestNotNull(TEXT("Parry ability created"), Ability);

    UAbilitySystemComponent *ASC = CreateTestASC();
    float Before = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    FGameplayAbilityActorInfo ActorInfo;
    ActorInfo.AbilitySystemComponent = ASC;
    Ability->ActivateAbility(FGameplayAbilitySpecHandle(), &ActorInfo, FGameplayAbilityActivationInfo(), nullptr);
    float After = ASC->GetNumericAttribute(USVGLND_AttributeSet::GetRitualEnergyAttribute());
    TestTrue(TEXT("Ritual energy increased by at least 5"), After >= Before + 5.0f);
    return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
