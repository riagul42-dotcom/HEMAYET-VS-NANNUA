#pragma once

#include "CoreMinimal.h"
#include "HVNFighterTypes.generated.h"

UENUM(BlueprintType)
enum class EHVNFighterState : uint8
{
	Idle,
	Walk,
	Jump,
	Punch,
	Kick,
	Special,
	Block,
	Hit,
	Stunned,
	KnockedDown,
	GetUp,
	VictoryDance,
	Defeat
};

UENUM(BlueprintType)
enum class EHVNAttackType : uint8
{
	None,
	Punch,
	Kick,
	Special
};
