#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HVNTouchControls.generated.h"

class AHVNPlayerController;

/**
 * On-screen touch controls for one player.
 * Player 1 uses the LEFT half of the screen (joystick + buttons).
 * Player 2 uses the RIGHT half.
 * Designed to be subclassed in UMG/Blueprint with the actual widgets bound.
 */
UCLASS()
class HEMAYETVSNANNUA_API UHVNTouchControls : public UUserWidget
{
	GENERATED_BODY()

public:
	// 0 = Hemayet (left side), 1 = Nannua (right side)
	UPROPERTY(BlueprintReadWrite, Category = "Touch")
	int32 OwningPlayerIndex = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Touch")
	AHVNPlayerController* OwnerController = nullptr;

	UFUNCTION(BlueprintCallable, Category = "Touch")
	void SetupForPlayer(int32 PlayerIndex);

	// Called by the virtual joystick widget
	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnJoystickMoved(FVector2D Axis);

	// Called by on-screen buttons
	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnPunchPressed();

	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnKickPressed();

	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnJumpPressed();

	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnSpecialPressed();

	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnBlockPressed();

	UFUNCTION(BlueprintCallable, Category = "Touch")
	void OnBlockReleased();
};
