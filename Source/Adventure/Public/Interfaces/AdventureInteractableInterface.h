#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "UObject/Interface.h"
#include "Core/AdventureMacros.h"
#include "AdventureInteractableInterface.generated.h"

UINTERFACE(Blueprintable)
class SVGLND__API USVGLND_InteractableInterface : public UInterface
{
    GENERATED_BODY()
};

/**
 * Interface that marks an object as interactable by the player or AI.
 */
class SVGLND__API ISVGLND_InteractableInterface
{
    GENERATED_BODY()

public:
    /**
     * Called when an actor (usually the player) interacts with this object.
     * Default behavior is no-op; override in blueprint or C++.
     */
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interaction")
    void Interact(AActor* InteractingActor);
};