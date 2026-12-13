#include "HVNTouchControls.h"
#include "HVNPlayerController.h"
#include "HVNFighterCharacter.h"
#include "Components/CanvasPanelSlot.h"

void UHVNTouchControls::SetupForPlayer(int32 PlayerIndex)
{
	OwningPlayerIndex = PlayerIndex;
	OwnerController = Cast<AHVNPlayerController>(GetOwningPlayer());

	// Position this widget on the correct half of the screen.
	// P1 -> left half, P2 -> right half.
	if (UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(Slot))
	{
		FAnchors Anchors;
		Anchors.Minimum = FVector2D(PlayerIndex == 0 ? 0.f : 0.5f, 0.5f);
		Anchors.Maximum = FVector2D(PlayerIndex == 0 ? 0.5f : 1.f, 1.f);
		Slot->SetAnchors(Anchors);
		Slot->SetAlignment(FVector2D(0.5f, 0.5f));
		Slot->SetPosition(FVector2D::ZeroVector);
		Slot->SetSize(FVector2D(PlayerIndex == 0 ? -40.f : 40.f, 0.f)); // slight inset
	}
}

void UHVNTouchControls::OnJoystickMoved(FVector2D Axis)
{
	if (!OwnerController) return;
	// Convert screen-space joystick to local move axes
	OwnerController->InputMoveForward(-Axis.Y);
	OwnerController->InputMoveRight(Axis.X);
}

void UHVNTouchControls::OnPunchPressed()    { if (OwnerController) OwnerController->InputPunch(); }
void UHVNTouchControls::OnKickPressed()     { if (OwnerController) OwnerController->InputKick(); }
void UHVNTouchControls::OnJumpPressed()     { if (OwnerController) OwnerController->InputJump(); }
void UHVNTouchControls::OnSpecialPressed()  { if (OwnerController) OwnerController->InputSpecial(); }
void UHVNTouchControls::OnBlockPressed()    { if (OwnerController) OwnerController->InputBlock(true); }
void UHVNTouchControls::OnBlockReleased()   { if (OwnerController) OwnerController->InputBlock(false); }
