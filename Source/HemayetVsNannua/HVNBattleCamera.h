#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HVNBattleCamera.generated.h"

class UCameraComponent;
class AHVNFighterCharacter;

/**
 * Third-person battle camera: frames BOTH fighters.
 * Sits behind the midpoint, distance auto-zooms with fighter separation.
 * Place one in the level (or spawn via GameMode).
 */
UCLASS()
class HEMAYETVSNANNUA_API AHVNBattleCamera : public AActor
{
	GENERATED_BODY()

public:
	AHVNBattleCamera();

	virtual void Tick(float DeltaTime) override;

	// Camera boom length at minimum fighter distance
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MinDistance = 600.f;

	// Extra distance per unit of fighter separation
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float DistancePerSeparation = 1.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MaxDistance = 2200.f;

	// Height of camera above ground
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float CameraHeight = 220.f;

	// How far behind the fighters (along -forward of arena)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float BackOffset = 400.f;

	// Lerp speed for smooth follow
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float FollowSpeed = 4.f;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* Camera;

	USceneComponent* Pivot;

	AHVNFighterCharacter* FindFighter(bool bPlayerOne) const;
};
