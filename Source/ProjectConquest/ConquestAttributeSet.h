#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "ConquestAttributeSet.generated.h"

// Generates Get/Set/Init helper functions for each attribute.
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * Core stats shared by the player and NPCs.
 * Single-player project, so no replication is set up.
 */
UCLASS()
class PROJECTCONQUEST_API UConquestAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UConquestAttributeSet();

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UConquestAttributeSet, Health)

		UPROPERTY(BlueprintReadOnly, Category = "Conquest|Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UConquestAttributeSet, MaxHealth)
};