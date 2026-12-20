#include "ConquestCharacterBase.h"
#include "AbilitySystemComponent.h"

AConquestCharacterBase::AConquestCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
}

UAbilitySystemComponent* AConquestCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AConquestCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}