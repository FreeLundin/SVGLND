#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "GameFramework/Actor.h"
#include "Interfaces/AdventureInteractableInterface.h"
#include "Adventure.h"
#include "InteractableDummy.generated.h"

UCLASS()
class SVGLND__API AInteractableDummy : public AActor, public ISVGLND_InteractableInterface
{
    GENERATED_BODY()

public:
    AInteractableDummy();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interactable")
    FString DummyText;

    // ISVGLND_InteractableInterface
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
    void Interact(AActor* InteractingActor);
    virtual void Interact_Implementation(AActor* InteractingActor) override;
};