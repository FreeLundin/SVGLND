#include "AdventureMoverPawnBase.h"

#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/PlayerState.h"
#include "Components/InputComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemComponent.h"

// Mover includes (paths may vary by engine setup; rely on IntelliSense)
#include "MoverComponent.h" // provided by Mover plugin

// StateTree
#include "Components/StateTreeComponent.h"

ASVGLND_MoverPawnBase::ASVGLND_MoverPawnBase()
{
    PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);

    Mover = CreateDefaultSubobject<UMoverComponent>(TEXT("Mover"));
    StateTree = CreateDefaultSubobject<UStateTreeComponent>(TEXT("StateTree"));

    AutoPossessPlayer = EAutoReceiveInput::Disabled; // GameMode should possess
}

void ASVGLND_MoverPawnBase::BeginPlay()
{
    Super::BeginPlay();

    // StateTree will run if configured with a StateTree asset in BP
}

void ASVGLND_MoverPawnBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // You can forward MoveInput/LookInput into Mover via BP or custom code.
    // Keep heavy logic out of Tick if possible (event-driven preferred).
}

void ASVGLND_MoverPawnBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Minimal legacy axis bindings (you can replace with Enhanced Input)
    PlayerInputComponent->BindAxis("MoveForward", this, &ASVGLND_MoverPawnBase::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ASVGLND_MoverPawnBase::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ASVGLND_MoverPawnBase::LookYaw);
    PlayerInputComponent->BindAxis("LookUp", this, &ASVGLND_MoverPawnBase::LookPitch);

    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ASVGLND_MoverPawnBase::JumpPressed);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ASVGLND_MoverPawnBase::JumpReleased);
}

void ASVGLND_MoverPawnBase::MoveForward(float Value) { MoveInput.Y = Value; }
void ASVGLND_MoverPawnBase::MoveRight(float Value)   { MoveInput.X = Value; }
void ASVGLND_MoverPawnBase::LookYaw(float Value)     { LookInput.X = Value; }
void ASVGLND_MoverPawnBase::LookPitch(float Value)   { LookInput.Y = Value; }

void ASVGLND_MoverPawnBase::JumpPressed()
{
    // Hook to Mover jump if enabled; otherwise use a layered move or mode.
}

void ASVGLND_MoverPawnBase::JumpReleased()
{
}

UAbilitySystemComponent* ASVGLND_MoverPawnBase::GetASCFromPlayerState() const
{
    const APlayerState* PS = GetPlayerState();
    if (!PS) return nullptr;
    return UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(const_cast<APlayerState*>(PS));
}
