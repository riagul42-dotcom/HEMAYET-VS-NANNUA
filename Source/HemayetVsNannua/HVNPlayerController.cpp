#include "HVNPlayerController.h"
#include "HVNFighterCharacter.h"
#include "HVNTouchControls.h"
#include "Blueprint/UserWidget.h"

AHVNPlayerController::AHVNPlayerController()
{
}

void AHVNPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Spawn on-screen touch controls (Android)
	if (TouchControlsClass)
	{
		TouchControls = CreateWidget<UHVNTouchControls>(this, TouchControlsClass);
		if (TouchControls)
		{
			TouchControls->AddToViewport();
			TouchControls->SetupForPlayer(PlayerIndex);
		}
	}
}

void AHVNPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	// Keyboard/mouse bindings are on the pawn (HVNFighterCharacter::SetupPlayerInputComponent)
}

AHVNFighterCharacter* AHVNPlayerController::GetFighter() const
{
	return Cast<AHVNFighterCharacter>(GetPawn());
}

void AHVNPlayerController::InputMoveForward(float Value)
{
	if (AHVNFighterCharacter* F = GetFighter())
		F->MoveForward(Value);
}

void AHVNPlayerController::InputMoveRight(float Value)
{
	if (AHVNFighterCharacter* F = GetFighter())
		F->MoveRight(Value);
}

void AHVNPlayerController::InputJump()
{
	if (AHVNFighterCharacter* F = GetFighter()) F->Jump();
}

void AHVNPlayerController::InputPunch()
{
	if (AHVNFighterCharacter* F = GetFighter()) F->DoPunch();
}

void AHVNPlayerController::InputKick()
{
	if (AHVNFighterCharacter* F = GetFighter()) F->DoKick();
}

void AHVNPlayerController::InputBlock(bool bPressed)
{
	if (AHVNFighterCharacter* F = GetFighter()) F->SetBlocking(bPressed);
}

void AHVNPlayerController::InputSpecial()
{
	if (AHVNFighterCharacter* F = GetFighter()) F->DoSpecial();
}
