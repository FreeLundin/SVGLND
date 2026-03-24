#pragma once

#include "CoreMinimal.h"
#ifndef SVGLND__API
#define SVGLND__API ADVENTURE_API
#endif

#include "GameFramework/Pawn.h"
#include "AdventureMoverPawnBase.generated.h"

class UMoverComponent;         // Mover plugin (Experimental)
class UStateTreeComponent;     // StateTree
class UAbilitySystemComponent; // GAS (optional hook)
class USkeletalMeshComponent;

UCLASS()
class SVGLND__API ASVGLND_MoverPawnBase : public APawn
{
    GENERATED_BODY()

public:
    ASVGLND_MoverPawnBase();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent *PlayerInputComponent) override;

    // --- Components ---
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SVGLND_|Components")
    TObjectPtr<USkeletalMeshComponent> Mesh;

    // Mover movement brain (Experimental)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SVGLND_|Components")
    TObjectPtr<UMoverComponent> Mover;

    // StateTree for high-level locomotion / traversal state orchestration
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SVGLND_|Components")
    TObjectPtr<UStateTreeComponent> StateTree;

    // Optional: GAS hook (if you keep ASC on PlayerState, pawn can still query it)
    UFUNCTION(BlueprintCallable, Category = "SVGLND_|GAS")
    UAbilitySystemComponent *GetASCFromPlayerState() const;

protected:
    // Input handlers (wire to Enhanced Input in BP or C++)
    void MoveForward(float Value);
    void MoveRight(float Value);
    void LookYaw(float Value);
    void LookPitch(float Value);
    void JumpPressed();
    void JumpReleased();

private:
    FVector2D MoveInput = FVector2D::ZeroVector;
    FVector2D LookInput = FVector2D::ZeroVector;
};

UCLASS()
class SVGLND__API ASVGLNDMoverPawnBase : public ASVGLND_MoverPawnBase
{
    GENERATED_BODY()
};