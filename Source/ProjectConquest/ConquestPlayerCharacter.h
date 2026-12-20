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
 * The player's character: third-person camera and input.
 * Combat, weapon slots and spells will be added here as components.
 */
UCLASS()
class PROJECTCONQUEST_API AConquestPlayerCharacter : public AConquestCharacterBase
{
	GENERATED_BODY()

public:
	AConquestPlayerCharacter();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
	virtual void PawnClientRestart() override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);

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
};