#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "AdventureMoverPawnBase.h"
#include "Components/AdventureGASStateTreeBridgeComponent.h"
#include "AdventureCharacterBase.generated.h"

UCLASS()
class SVGLND__API ASVGLND_CharacterBase : public ASVGLND_MoverPawnBase
{
    GENERATED_BODY()

public:
    ASVGLND_CharacterBase();

    virtual void BeginPlay() override;

protected:
    // GAS-StateTree bridge
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SVGLND_|Components")
    USVGLND_GASStateTreeBridgeComponent *GASStateTreeBridge;
};

UCLASS()
class SVGLND__API ASVGLNDCharacterBase : public ASVGLND_CharacterBase
{
    GENERATED_BODY()
};