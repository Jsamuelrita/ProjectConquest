#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ConquestTypes.h"
#include "ConquestAnimInstance.generated.h"

class AConquestCharacterBase;
class UCharacterMovementComponent;

/**
 * Reads state from the character and exposes it to the Animation Blueprint.
 * Works for the player and for NPCs.
 */
UCLASS()
class PROJECTCONQUEST_API UConquestAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	// Ground speed in cm/s.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float Speed = 0.f;

	// Movement direction relative to the body, -180 to 180 (positive = right).
	// Always 0 unless strafing, because the body turns toward its movement otherwise.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float Direction = 0.f;

	// Direction at the moment movement input began (picks the Start clip).
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float StartDirection = 0.f;

	// Last direction while input was held (picks the End clip after stopping).
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float StopDirection = 0.f;

	// True while the player is pushing the stick/keys (or the AI is accelerating).
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	bool bHasInput = false;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	bool bIsMoving = false;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	bool bIsFalling = false;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	bool bIsStrafing = false;

	// 0 = on the ground, 1 = first jump, 2 = double jump.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	int32 JumpCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	EConquestStance Stance = EConquestStance::Normal;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	EConquestGait Gait = EConquestGait::Run;

protected:
	UPROPERTY()
	TObjectPtr<AConquestCharacterBase> OwningCharacter;

	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> MovementComponent;
};