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

	// Vertical velocity in cm/s (positive = rising).
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float VerticalSpeed = 0.f;

	// Direction at the moment of the most recent jump (picks the directional clip).
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float JumpDirection = 0.f;

	// Body turn rate in degrees/second (positive = turning right). Drives the sprint lean.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float TurnRate = 0.f;

	// Angle of the player's input relative to the body, -180..180 (positive = right).
	// Zero while strafing or without input. Used to trigger pivot turns.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float InputAngle = 0.f;

	// Which sprint start to play: 0 = forward, 1 = left, 2 = right, 3 = back-left, 4 = back-right.
	// Captured when input begins from a standstill.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	int32 SprintStartVariant = 0;

	// Angle (degrees) at which a standing start uses the side clips.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Locomotion")
	float SideStartMinAngle = 45.f;

	// Angle (degrees) at which a standing start uses the back clips.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Conquest|Locomotion")
	float BackStartMinAngle = 135.f;

	// Seconds since the player last gave movement input (0 while input is held).
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	float TimeSinceInput = 0.f;

	// True if the character was moving when it last jumped.
	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	bool bJumpWasMoving = false;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	EConquestStance Stance = EConquestStance::Normal;

	UPROPERTY(BlueprintReadOnly, Category = "Conquest|Locomotion")
	EConquestGait Gait = EConquestGait::Run;

protected:
	UPROPERTY()
	TObjectPtr<AConquestCharacterBase> OwningCharacter;

	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> MovementComponent;

	int32 LastJumpCount = 0;
	bool bWasFalling = false;

	bool bPrevHasInputForVariant = false;

	float LastYaw = 0.f;
	bool bYawInitialized = false;
};