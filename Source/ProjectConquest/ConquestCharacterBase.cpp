#include "ConquestCharacterBase.h"
#include "AbilitySystemComponent.h"
#include "ConquestAttributeSet.h"

AConquestCharacterBase::AConquestCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AttributeSet = CreateDefaultSubobject<UConquestAttributeSet>(TEXT("AttributeSet"));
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

void AConquestCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}