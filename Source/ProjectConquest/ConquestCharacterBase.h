#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "ConquestTypes.h"
#include "ConquestCharacterBase.generated.h"

class UAbilitySystemComponent;
class UConquestAttributeSet;

/**
 * Shared parent for the player and all NPCs.
 * Owns the Ability System Component, core attributes, stance, gait and strafe state.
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

	UFUNCTION(BlueprintPure, Category = "Conquest|Movement")
	EConquestStance GetStance() const { return Stance; }

	UFUNCTION(BlueprintCallable, Category = "Conquest|Movement")
	void SetStance(EConquestStance NewStance);

	UFUNCTION(BlueprintPure, Category = "Conquest|Movement")
	EConquestGait GetGait() const { return Gait; }

	// Sets the gait and the matching max walk speed.
	UFUNCTION(BlueprintCallable, Category = "Conquest|Movement")
	void SetGait(EConquestGait NewGait);

	UFUNCTION(BlueprintPure, Category = "Conquest|Movement")
	bool IsStrafing() const { return bStrafing; }

	// Strafing: face the camera/target while moving in any of 8 directions.
	UFUNCTION(BlueprintCallable, Category = "Conquest|Movement")
	void SetStrafing(bool bNewStrafing);

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UConquestAttributeSet> AttributeSet;

	// Placeholder speeds (cm/s). Tune these to the animation clips.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Movement")
	float WalkSpeed = 200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Movement")
	float RunSpeed = 500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Movement")
	float SprintSpeed = 750.f;

	// Body turn rate (degrees/second) per gait. Slower at speed gives wider arcs.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Movement")
	float WalkTurnRate = 540.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Movement")
	float RunTurnRate = 400.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Movement")
	float SprintTurnRate = 180.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Movement")
	EConquestStance Stance = EConquestStance::Normal;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Movement")
	EConquestGait Gait = EConquestGait::Run;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Movement")
	bool bStrafing = false;
};