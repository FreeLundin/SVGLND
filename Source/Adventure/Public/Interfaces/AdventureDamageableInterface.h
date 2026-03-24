#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "UObject/Interface.h"
#include "Core/AdventureMacros.h"
#include "AdventureDamageableInterface.generated.h"

ADV_INTERFACE()
class SVGLND__API USVGLND_DamageableInterface : public UInterface
{
    GENERATED_BODY()
};

class SVGLND__API ISVGLND_DamageableInterface
{
    GENERATED_BODY()

public:
    /**
     * Applies damage to the implementing object.
     * @param Amount amount of damage to apply
     * @param Instigator actor causing the damage
     */
    ADV_INTERFACE_FUNC(void)(float Amount, AActor* Instigator);
};