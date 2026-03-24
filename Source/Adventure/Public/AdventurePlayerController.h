#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "GameFramework/PlayerController.h"
#include "AdventurePlayerController.generated.h"

UCLASS()
class SVGLND__API ASVGLND_PlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
};

UCLASS()
class SVGLND__API ASVGLNDPlayerController : public ASVGLND_PlayerController
{
    GENERATED_BODY()
};