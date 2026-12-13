#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HVNGameMode.generated.h"

class AHVNFighterCharacter;

UCLASS()
class HEMAYETVSNANNUA_API AHVNGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHVNGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void RestartPlayer(AController* NewPlayer) override;

	// Match settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Match")
	float MatchDuration = 120.f; // 2 minutes per round

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Match")
	int32 RoundsToWin = 2;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	float TimeRemaining = 120.f;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 RoundNumber = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 P1RoundWins = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	int32 P2RoundWins = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	bool bMatchOver = false;

	UPROPERTY(BlueprintReadOnly, Category = "Match")
	AHVNFighterCharacter* Winner = nullptr;

	UFUNCTION(BlueprintCallable, Category = "Match")
	void EndRound(AHVNFighterCharacter* RoundWinner);

	UFUNCTION(BlueprintCallable, Category = "Match")
	void EndMatch(AHVNFighterCharacter* MatchWinner);

	UFUNCTION()
	void EndRoundFromFighter();

	UFUNCTION(BlueprintPure, Category = "Match")
	FString GetWinnerName() const;

private:
	bool bTimerPaused = false;
	void ResetRound();
	void SpawnFighters();
};
