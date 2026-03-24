// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Mover-based Character Variant

#include "Character/CBP_AdventureCharacter_Mover.h"
#include "Character/CBP_AdventureCharacter.h" // traversal structs
#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Actor.h"
#include "Core/AdventurePlayerState.h"
#include "DefaultMovementSet/CharacterMoverComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "GAS/AdventureDefaultAttributesEffect.h"
#include "GAS/AdventureGameplayAbility.h"
#include "InputAction.h"
#include "InputActionValue.h"

ACBP_SVGLND_Character_Mover::ACBP_SVGLND_Character_Mover()
{
	PrimaryActorTick.bCanEverTick = true;

	SetReplicatingMovement(false);

	AbilitySystemComponent = nullptr;

	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	RootComponent = CapsuleComponent;

	CharacterMoverComponent = CreateDefaultSubobject<UCharacterMoverComponent>(TEXT("CharacterMoverComponent"));
	CharacterMoverComponent->SetUpdatedComponent(CapsuleComponent);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = false;

	DefaultAbilities = {
		UGA_SVGLND_Sprint::StaticClass(),
		UGA_SVGLND_Dodge::StaticClass(),
		UGA_SVGLND_Traversal::StaticClass(),
		UGA_SVGLND_Interact::StaticClass(),
		UGA_SVGLND_LightAttack::StaticClass(),
		UGA_SVGLND_HeavyAttack::StaticClass()};

	DefaultAttributesEffect = UGE_SVGLND_DefaultAttributes::StaticClass();
}

void ACBP_SVGLND_Character_Mover::BeginPlay()
{
	Super::BeginPlay();
}

void ACBP_SVGLND_Character_Mover::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (!CharacterMoverComponent)
	{
		CharacterMoverComponent = FindComponentByClass<UCharacterMoverComponent>();
	}
}

void ACBP_SVGLND_Character_Mover::PossessedBy(AController *NewController)
{
	Super::PossessedBy(NewController);
	InitializeAbilitySystem();
}

void ACBP_SVGLND_Character_Mover::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitializeAbilitySystem();
}

UAbilitySystemComponent *ACBP_SVGLND_Character_Mover::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ACBP_SVGLND_Character_Mover::InitializeAbilitySystem()
{
	ASVGLND_PlayerState *SVGLND_PS = GetPlayerState<ASVGLND_PlayerState>();
	if (!SVGLND_PS)
	{
		return;
	}

	AbilitySystemComponent = SVGLND_PS->GetAbilitySystemComponent();
	if (!AbilitySystemComponent)
	{
		return;
	}

	SVGLND_PS->InitializeAbilitySystem(this, DefaultAbilities, DefaultAttributesEffect);
}

void ACBP_SVGLND_Character_Mover::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (APlayerController *PC = Cast<APlayerController>(GetController()))
	{
		const float LookRate = 100.0f * LookSensitivity;
		const float PitchScale = bInvertLookY ? 1.0f : -1.0f;

		PC->AddYawInput(CachedLookInput.X * LookRate * DeltaTime);
		PC->AddPitchInput(CachedLookInput.Y * LookRate * PitchScale * DeltaTime);
	}

	CachedLookInput = FVector2D::ZeroVector;
}

void ACBP_SVGLND_Character_Mover::SetupPlayerInputComponent(UInputComponent *PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent *Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveInputAction)
		{
			Input->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ACBP_SVGLND_Character_Mover::OnMoveTriggered);
			Input->BindAction(MoveInputAction, ETriggerEvent::Completed, this, &ACBP_SVGLND_Character_Mover::OnMoveCompleted);
		}

		if (LookInputAction)
		{
			Input->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ACBP_SVGLND_Character_Mover::OnLookTriggered);
			Input->BindAction(LookInputAction, ETriggerEvent::Completed, this, &ACBP_SVGLND_Character_Mover::OnLookCompleted);
		}

		if (JumpInputAction)
		{
			Input->BindAction(JumpInputAction, ETriggerEvent::Started, this, &ACBP_SVGLND_Character_Mover::OnJumpStarted);
			Input->BindAction(JumpInputAction, ETriggerEvent::Completed, this, &ACBP_SVGLND_Character_Mover::OnJumpReleased);
		}

		if (SprintInputAction)
		{
			Input->BindAction(SprintInputAction, ETriggerEvent::Started, this, &ACBP_SVGLND_Character_Mover::OnSprintStarted);
			Input->BindAction(SprintInputAction, ETriggerEvent::Completed, this, &ACBP_SVGLND_Character_Mover::OnSprintReleased);
		}

		if (CrouchInputAction)
		{
			Input->BindAction(CrouchInputAction, ETriggerEvent::Started, this, &ACBP_SVGLND_Character_Mover::OnCrouchStarted);
			Input->BindAction(CrouchInputAction, ETriggerEvent::Completed, this, &ACBP_SVGLND_Character_Mover::OnCrouchReleased);
		}
	}
}

void ACBP_SVGLND_Character_Mover::ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext &InputCmdResult)
{
	OnProduceInput(static_cast<float>(SimTimeMs), InputCmdResult);

	FCharacterDefaultInputs &CharacterInputs = InputCmdResult.InputCollection.FindOrAddMutableDataByType<FCharacterDefaultInputs>();

	CharacterInputs.SetMoveInput(EMoveInputType::DirectionalIntent, CachedMoveInputIntent);
	CharacterInputs.OrientationIntent = CachedMoveInputIntent.IsNearlyZero() ? FVector::ZeroVector : CachedMoveInputIntent.GetSafeNormal();
	CharacterInputs.ControlRotation = GetControlRotation();
	CharacterInputs.bIsJumpJustPressed = bJumpJustPressed;
	CharacterInputs.bIsJumpPressed = bJumpHeld;

	bJumpJustPressed = false;

	InputCmdResult = OnProduceInputInBlueprint(static_cast<float>(SimTimeMs), InputCmdResult);
}

void ACBP_SVGLND_Character_Mover::OnProduceInput(float DeltaMs, FMoverInputCmdContext &InputCmdResult)
{
	// Optional override for native extension of input production
}

void ACBP_SVGLND_Character_Mover::SetMoveInputVector(const FVector2D &MoveInput)
{
	CachedMoveInputIntent = FVector(MoveInput.X, MoveInput.Y, 0.0f);
}

void ACBP_SVGLND_Character_Mover::SetLookInputVector(const FVector2D &LookInput)
{
	CachedLookInput = LookInput;
}

void ACBP_SVGLND_Character_Mover::SetJumpPressed(bool bPressed)
{
	bJumpJustPressed = bPressed && !bJumpHeld;
	bJumpHeld = bPressed;
}

void ACBP_SVGLND_Character_Mover::SetSprintPressed(bool bPressed)
{
	bSprintHeld = bPressed;
}

void ACBP_SVGLND_Character_Mover::SetCrouchPressed(bool bPressed)
{
	bCrouchHeld = bPressed;
}

void ACBP_SVGLND_Character_Mover::RequestTraversalVault()
{
	OnTraversalRequestVault();
}

void ACBP_SVGLND_Character_Mover::OnTraversalRequestVault_Implementation()
{
	// default native behaviour for the Mover variant: delegate traversal to the owning character
	UE_LOG(LogTemp, Log, TEXT("[Traversal] Mover vault request (stub)"));
	// The Mover implementation does not implement character traversal checks here.
	// If you need traversal for Mover, implement logic in Blueprint or in a game-specific subclass.
}

void ACBP_SVGLND_Character_Mover::OnTraversalRequestMantle_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("[Traversal] Mover mantle request"));
	// reuse same logic for now
	OnTraversalRequestVault_Implementation();
}

void ACBP_SVGLND_Character_Mover::OnTraversalRequestClimb_Implementation()
{
	UE_LOG(LogTemp, Log, TEXT("[Traversal] Mover climb request"));
	OnTraversalRequestVault_Implementation();
}
void ACBP_SVGLND_Character_Mover::RequestTraversalMantle()
{
	OnTraversalRequestMantle();
}

void ACBP_SVGLND_Character_Mover::RequestTraversalClimb()
{
	OnTraversalRequestClimb();
}

void ACBP_SVGLND_Character_Mover::OnMoveTriggered(const FInputActionValue &Value)
{
	const FVector2D Input = Value.Get<FVector2D>();
	SetMoveInputVector(Input);
}

void ACBP_SVGLND_Character_Mover::OnMoveCompleted(const FInputActionValue &Value)
{
	SetMoveInputVector(FVector2D::ZeroVector);
}

void ACBP_SVGLND_Character_Mover::OnLookTriggered(const FInputActionValue &Value)
{
	const FVector2D Input = Value.Get<FVector2D>();
	SetLookInputVector(Input);
}

void ACBP_SVGLND_Character_Mover::OnLookCompleted(const FInputActionValue &Value)
{
	SetLookInputVector(FVector2D::ZeroVector);
}

void ACBP_SVGLND_Character_Mover::OnJumpStarted(const FInputActionValue &Value)
{
	SetJumpPressed(true);
}

void ACBP_SVGLND_Character_Mover::OnJumpReleased(const FInputActionValue &Value)
{
	SetJumpPressed(false);
}

void ACBP_SVGLND_Character_Mover::OnSprintStarted(const FInputActionValue &Value)
{
	SetSprintPressed(true);
}

void ACBP_SVGLND_Character_Mover::OnSprintReleased(const FInputActionValue &Value)
{
	SetSprintPressed(false);
}

void ACBP_SVGLND_Character_Mover::OnCrouchStarted(const FInputActionValue &Value)
{
	SetCrouchPressed(true);
}

void ACBP_SVGLND_Character_Mover::OnCrouchReleased(const FInputActionValue &Value)
{
	SetCrouchPressed(false);
}
