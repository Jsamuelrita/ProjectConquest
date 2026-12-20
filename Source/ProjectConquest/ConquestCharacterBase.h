#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "ConquestCharacterBase.generated.h"

class UAbilitySystemComponent;
class UConquestAttributeSet;

/**
 * Shared parent for the player and all NPCs.
 * Owns the Ability System Component and the core attribute set.
 */
UCLASS(Abstract)
class PROJECTCONQUEST_API AConquestCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AConquestCharacterBase();

	// IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category = "Conquest|Attributes")
	float GetHealth() const;

	UFUNCTION(BlueprintPure, Category = "Conquest|Attributes")
	float GetMaxHealth() const;

protected:
	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UConquestAttributeSet> AttributeSet;
};