// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Core Game Mode Implementation

#include "Core/GM_AdventureMode.h"
#include "Character/CBP_AdventureCharacter.h"
#include "Character/CBP_AdventureCharacter_Mover.h"
#include "Core/AdventurePlayerState.h"
#include "Core/PC_AdventureController.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/WorldSettings.h" // needed for GetWorldSettings()
#include "Curves/CurveFloat.h"
#include "GameplayTagsManager.h"

AGM_SVGLND_Mode::AGM_SVGLND_Mode()
{
	// Set default player controller and character class
	// NOTE: Using Mover2 variant (ACBP_SVGLND_Character_Mover) as default pawn
	// for advanced movement system. Can toggle between CMC and Mover2 via blueprint override.
	PlayerControllerClass = APC_SVGLND_Controller::StaticClass();
	DefaultPawnClass = ACBP_SVGLND_Character_Mover::StaticClass();
	PlayerStateClass = ASVGLND_PlayerState::StaticClass();

	// Initialize game configuration
	DamageMultiplier = 1.0f;
	EnemyHealthMultiplier = 1.0f;
	AbilityCostMultiplier = 1.0f;
	bEnableFriendlyFire = false;
	bEnableRespawn = true;
	RespawnDelay = 3.0f;
	bHUDMinimalMode = false;

	// Initialize game state
	CurrentDifficulty = 1; // Normal
	bGamePaused = false;
	bGameOver = false;
	bHUDVisible = true;

	// Create root scene component
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	DefaultSceneRoot = RootComponent;
}

void AGM_SVGLND_Mode::BeginPlay()
{
	Super::BeginPlay();

	// TODO: Initialize game parameters
	// TODO: Spawn initial enemies
	// TODO: Setup level-specific configuration
	// TODO: Trigger opening cinematics or gameplay start
}

void AGM_SVGLND_Mode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	// TODO: Initialize player-specific settings
	// TODO: Bind player to HUD
	// TODO: Setup camera preferences
}

void AGM_SVGLND_Mode::ReturnToMainMenu()
{
	// TODO: Transition back to main menu
	// TODO: Cleanup level resources
	// TODO: Save any persistent state if needed
}

void AGM_SVGLND_Mode::RestartGame()
{
	// TODO: Reload current level
	// TODO: Reset player state
	// TODO: Respawn enemies
}

void AGM_SVGLND_Mode::PauseGame(bool bPause)
{
	bGamePaused = bPause;
	GetWorldSettings()->SetTimeDilation(bPause ? 0.0f : 1.0f);

	// TODO: Update HUD pause state
	// TODO: Disable/enable AI
}

bool AGM_SVGLND_Mode::GetIsGameOver() const
{
	return bGameOver;
}

void AGM_SVGLND_Mode::SetGameOver(bool bGameOverState)
{
	bGameOver = bGameOverState;

	if (bGameOver)
	{
		// TODO: Disable player input
		// TODO: Trigger defeat VFX/audio
		// TODO: Show death/retry UI
	}
}

float AGM_SVGLND_Mode::GetDifficultyMultiplier() const
{
	// Convert difficulty index to multiplier
	switch (CurrentDifficulty)
	{
		case 0: return 0.5f;   // Easy
		case 1: return 1.0f;   // Normal
		case 2: return 2.0f;   // Hard
		default: return 1.0f;
	}
}

void AGM_SVGLND_Mode::SetDifficulty(int32 NewDifficulty)
{
	CurrentDifficulty = FMath::Max(0, FMath::Min(2, NewDifficulty));
	DamageMultiplier = GetDifficultyMultiplier();

	// TODO: Update enemy stats
	// TODO: Adjust ability costs
	// TODO: Update HUD difficulty indicator
}

void AGM_SVGLND_Mode::ToggleHUDVisibility()
{
	bHUDVisible = !bHUDVisible;

	// TODO: Show/hide HUD widget
}

bool AGM_SVGLND_Mode::GetHUDVisible() const
{
	return bHUDVisible;
}

APC_SVGLND_Controller* AGM_SVGLND_Mode::GetSVGLND_PlayerController() const
{
	// TODO: Properly cast GetGameMode()->GetPrimaryPlayerController() to APC_SVGLND_Controller
	// Simplified: return nullptr as placeholder
	return nullptr;
}

ACBP_SVGLND_Character* AGM_SVGLND_Mode::GetSVGLND_Character() const
{
	// TODO: Return player pawn as ACBP_SVGLND_Character
	APC_SVGLND_Controller* PC = GetSVGLND_PlayerController();
	if (PC)
	{
		return Cast<ACBP_SVGLND_Character>(PC->GetPawn());
	}
	return nullptr;
}

void AGM_SVGLND_Mode::PlayGameAudioEvent(FGameplayTag AudioTag, float VolumeMultiplier)
{
	// TODO: Play global audio event
}
