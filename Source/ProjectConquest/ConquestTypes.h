#pragma once

#include "CoreMinimal.h"
#include "ConquestTypes.generated.h"

UENUM(BlueprintType)
enum class EConquestStance : uint8
{
	Normal UMETA(DisplayName = "Normal"),
	Combat UMETA(DisplayName = "Combat")
};

UENUM(BlueprintType)
enum class EConquestGait : uint8
{
	Walk   UMETA(DisplayName = "Walk"),
	Run    UMETA(DisplayName = "Run"),
	Sprint UMETA(DisplayName = "Sprint")
};