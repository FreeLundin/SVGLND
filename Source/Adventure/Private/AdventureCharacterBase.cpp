#include "AdventureCharacterBase.h"

ASVGLND_CharacterBase::ASVGLND_CharacterBase()
{
    // create the GAS-StateTree bridge so designers don't have to add it manually
    GASStateTreeBridge = CreateDefaultSubobject<USVGLND_GASStateTreeBridgeComponent>(TEXT("GASStateTreeBridge"));
}

void ASVGLND_CharacterBase::BeginPlay()
{
    Super::BeginPlay();

    // additional initialization can go here (binding to Mover events, etc.)
}
