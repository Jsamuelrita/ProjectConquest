#include "ConquestCharacterBase.h"
#include "AbilitySystemComponent.h"
#include "ConquestAttributeSet.h"
#include "GameFramework/CharacterMovementComponent.h"

AConquestCharacterBase::AConquestCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AttributeSet = CreateDefaultSubobject<UConquestAttributeSet>(TEXT("AttributeSet"));
}

void AConquestCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	// Apply the speed for the starting gait (after Blueprint values are loaded).
	SetGait(Gait);
}

UAbilitySystemComponent* AConquestCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

float AConquestCharacterBase::GetHealth() const
{
	return AttributeSet ? AttributeSet->GetHealth() : 0.f;
}

float AConquestCharacterBase::GetMaxHealth() const
{
	return AttributeSet ? AttributeSet->GetMaxHealth() : 0.f;
}

void AConquestCharacterBase::SetStance(EConquestStance NewStance)
{
	Stance = NewStance;
}

void AConquestCharacterBase::SetGait(EConquestGait NewGait)
{
	Gait = NewGait;

	float NewSpeed = RunSpeed;
	float NewTurnRate = RunTurnRate;
	switch (Gait)
	{
	case EConquestGait::Walk:
		NewSpeed = WalkSpeed;
		NewTurnRate = WalkTurnRate;
		break;
	case EConquestGait::Sprint:
		NewSpeed = SprintSpeed;
		NewTurnRate = SprintTurnRate;
		break;
	default:
		NewSpeed = RunSpeed;
		NewTurnRate = RunTurnRate;
		break;
	}

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = NewSpeed;
		Move->RotationRate = FRotator(0.f, NewTurnRate, 0.f);
	}
}

void AConquestCharacterBase::SetStrafing(bool bNewStrafing)
{
	bStrafing = bNewStrafing;

	// Strafing: body follows the controller (camera). Otherwise: body turns toward movement.
	bUseControllerRotationYaw = bStrafing;
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->bOrientRotationToMovement = !bStrafing;
	}
}

void AConquestCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}