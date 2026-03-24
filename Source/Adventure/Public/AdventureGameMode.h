#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "GameFramework/GameModeBase.h"
#include "AdventureGameMode.generated.h"

UCLASS()
class SVGLND__API ASVGLND_GameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASVGLND_GameMode();
};

UCLASS()
class SVGLND__API ASVGLNDGameMode : public ASVGLND_GameMode
{
    GENERATED_BODY()
};