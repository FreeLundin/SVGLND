 = Get-ChildItem 'C:\Unreal_Projects\SVGLND\Source\Adventure' -Recurse -Include *.h,*.cpp
foreach ( in ) {
     = Get-Content -Raw -LiteralPath .FullName
     = 
     = .Replace('#include  Character/CBP_SVGLND_Character.h','#include Character/CBP_AdventureCharacter.h')
     = .Replace('#include Character/CBP_SVGLND_Character_Mover.h','#include Character/CBP_AdventureCharacter_Mover.h')
     = .Replace('#include Core/SVGLND_PlayerState.h','#include Core/AdventurePlayerState.h')
     = .Replace('#include Core/PC_SVGLND_Controller.h','#include Core/PC_AdventureController.h')
     = .Replace('#include GAS/SVGLND_DefaultAttributesEffect.h','#include GAS/AdventureDefaultAttributesEffect.h')
     = .Replace('#include GAS/SVGLND_GameplayAbility.h','#include GAS/AdventureGameplayAbility.h')
     = .Replace('#include UI/SVGLND_HUDComponent.h','#include UI/AdventureHUDComponent.h')
     = .Replace('#include Components/SVGLND_GASStateTreeBridgeComponent.h','#include Components/AdventureGASStateTreeBridgeComponent.h')
     = .Replace('#include GAS/SVGLND_AttributeSet.h','#include GAS/AdventureAttributeSet.h')
     = .Replace('#include GAS/SVGLND_GameplayTags.h','#include GAS/AdventureGameplayTags.h')
     = .Replace('#include UI/SVGLND_HUDWidget.h','#include UI/AdventureHUDWidget.h')
     = .Replace('#include Core/GM_SVGLND_Mode.h','#include Core/GM_AdventureMode.h')
     = .Replace('#include GM_SVGLND_.h','#include GM_Adventure.h')
     = .Replace('#include SVGLND_Module.h','#include AdventureModule.h')
     = .Replace('#include SVGLND_.h','#include Adventure.h')
    if ( -ne ) { Set-Content -LiteralPath .FullName -Value  }
}
