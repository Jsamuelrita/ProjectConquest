#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "ConquestCharacterBase.generated.h"

class UAbilitySystemComponent;

/**
 * Shared parent for the player and all NPCs.
 * Owns the Ability System Component (spells, dash, combos, stats).
 */
UCLASS(Abstract)
class PROJECTCONQUEST_API AConquestCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AConquestCharacterBase();

	// IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
};