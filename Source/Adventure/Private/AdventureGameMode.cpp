#include "AdventureGameMode.h"
#include "AdventurePlayerController.h"
#include "AdventureCharacterBase.h"

ASVGLND_GameMode::ASVGLND_GameMode()
{
    PlayerControllerClass = ASVGLND_PlayerController::StaticClass();

    // use the C++ base character by default; blueprint child can override if needed
    DefaultPawnClass = ASVGLND_CharacterBase::StaticClass();

    // designers may still create a BP subclass (BP_SVGLND_Character) and set it here or in a child GameMode.
}
