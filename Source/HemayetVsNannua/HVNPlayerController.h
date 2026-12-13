#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HVNPlayerController.generated.h"

class UHVNTouchControls;
class AHVNFighterCharacter;

UCLASS()
class HEMAYETVSNANNUA_API AHVNPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AHVNPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// Which fighter slot this controller owns (0 = Hemayet/P1, 1 = Nannua/P2)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Player")
	int32 PlayerIndex = 0;

	AHVNFighterCharacter* GetFighter() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Touch")
	TSubclassOf<UHVNTouchControls> TouchControlsClass;

	UPROPERTY(BlueprintReadOnly, Category = "Touch")
	UHVNTouchControls* TouchControls = nullptr;

	// Exposed so touch widgets can drive the possessed fighter directly
	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputMoveForward(float Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputMoveRight(float Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputJump();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputPunch();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputKick();

	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputBlock(bool bPressed);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void InputSpecial();
};
