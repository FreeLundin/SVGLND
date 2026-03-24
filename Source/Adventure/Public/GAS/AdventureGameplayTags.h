// Copyright Epic Games, Inc. All Rights Reserved.
// SVGLND_ Project - Gameplay Tags

#pragma once

#include "NativeGameplayTags.h"

#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

namespace SVGLND_GameplayTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Sprint);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Dodge);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Traversal);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Climb);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Interact);

	// attack tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Attack_Light);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Attack_Heavy);

	// defensive/combat tags
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Attack_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Attack_Parry);
}
