#include "Gameplay/AdventureBaseAbility.h"

USVGLND_BaseAbility::USVGLND_BaseAbility()
{
    RitualCost = 0.0f;
}

void USVGLND_BaseAbility::OnActivate_Implementation()
{
    // default behaviour: nothing.  Derived classes can call Super...
}
