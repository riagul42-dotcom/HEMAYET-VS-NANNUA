#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HVNFighterTypes.h"
#include "HVNFighterCharacter.generated.h"

class UCameraComponent;
class UStaticMeshComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHVNOnHealthChanged, float, NewHealth, AActor*, DamagedBy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHVNOnFighterDown);

UCLASS()
class HEMAYETVSNANNUA_API AHVNFighterCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHVNFighterCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// --- Identity ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fighter")
	FName FighterName; // "Hemayet" or "Nannua"

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fighter")
	bool bIsPlayerOne = true;

	// --- Stats ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth = 100.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float CurrentHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float WalkSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float DashSpeed = 900.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float PunchDamage = 6.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float KickDamage = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float SpecialDamage = 18.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackRange = 120.f;

	// --- State ---
	UPROPERTY(BlueprintReadOnly, Category = "State")
	EHVNFighterState FighterState = EHVNFighterState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsBlocking = false;

	// --- Events ---
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FHVNOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FHVNOnFighterDown OnFighterDown;

	// --- Combat API ---
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DoPunch();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DoKick();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DoSpecial();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetBlocking(bool bBlock);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void TakeDamage(float Damage, AActor* Instigator, EHVNAttackType AttackType);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsAttackActive() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PlayDialogue(const FString& Line);

	// Called by attacker's hit detection overlap
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ReceiveAttackHit(AHVNFighterCharacter* Attacker, float Damage, EHVNAttackType AttackType);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PlayVictory();

	// Touch-control entry points (also usable from Blueprint)
	UFUNCTION(BlueprintCallable, Category = "Input")
	void MoveForward(float Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void MoveRight(float Value);

protected:
	virtual void BeginPlay() override;

	bool IsIncapacitated() const;
	bool CanAttack() const;
	void StartAttack(EHVNAttackType Type, float Duration);

	UFUNCTION()
	void OnAttackOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	void SetState(EHVNFighterState NewState);
	void FaceOpponent();
	AHVNFighterCharacter* GetOpponent() const;
	void ResetToIdle();

	// Timers
	FTimerHandle StateTimerHandle;
	FTimerHandle HitStopHandle;

	// Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* BodyMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* HeadMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	USphereComponent* AttackHitbox;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* DialogueSound;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* HitSound;

	float AttackActiveEndTime = 0.f;
	EHVNAttackType ActiveAttackType = EHVNAttackType::None;
	float ActiveAttackDamage = 0.f;

	FString IntroLine;
	FString WinLine;
	FString LoseLine;
};
