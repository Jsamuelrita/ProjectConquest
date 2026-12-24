#pragma once

#include "CoreMinimal.h"
#include "ConquestCharacterBase.h"
#include "ConquestPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * The player's character: third-person camera, input and gait control.
 * Combat, weapon slots and spells will be added here as components.
 */
UCLASS()
class PROJECTCONQUEST_API AConquestPlayerCharacter : public AConquestCharacterBase
{
	GENERATED_BODY()

public:
	AConquestPlayerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
	virtual void PawnClientRestart() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void SprintPressed();
	void SprintReleased();
	void ToggleWalk();
	void MoveReleased();

	// Fraction of sprint speed restored when a root-motion pivot ends (1 = full speed).
	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Movement")
	float PivotExitSpeedFraction = 1.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conquest|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	// Assigned in the Blueprint child (BP_PlayerCharacter).
	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, Category = "Conquest|Input")
	TObjectPtr<UInputAction> ToggleWalkAction;

private:
	bool bSprintHeld = false;
	bool bWalkToggled = false;
	// Camera yaw captured when movement input begins or changes (used when not strafing).
	float LatchedYaw = 0.f;
	bool bHasLatchedYaw = false;
	FVector2D LastMoveAxis = FVector2D::ZeroVector;
	bool bWasRootMotion = false;
	float PivotLogTimer = 0.f;
};