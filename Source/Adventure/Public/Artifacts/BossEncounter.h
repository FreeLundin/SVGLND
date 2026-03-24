#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "GameFramework/Actor.h"
#include "BossEncounter.generated.h"

UCLASS()
class SVGLND__API ABossEncounter : public AActor
{
    GENERATED_BODY()

public:
    ABossEncounter();

    virtual void BeginPlay() override;

    // placeholder for phase management
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boss")
    int32 CurrentPhase = 1;

    UFUNCTION(BlueprintCallable, Category = "Boss")
    void AdvancePhase();
};