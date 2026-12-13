#include "HVNFightHUD.h"
#include "HVNGameMode.h"
#include "HVNFighterCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"

void AHVNFightHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!Canvas) return;

	AHVNGameMode* GM = GetGameMode();
	if (!GM) return;

	const float W = Canvas->ClipX;
	const float H = Canvas->ClipY;
	const float BarW = W * 0.35f;
	const float BarH = 24.f;
	const float BarY = 30.f;

	// Player 1 health (left, green) - Hemayet
	AHVNFighterCharacter* P1 = GetFighter(true);
	float P1Pct = P1 ? P1->CurrentHealth / P1->MaxHealth : 0.f;
	DrawHealthBar(20.f, BarY, BarW, BarH, P1Pct, FLinearColor(0.2f, 0.8f, 0.2f));
	DrawCenteredText(TEXT("হেমায়েত"), 20.f + BarW * 0.5f, BarY + BarH + 10.f, 1.2f, FLinearColor::White);

	// Player 2 health (right, red) - Nannua
	AHVNFighterCharacter* P2 = GetFighter(false);
	float P2Pct = P2 ? P2->CurrentHealth / P2->MaxHealth : 0.f;
	DrawHealthBar(W - 20.f - BarW, BarY, BarW, BarH, P2Pct, FLinearColor(0.9f, 0.2f, 0.2f));
	DrawCenteredText(TEXT("নান্নুয়া"), W - 20.f - BarW * 0.5f, BarY + BarH + 10.f, 1.2f, FLinearColor::White);

	// Round timer (center)
	int32 Seconds = FMath::CeilToInt(GM->TimeRemaining);
	FString TimeText = FString::Printf(TEXT("%d:%02d"), Seconds / 60, Seconds % 60);
	DrawCenteredText(TimeText, W * 0.5f, BarY, 2.0f, FLinearColor::Yellow);

	// Round wins (dots/pips under timer)
	FString WinsText = FString::Printf(TEXT("রাউন্ড %d  |  %d - %d"),
		GM->RoundNumber, GM->P1RoundWins, GM->P2RoundWins);
	DrawCenteredText(WinsText, W * 0.5f, BarY + 50.f, 1.0f, FLinearColor(0.9f, 0.9f, 0.9f));

	// Match-over banner
	if (GM->bMatchOver && GM->Winner)
	{
		DrawCenteredText(GM->Winner->bIsPlayerOne ? TEXT("হেমায়েত বিজয়ী!") : TEXT("নান্নুয়া বিজয়ী!"),
			W * 0.5f, H * 0.4f, 3.0f, FLinearColor::Yellow);
	}

	// Bengali dialogue subtitle (bottom center)
	// TODO: wire to latest dialogue line from fighters
}

void AHVNFightHUD::DrawHealthBar(float X, float Y, float Width, float Height, float Percent, FLinearColor Color)
{
	// Background
	DrawRect(FLinearColor(0.1f, 0.1f, 0.1f, 0.8f), X, Y, Width, Height);
	// Fill
	DrawRect(Color, X, Y, Width * FMath::Clamp(Percent, 0.f, 1.f), Height);
	// Border
	DrawRect(FLinearColor::Black, X, Y, Width, 2.f);
	DrawRect(FLinearColor::Black, X, Y + Height - 2.f, Width, 2.f);
	DrawRect(FLinearColor::Black, X, Y, 2.f, Height);
	DrawRect(FLinearColor::Black, X + Width - 2.f, Y, 2.f, Height);
}

void AHVNFightHUD::DrawCenteredText(const FString& Text, float X, float Y, float Scale, FLinearColor Color)
{
	if (!BengaliFont) return;
	float TextW, TextH;
	GetTextSize(Text, TextW, TextH, BengaliFont, Scale);
	DrawText(Text, Color, X - TextW * 0.5f, Y, BengaliFont, Scale);
}

AHVNGameMode* AHVNFightHUD::GetGameMode() const
{
	return Cast<AHVNGameMode>(GetWorld()->GetAuthGameMode());
}

AHVNFighterCharacter* AHVNFightHUD::GetFighter(bool bPlayerOne) const
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AHVNFighterCharacter* F = Cast<AHVNFighterCharacter>(It->Get()->GetPawn());
		if (F && F->bIsPlayerOne == bPlayerOne) return F;
	}
	return nullptr;
}
