#include "ConquestPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

AConquestPlayerCharacter::AConquestPlayerCharacter()
{
	// Needed to resolve the gait every frame.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	// The camera turns with the mouse; the body turns toward movement.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.f, 540.f, 0.f);
	Movement->JumpZVelocity = 700.f;
	Movement->AirControl = 0.35f;
	// MaxWalkSpeed is set from the gait in BeginPlay.

	JumpMaxCount = 2; // normal jump + double jump

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void AConquestPlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Run is the default; Left Ctrl toggles walk; holding Shift sprints.
	EConquestGait DesiredGait = bWalkToggled ? EConquestGait::Walk : EConquestGait::Run;

	if (bSprintHeld && GetStance() != EConquestStance::Combat)
	{
		bool bCanSprint = true;

		// While strafing, sprint only works when moving forward (within 60 degrees).
		if (IsStrafing())
		{
			const FVector Input = GetLastMovementInputVector();
			bCanSprint = !Input.IsNearlyZero()
				&& FVector::DotProduct(Input.GetSafeNormal(), GetActorForwardVector()) >= 0.9f;
		}

		if (bCanSprint)
		{
			DesiredGait = EConquestGait::Sprint;
		}
	}

	if (DesiredGait != GetGait())
	{
		SetGait(DesiredGait);
	}

	// Hand-off after a root-motion pivot: restore sprint speed along the new facing,
	// so the capsule doesn't have to re-accelerate from the pivot's slow exit.
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	const bool bRootMotionNow = MoveComp && MoveComp->HasAnimRootMotion();
	if (bWasRootMotion && !bRootMotionNow && MoveComp
		&& GetGait() == EConquestGait::Sprint
		&& !GetLastMovementInputVector().IsNearlyZero()
		&& MoveComp->IsMovingOnGround())
	{
		const FVector Forward2D = GetActorForwardVector().GetSafeNormal2D();
		MoveComp->Velocity = Forward2D * (SprintSpeed * PivotExitSpeedFraction);
	}

	if (bRootMotionNow || bWasRootMotion)
	{
		UE_LOG(LogTemp, Warning, TEXT("Pivot: RM=%d Speed=%.0f"), bRootMotionNow, GetVelocity().Size2D());
	}

	// Temporary diagnostic: remove once the pivot pause is solved.
	if (bRootMotionNow)
	{
		PivotLogTimer = 0.6f;
	}
	if (PivotLogTimer > 0.f)
	{
		PivotLogTimer -= DeltaSeconds;
		UE_LOG(LogTemp, Warning, TEXT("Pivot: RM=%d Speed=%.0f"), bRootMotionNow, GetVelocity().Size2D());
	}

	bWasRootMotion = bRootMotionNow;
}

void AConquestPlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	if (!DefaultMappingContext)
	{
		UE_LOG(LogTemp, Warning, TEXT("Conquest: DefaultMappingContext is not set on %s"), *GetName());
		return;
	}

	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (const ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AConquestPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AConquestPlayerCharacter::Move);
			EIC->BindAction(MoveAction, ETriggerEvent::Completed, this, &AConquestPlayerCharacter::MoveReleased);
			EIC->BindAction(MoveAction, ETriggerEvent::Canceled, this, &AConquestPlayerCharacter::MoveReleased);
		}
		if (LookAction)
		{
			EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AConquestPlayerCharacter::Look);
		}
		if (JumpAction)
		{
			EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
			EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}
		if (SprintAction)
		{
			EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &AConquestPlayerCharacter::SprintPressed);
			EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &AConquestPlayerCharacter::SprintReleased);
		}
		if (ToggleWalkAction)
		{
			EIC->BindAction(ToggleWalkAction, ETriggerEvent::Started, this, &AConquestPlayerCharacter::ToggleWalk);
		}
	}
}

void AConquestPlayerCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller)
	{
		return;
	}

	const FVector2D Axis = Value.Get<FVector2D>();
	const float CameraYaw = Controller->GetControlRotation().Yaw;

	// While strafing the camera steers live. Otherwise it only counts when the
	// input begins or changes, so swinging the camera can't turn the character.
	if (IsStrafing() || !bHasLatchedYaw || !Axis.Equals(LastMoveAxis, 0.05f))
	{
		LatchedYaw = CameraYaw;
		bHasLatchedYaw = true;
	}
	LastMoveAxis = Axis;

	const FRotator YawRotation(0.f, LatchedYaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, Axis.Y);
	AddMovementInput(Right, Axis.X);
}

void AConquestPlayerCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();

	AddControllerYawInput(Axis.X);
	// Mouse up is positive; pitch input positive looks down, so we flip it.
	AddControllerPitchInput(-Axis.Y);
}

void AConquestPlayerCharacter::SprintPressed()
{
	bSprintHeld = true;
}

void AConquestPlayerCharacter::SprintReleased()
{
	bSprintHeld = false;
}

void AConquestPlayerCharacter::ToggleWalk()
{
	bWalkToggled = !bWalkToggled;
}

void AConquestPlayerCharacter::MoveReleased()
{
	bHasLatchedYaw = false;
	LastMoveAxis = FVector2D::ZeroVector;
}