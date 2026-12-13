#include "HVNGameMode.h"
#include "HVNFighterCharacter.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"

AHVNGameMode::AHVNGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AHVNGameMode::BeginPlay()
{
	Super::BeginPlay();
	TimeRemaining = MatchDuration;
	SpawnFighters();
}

void AHVNGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	// Local multiplayer: each player gets a controller; second player via "create local player"
}

void AHVNGameMode::RestartPlayer(AController* NewPlayer)
{
	Super::RestartPlayer(NewPlayer);

	// Assign identity based on join order: first player = Hemayet, second = Nannua
	if (AHVNFighterCharacter* F = Cast<AHVNFighterCharacter>(NewPlayer->GetPawn()))
	{
		int32 PlayerIdx = 0;
		APlayerController* PC = Cast<APlayerController>(NewPlayer);
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			if (It->Get() == PC) break;
			PlayerIdx++;
		}
		F->bIsPlayerOne = (PlayerIdx == 0);
		F->FighterName = F->bIsPlayerOne ? TEXT("Hemayet") : TEXT("Nannua");
		F->OnFighterDown.AddDynamic(this, &AHVNGameMode::EndRoundFromFighter);
	}
}

void AHVNGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bMatchOver || bTimerPaused) return;

	TimeRemaining -= DeltaTime;
	if (TimeRemaining <= 0.f)
	{
		// Time up: higher health wins the round
		AHVNFighterCharacter* P1 = nullptr, *P2 = nullptr;
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			AHVNFighterCharacter* F = Cast<AHVNFighterCharacter>(It->Get()->GetPawn());
			if (F && F->bIsPlayerOne) P1 = F;
			else if (F) P2 = F;
		}
		if (P1 && P2)
			EndRound(P1->CurrentHealth >= P2->CurrentHealth ? P1 : P2);
	}
}

void AHVNGameMode::SpawnFighters()
{
	// In the village arena map, two fighter spawn points are placed by level design.
	// This fallback spawns capsule placeholders if no pawns exist.
	UWorld* World = GetWorld();
	int32 FighterCount = 0;
	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		if (It->Get()->GetPawn()) FighterCount++;

	if (FighterCount == 0)
	{
		FVector P1Loc(-200.f, 0.f, 100.f);
		FVector P2Loc(200.f, 0.f, 100.f);
		FTransform T1(FRotator::ZeroRotator, P1Loc);
		FTransform T2(FRotator(0.f, 180.f, 0.f), P2Loc);

		if (AHVNFighterCharacter* F1 = World->SpawnActor<AHVNFighterCharacter>(DefaultPawnClass, T1))
		{
			F1->bIsPlayerOne = true;
			F1->FighterName = TEXT("Hemayet");
			F1->OnFighterDown.AddDynamic(this, &AHVNGameMode::EndRoundFromFighter);
		}
		if (AHVNFighterCharacter* F2 = World->SpawnActor<AHVNFighterCharacter>(DefaultPawnClass, T2))
		{
			F2->bIsPlayerOne = false;
			F2->FighterName = TEXT("Nannua");
			F2->OnFighterDown.AddDynamic(this, &AHVNGameMode::EndRoundFromFighter);
		}
	}
}

void AHVNGameMode::EndRoundFromFighter()
{
	// The surviving fighter is the round winner
	AHVNFighterCharacter* Survivor = nullptr;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AHVNFighterCharacter* F = Cast<AHVNFighterCharacter>(It->Get()->GetPawn());
		if (F && F->CurrentHealth > 0.f) { Survivor = F; break; }
	}
	if (Survivor) EndRound(Survivor);
}

void AHVNGameMode::EndRound(AHVNFighterCharacter* RoundWinner)
{
	bTimerPaused = true;
	if (!RoundWinner) return;

	if (RoundWinner->bIsPlayerOne) P1RoundWins++; else P2RoundWins++;

	if (P1RoundWins >= RoundsToWin || P2RoundWins >= RoundsToWin)
		EndMatch(RoundWinner);
	else
	{
		RoundNumber++;
		// TODO: round-end banner, then ResetRound() after delay
		GetWorldTimerManager().SetTimerForNextTick([this]() { ResetRound(); });
	}
}

void AHVNGameMode::EndMatch(AHVNFighterCharacter* MatchWinner)
{
	bMatchOver = true;
	Winner = MatchWinner;
	if (Winner) Winner->PlayVictory();
}

void AHVNGameMode::ResetRound()
{
	TimeRemaining = MatchDuration;
	bTimerPaused = false;
	// Respawn/reset fighters - implemented when level BP flow is ready
}

FString AHVNGameMode::GetWinnerName() const
{
	return Winner ? Winner->FighterName.ToString() : FString();
}
