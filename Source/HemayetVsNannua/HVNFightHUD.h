#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HVNFightHUD.generated.h"

class AHVNGameMode;
class AHVNFighterCharacter;
class UTexture2D;

UCLASS()
class HEMAYETVSNANNUA_API AHVNFightHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

	UPROPERTY(EditAnywhere, Category = "HUD")
	UFont* BengaliFont;

	UPROPERTY(EditAnywhere, Category = "HUD")
	UTexture2D* HealthBarTexture;

	UPROPERTY(EditAnywhere, Category = "HUD")
	UTexture2D* TimerBackgroundTexture;

private:
	void DrawHealthBar(float X, float Y, float Width, float Height, float Percent, FLinearColor Color);
	void DrawCenteredText(const FString& Text, float X, float Y, float Scale, FLinearColor Color);

	AHVNGameMode* GetGameMode() const;
	AHVNFighterCharacter* GetFighter(bool bPlayerOne) const;
};
