// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Core Player Controller Implementation

#include "Core/PC_AdventureController.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Character/CBP_AdventureCharacter.h"
#include "Character/CBP_AdventureCharacter_Mover.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "Engine/LocalPlayer.h" // need full definition for GetSubsystem
#include "GAS/AdventureGameplayTags.h"
#include "GAS/AdventureAttributeSet.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputActionValue.h"
#include "UI/AdventureHUDWidget.h"
#include "Components/AdventureGASStateTreeBridgeComponent.h"
#include "Components/StateTreeComponent.h"

APC_SVGLND_Controller::APC_SVGLND_Controller()
{
	// Initialize input settings
	LookSensitivity = 1.0f;
	bInvertYAxis = false;
	bUseGamepadDeadzone = true;
	GamepadDeadzoneThreshold = 0.1f;

	// Initialize camera state
	CurrentCameraStyleIndex = 1; // ThirdPerson default

	// Initialize pause state
	bGamePaused = false;
}

void APC_SVGLND_Controller::BeginPlay()
{
	Super::BeginPlay();

	// spawn HUD widget if class specified
	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<USVGLND_HUDWidget>(this, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}

	// bind to attribute changes if we already have ASC cached
	if (CachedAbilitySystemComponent != nullptr && HUDWidget != nullptr)
	{
		CachedAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
										USVGLND_AttributeSet::GetRitualEnergyAttribute())
			.AddUObject(this, &APC_SVGLND_Controller::OnRitualEnergyChanged);
	}
}

void APC_SVGLND_Controller::OnPossess(APawn *InPawn)
{
	Super::OnPossess(InPawn);

	// Cache SVGLND_ character reference
	CachedSVGLND_Character = Cast<ACBP_SVGLND_Character>(InPawn);
	CachedSVGLND_Mover = Cast<ACBP_SVGLND_Character_Mover>(InPawn);
	if (CachedSVGLND_Character)
	{
		if (IAbilitySystemInterface *AbilityInterface = Cast<IAbilitySystemInterface>(InPawn))
		{
			CachedAbilitySystemComponent = AbilityInterface->GetAbilitySystemComponent();
		}

		// bind attribute delegate if we also have a HUD
		if (CachedAbilitySystemComponent && HUDWidget)
		{
			CachedAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
											USVGLND_AttributeSet::GetRitualEnergyAttribute())
				.AddUObject(this, &APC_SVGLND_Controller::OnRitualEnergyChanged);

			// initialize display
			float Current = CachedAbilitySystemComponent->GetNumericAttribute(
				USVGLND_AttributeSet::GetRitualEnergyAttribute());
			HUDWidget->SetRitualEnergy(Current);
		}

		// Setup Enhanced Input System
		SetupEnhancedInput();

		// Setup character components (camera, input, etc.)
		if (CachedSVGLND_Character)
		{
			CachedSVGLND_Character->SetupCamera(this);
			CachedSVGLND_Character->SetupInput();
		}
	}
	else if (CachedSVGLND_Mover)
	{
		if (IAbilitySystemInterface *AbilityInterface = Cast<IAbilitySystemInterface>(InPawn))
		{
			CachedAbilitySystemComponent = AbilityInterface->GetAbilitySystemComponent();
		}

		SetupEnhancedInput();
	}
}

void APC_SVGLND_Controller::OnUnPossess()
{
	// Cleanup Enhanced Input
	TeardownEnhancedInput();

	// Clear cached references
	CachedSVGLND_Character = nullptr;
	CachedSVGLND_Mover = nullptr;
	CachedAbilitySystemComponent = nullptr;

	Super::OnUnPossess();
}

void APC_SVGLND_Controller::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Basic non-enhanced bindings as fallback
	if (UInputComponent *IC = InputComponent)
	{
		IC->BindAxis(TEXT("MoveForward"), this, &APC_SVGLND_Controller::OnMoveAxis);
		IC->BindAxis(TEXT("MoveRight"), this, &APC_SVGLND_Controller::OnMoveAxis);
		IC->BindAxis(TEXT("LookUp"), this, &APC_SVGLND_Controller::OnLookAxis);
		IC->BindAxis(TEXT("Turn"), this, &APC_SVGLND_Controller::OnLookAxis);
	}

	// Enhanced Input bindings are handled in SetupEnhancedInput; leave blueprint override opportunity
}

void APC_SVGLND_Controller::SetupEnhancedInput()
{
	if (ULocalPlayer *LP = Cast<ULocalPlayer>(Player))
	{
		if (UEnhancedInputLocalPlayerSubsystem *Subsys = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			// load mapping context asset (should be set in blueprint or via config)
			if (DefaultInputMappingContext)
			{
				Subsys->AddMappingContext(DefaultInputMappingContext, 0);
			}
		}
	}
}

void APC_SVGLND_Controller::TeardownEnhancedInput()
{
	// No-op for baseline
}

void APC_SVGLND_Controller::OnMoveInput(const FInputActionValue &Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (CachedSVGLND_Character)
	{
		CachedSVGLND_Character->AddMovementInput(FVector(MovementVector.X, MovementVector.Y, 0.0f));
	}
	else if (CachedSVGLND_Mover)
	{
		CachedSVGLND_Mover->SetMoveInputVector(MovementVector);
	}
}

void APC_SVGLND_Controller::OnLookInput(const FInputActionValue &Value)
{
	// TODO (TODO-CAMERA-SMOOTH): Update camera rotation based on look input
	const FVector2D LookVector = Value.Get<FVector2D>();
	// TODO (TODO-CAMERA-SMOOTH): Apply sensitivity and inversion settings

	if (CachedSVGLND_Mover)
	{
		CachedSVGLND_Mover->SetLookInputVector(LookVector);
	}
}

void APC_SVGLND_Controller::OnSprintInput(const FInputActionValue &Value)
{
	TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Sprint);
}

void APC_SVGLND_Controller::OnClimbInput(const FInputActionValue &Value)
{
	TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Climb);
}

void APC_SVGLND_Controller::OnDodgeInput(const FInputActionValue &Value)
{
	TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Dodge);
}

void APC_SVGLND_Controller::OnAbilityInput_Light(const FInputActionValue &Value)
{
	if (CachedAbilitySystemComponent)
	{
		TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Attack_Light);
	}
}

void APC_SVGLND_Controller::OnAbilityInput_Heavy(const FInputActionValue &Value)
{
	TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Attack_Heavy);
}

void APC_SVGLND_Controller::OnInteractInput(const FInputActionValue &Value)
{
	TryActivateAbilityByTag(SVGLND_GameplayTags::Ability_Interact);
}

void APC_SVGLND_Controller::TryActivateAbilityByTag(FGameplayTag AbilityTag)
{
	// testing override takes highest precedence
	if (bTraversalOverride)
	{
		UE_LOG(LogTemp, Verbose, TEXT("TryActivateAbilityByTag blocked via override"));
		return;
	}

	// Combat adapter: prevent activating abilities while traversal is active.
	if (CachedSVGLND_Character)
	{
		if (USVGLND_GASStateTreeBridgeComponent *Bridge = CachedSVGLND_Character->FindComponentByClass<USVGLND_GASStateTreeBridgeComponent>())
		{
			if (Bridge->IsTraversalActive())
			{
				// traversal has authority, block combat abilities
				UE_LOG(LogTemp, Verbose, TEXT("TryActivateAbilityByTag blocked during traversal"));
				return;
			}
		}
	}

	if (CachedAbilitySystemComponent && AbilityTag.IsValid())
	{
		// log statistics for tests
		ActivationAttempts++;
		LastAttemptedTag = AbilityTag;

		FGameplayTagContainer TagContainer;
		TagContainer.AddTag(AbilityTag);
		CachedAbilitySystemComponent->TryActivateAbilitiesByTag(TagContainer);
	}
}

void APC_SVGLND_Controller::OnCameraToggleInput(const FInputActionValue &Value)
{
	CycleCamera();
}

void APC_SVGLND_Controller::OnPauseInput(const FInputActionValue &Value)
{
	SetGamePaused(!bGamePaused);
}

void APC_SVGLND_Controller::OnRitualEnergyChanged(const FOnAttributeChangeData &Data)
{
	if (HUDWidget)
	{
		HUDWidget->SetRitualEnergy(Data.NewValue);
	}
}
// fallback handlers for legacy axis bindings
void APC_SVGLND_Controller::OnMoveAxis(float Value)
{
	if (CachedSVGLND_Character)
	{
		CachedSVGLND_Character->AddMovementInput(GetControlRotation().RotateVector(FVector(Value, 0, 0)), 1.0f);
	}
}

void APC_SVGLND_Controller::OnLookAxis(float Value)
{
	AddYawInput(Value * LookSensitivity);
}

ACBP_SVGLND_Character *APC_SVGLND_Controller::GetSVGLND_Character() const
{
	return CachedSVGLND_Character;
}

UAbilitySystemComponent *APC_SVGLND_Controller::GetSVGLND_CharacterAbilitySystem() const
{
	return CachedAbilitySystemComponent;
}

bool APC_SVGLND_Controller::IsGamePaused() const
{
	return bGamePaused;
}

void APC_SVGLND_Controller::SetGamePaused(bool bPause)
{
	bGamePaused = bPause;

	// TODO: Update game world time dilation
	// TODO: Update HUD pause menu visibility
	// TODO: Disable/enable AI
}

// helper struct for camera parameters
struct FCameraSettings
{
	float ArmLength;
	FRotator ArmRotation;
	float FOV;
};

static FCameraSettings GetSettingsForStyle(E_CameraStyle Style)
{
	switch (Style)
	{
	case E_CameraStyle::TopDown:
		return {2000.f, FRotator(-90.f, 0.f, 0.f), 90.f};
	case E_CameraStyle::ThirdPerson:
		return {300.f, FRotator(-10.f, 0.f, 0.f), 90.f};
	case E_CameraStyle::FirstPerson:
		return {0.f, FRotator::ZeroRotator, 100.f};
	default:
		return {300.f, FRotator(-10.f, 0.f, 0.f), 90.f};
	}
}

void APC_SVGLND_Controller::CycleCamera()
{
	if (!CachedSVGLND_Character)
	{
		return;
	}

	// Cycle to next camera mode (TopDown → ThirdPerson → FirstPerson → TopDown)
	CurrentCameraStyleIndex = (CurrentCameraStyleIndex + 1) % 3;
	E_CameraStyle NewCameraStyle = static_cast<E_CameraStyle>(CurrentCameraStyleIndex);
	CachedSVGLND_Character->CameraStyle = NewCameraStyle;

	// start transition toward new parameters
	SetCameraTarget(NewCameraStyle, false);

	// log and HUD
	const FString CameraModeName = (NewCameraStyle == E_CameraStyle::TopDown) ? TEXT("Top-Down") : (NewCameraStyle == E_CameraStyle::ThirdPerson) ? TEXT("Third-Person")
																																				  : TEXT("First-Person");
	UE_LOG(LogTemp, Log, TEXT("APC_SVGLND_Controller::CycleCamera - Switched to %s camera"), *CameraModeName);
	if (HUDWidget)
	{
		HUDWidget->SetCameraMode(CameraModeName);
	}
}

void APC_SVGLND_Controller::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bCameraTransitionActive && CachedSVGLND_Character)
	{
		USpringArmComponent *SpringArm = CachedSVGLND_Character->FindComponentByClass<USpringArmComponent>();
		UCameraComponent *Cam = CachedSVGLND_Character->FindComponentByClass<UCameraComponent>();
		if (SpringArm && Cam)
		{
			CameraTransitionTimer += DeltaTime;
			float Alpha = FMath::Clamp(CameraTransitionTimer / CameraTransitionDuration, 0.f, 1.f);
			SpringArm->TargetArmLength = FMath::Lerp(CameraStartArmLength, CameraTargetArmLength, Alpha);
			SpringArm->SetRelativeRotation(FMath::Lerp(CameraStartArmRotation, CameraTargetArmRotation, Alpha));
			Cam->SetFieldOfView(FMath::Lerp(CameraStartFOV, CameraTargetFOV, Alpha));
			if (Alpha >= 1.f)
			{
				bCameraTransitionActive = false;
			}
		}
	}
}

void APC_SVGLND_Controller::SetCameraTarget(E_CameraStyle Style, bool bInstant)
{
	FCameraSettings Target = GetSettingsForStyle(Style);
	USpringArmComponent *SpringArm = CachedSVGLND_Character ? CachedSVGLND_Character->FindComponentByClass<USpringArmComponent>() : nullptr;
	UCameraComponent *Cam = CachedSVGLND_Character ? CachedSVGLND_Character->FindComponentByClass<UCameraComponent>() : nullptr;
	if (SpringArm && Cam)
	{
		// record start values
		CameraStartArmLength = SpringArm->TargetArmLength;
		CameraStartArmRotation = SpringArm->GetRelativeRotation();
		CameraStartFOV = Cam->FieldOfView;
		// set targets
		CameraTargetArmLength = Target.ArmLength;
		CameraTargetArmRotation = Target.ArmRotation;
		CameraTargetFOV = Target.FOV;
		CameraTransitionTimer = 0.f;
		CameraTransitionDuration = 0.5f;
		bCameraTransitionActive = !bInstant;
		if (bInstant)
		{
			SpringArm->TargetArmLength = Target.ArmLength;
			SpringArm->SetRelativeRotation(Target.ArmRotation);
			Cam->SetFieldOfView(Target.FOV);
		}
	}
}

int32 APC_SVGLND_Controller::GetCurrentCameraStyle() const
{
	return CurrentCameraStyleIndex;
}
