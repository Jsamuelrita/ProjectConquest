#include "ConquestAnimInstance.h"
#include "ConquestCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
	// Angle of a world-space direction relative to the character's facing, -180..180.
	float ComputeDirection(const AActor* Actor, const FVector& WorldDirection)
	{
		const FVector Dir = WorldDirection.GetSafeNormal2D();
		const float Forward = FVector::DotProduct(Dir, Actor->GetActorForwardVector());
		const float Right = FVector::DotProduct(Dir, Actor->GetActorRightVector());
		return FMath::RadiansToDegrees(FMath::Atan2(Right, Forward));
	}
}

void UConquestAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// Look the character up lazily; in editor previews there may be none.
	if (!OwningCharacter)
	{
		OwningCharacter = Cast<AConquestCharacterBase>(TryGetPawnOwner());
		if (OwningCharacter)
		{
			MovementComponent = OwningCharacter->GetCharacterMovement();
		}
	}

	if (!OwningCharacter || !MovementComponent)
	{
		return;
	}

	const FVector Velocity2D(MovementComponent->Velocity.X, MovementComponent->Velocity.Y, 0.f);
	Speed = Velocity2D.Size();
	VerticalSpeed = MovementComponent->Velocity.Z;
	bIsMoving = Speed > 3.f;
	bIsFalling = MovementComponent->IsFalling();
	JumpCount = OwningCharacter->JumpCurrentCount;
	Stance = OwningCharacter->GetStance();
	Gait = OwningCharacter->GetGait();
	bIsStrafing = OwningCharacter->IsStrafing();


	// Body turn rate in degrees/second (positive = turning right), smoothed.
	// Zero while strafing, because the body then follows the camera directly.
	const float CurrentYaw = OwningCharacter->GetActorRotation().Yaw;
	if (!bYawInitialized)
	{
		LastYaw = CurrentYaw;
		bYawInitialized = true;
	}
	if (DeltaSeconds > KINDA_SMALL_NUMBER)
	{
		const float RawTurnRate = bIsStrafing
			? 0.f
			: FMath::FindDeltaAngleDegrees(LastYaw, CurrentYaw) / DeltaSeconds;
		TurnRate = FMath::FInterpTo(TurnRate, RawTurnRate, DeltaSeconds, 8.f);
	}
	LastYaw = CurrentYaw;

	const FVector Accel = MovementComponent->GetCurrentAcceleration();
	const bool bNewHasInput = Accel.SizeSquared2D() > 1.f;

	if (bIsStrafing)
	{
		// Use velocity once moving; before that, use the input direction.
		FVector DirVector = FVector::ZeroVector;
		if (Speed > 10.f)
		{
			DirVector = Velocity2D;
		}
		else if (bNewHasInput)
		{
			DirVector = FVector(Accel.X, Accel.Y, 0.f);
		}

		// With no direction (standing still), keep the last value.
		if (!DirVector.IsNearlyZero())
		{
			Direction = ComputeDirection(OwningCharacter, DirVector);
		}
	}
	else
	{
		Direction = 0.f;
	}

	if (bNewHasInput && !bHasInput)
	{
		StartDirection = Direction; // input just began
	}
	if (bNewHasInput)
	{
		StopDirection = Direction; // remembered for the End clip
	}
	bHasInput = bNewHasInput;

	TimeSinceInput = bNewHasInput ? 0.f : TimeSinceInput + DeltaSeconds;

	// Angle between the body and the direction the player wants to go.
	InputAngle = (bHasInput && !bIsStrafing)
		? ComputeDirection(OwningCharacter, FVector(Accel.X, Accel.Y, 0.f))
		: 0.f;

	// Choose the directional sprint start when input begins from a standstill.
	if (bHasInput && !bPrevHasInputForVariant)
	{
		int32 Variant = 0;
		if (!bIsStrafing && Speed < 100.f)
		{
			const float AbsAngle = FMath::Abs(InputAngle);
			if (AbsAngle >= BackStartMinAngle)
			{
				Variant = (InputAngle > 0.f) ? 4 : 3; // back-right / back-left
			}
			else if (AbsAngle >= SideStartMinAngle)
			{
				Variant = (InputAngle > 0.f) ? 2 : 1; // right / left
			}
		}
		SprintStartVariant = Variant;

		
	}
	bPrevHasInputForVariant = bHasInput;


	// While airborne (and on the landing frame), keep the Start direction current,
	// so the first clip after landing matches what the player is holding now.
	if (bIsFalling || bWasFalling)
	{
		StartDirection = Direction;
	}
	bWasFalling = bIsFalling;

	// Capture direction and movement at the moment a jump starts.
	if (JumpCount > LastJumpCount)
	{
		JumpDirection = Direction;
		bJumpWasMoving = Speed > 50.f;
	}
	LastJumpCount = JumpCount;
}