#include "HVNFighterCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

AHVNFighterCharacter::AHVNFighterCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
	HeadMesh->SetupAttachment(GetCapsuleComponent());
	HeadMesh->SetRelativeLocation(FVector(0.f, 0.f, 140.f));
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	AttackHitbox = CreateDefaultSubobject<USphereComponent>(TEXT("AttackHitbox"));
	AttackHitbox->SetupAttachment(GetCapsuleComponent());
	AttackHitbox->SetSphereRadius(AttackRange);
	AttackHitbox->SetRelativeLocation(FVector(70.f, 0.f, 0.f));
	AttackHitbox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	AttackHitbox->SetCollisionResponseToAllChannels(ECR_Ignore);
	AttackHitbox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	AttackHitbox->SetGenerateOverlapEvents(true);
	AttackHitbox->OnComponentBeginOverlap.AddDynamic(this, &AHVNFighterCharacter::OnAttackOverlapBegin);

	// Bengali dialogue lines (subtitle text on HUD; voice added later)
	if (bIsPlayerOne)
	{
		IntroLine = TEXT("এই নান্নুয়া, আয় মাঠে!");
		WinLine = TEXT("দেখো, একদম ছাড় নাই! আমি হেমায়েত জিতলাম!");
		LoseLine = TEXT("এই নান্নুয়া, এবার তুমি জিতেছ...");
	}
	else
	{
		IntroLine = TEXT("আগে ধরতে পারলে ধর!");
		WinLine = TEXT("আজ তোকে হারালাম!");
		LoseLine = TEXT("এত সহজে হারব না!");
	}
}

void AHVNFighterCharacter::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	PlayDialogue(IntroLine);
}

void AHVNFighterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Keep characters facing each other
	if (FighterState != EHVNFighterState::Hit && FighterState != EHVNFighterState::KnockedDown
		&& FighterState != EHVNFighterState::Stunned && FighterState != EHVNFighterState::Defeat)
	{
		FaceOpponent();
	}
}

void AHVNFighterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	const FString P = bIsPlayerOne ? TEXT("") : TEXT("P2");
	PlayerInputComponent->BindAction(FName(*FString::Printf(TEXT("Jump%s"), *P)), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(FName(*FString::Printf(TEXT("Punch%s"), *P)), IE_Pressed, this, &AHVNFighterCharacter::DoPunch);
	PlayerInputComponent->BindAction(FName(*FString::Printf(TEXT("Kick%s"), *P)), IE_Pressed, this, &AHVNFighterCharacter::DoKick);
	PlayerInputComponent->BindAction(FName(*FString::Printf(TEXT("Special%s"), *P)), IE_Pressed, this, &AHVNFighterCharacter::DoSpecial);
	PlayerInputComponent->BindAction(FName(*FString::Printf(TEXT("Block%s"), *P)), IE_Pressed, this, &AHVNFighterCharacter::SetBlocking, true);
	PlayerInputComponent->BindAction(FName(*FString::Printf(TEXT("Block%s"), *P)), IE_Released, this, &AHVNFighterCharacter::SetBlocking, false);
	PlayerInputComponent->BindAxis(FName(*FString::Printf(TEXT("MoveForward%s"), *P)), this, &AHVNFighterCharacter::MoveForward);
	PlayerInputComponent->BindAxis(FName(*FString::Printf(TEXT("MoveRight%s"), *P)), this, &AHVNFighterCharacter::MoveRight);
}

// ---------- Movement ----------
void AHVNFighterCharacter::MoveForward(float Value)
{
	if (IsIncapacitated()) return;
	AddMovementInput(GetActorForwardVector(), Value);
}

void AHVNFighterCharacter::MoveRight(float Value)
{
	if (IsIncapacitated()) return;
	AddMovementInput(GetActorRightVector(), Value);
}

bool AHVNFighterCharacter::IsIncapacitated() const
{
	return FighterState == EHVNFighterState::Hit
		|| FighterState == EHVNFighterState::KnockedDown
		|| FighterState == EHVNFighterState::Stunned
		|| FighterState == EHVNFighterState::Defeat
		|| FighterState == EHVNFighterState::VictoryDance;
}

// ---------- Combat ----------
void AHVNFighterCharacter::DoPunch()
{
	if (CanAttack()) StartAttack(EHVNAttackType::Punch, 0.55f);
}

void AHVNFighterCharacter::DoKick()
{
	if (CanAttack()) StartAttack(EHVNAttackType::Kick, 0.7f);
}

void AHVNFighterCharacter::DoSpecial()
{
	if (CanAttack()) StartAttack(EHVNAttackType::Special, 0.9f);
}

bool AHVNFighterCharacter::CanAttack() const
{
	if (IsIncapacitated()) return false;
	if (FighterState == EHVNFighterState::Jump) return false;
	return FighterState == EHVNFighterState::Idle
		|| FighterState == EHVNFighterState::Walk
		|| FighterState == EHVNFighterState::Block;
}

void AHVNFighterCharacter::StartAttack(EHVNAttackType Type, float Duration)
{
	FaceOpponent();
	ActiveAttackType = Type;
	ActiveAttackDamage = Type == EHVNAttackType::Punch ? PunchDamage
		: Type == EHVNAttackType::Kick ? KickDamage : SpecialDamage;

	EHVNFighterState NewState = Type == EHVNAttackType::Punch ? EHVNFighterState::Punch
		: Type == EHVNAttackType::Kick ? EHVNFighterState::Kick : EHVNFighterState::Special;
	SetState(NewState);

	// Hitbox becomes live 0.15s in, attack ends after Duration
	FTimerHandle Tmp;
	GetWorldTimerManager().SetTimer(Tmp, [this]() { ActiveAttackEndTime = GetWorld()->GetTimeSeconds() + 0.15f; },
		0.15f, false);
	GetWorldTimerManager().SetTimer(StateTimerHandle, [this]() { ResetToIdle(); }, Duration, false);
}

void AHVNFighterCharacter::SetBlocking(bool bBlock)
{
	if (IsIncapacitated()) return;
	bIsBlocking = bBlock;
	if (bBlock && (FighterState == EHVNFighterState::Idle || FighterState == EHVNFighterState::Walk))
		SetState(EHVNFighterState::Block);
	else if (!bBlock && FighterState == EHVNFighterState::Block)
		ResetToIdle();
}

void AHVNFighterCharacter::ReceiveAttackHit(AHVNFighterCharacter* Attacker, float Damage, EHVNAttackType AttackType)
{
	if (IsIncapacitated()) return;
	TakeDamage(Damage, Attacker, AttackType);
}

void AHVNFighterCharacter::TakeDamage(float Damage, AActor* Instigator, EHVNAttackType AttackType)
{
	float FinalDamage = Damage;
	if (bIsBlocking && FighterState == EHVNFighterState::Block)
		FinalDamage *= 0.2f; // blocked hits do 20% damage

	CurrentHealth = FMath::Max(0.f, CurrentHealth - FinalDamage);
	OnHealthChanged.Broadcast(CurrentHealth, Cast<AActor>(Instigator));

	if (HitSound) UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());

	if (CurrentHealth <= 0.f)
	{
		SetState(EHVNFighterState::Defeat);
		OnFighterDown.Broadcast();
		return;
	}

	// Hit reaction: special attacks knock down, others stagger
	if (AttackType == EHVNAttackType::Special)
	{
		SetState(EHVNFighterState::KnockedDown);
		GetCharacterMovement()->AddImpulse(GetActorForwardVector() * -600.f, true);
		GetWorldTimerManager().SetTimer(StateTimerHandle, [this]()
		{
			SetState(EHVNFighterState::GetUp);
			GetWorldTimerManager().SetTimer(StateTimerHandle, [this]() { ResetToIdle(); }, 0.5f, false);
		}, 1.0f, false);
	}
	else
	{
		SetState(EHVNFighterState::Hit);
		GetWorldTimerManager().SetTimer(StateTimerHandle, [this]() { ResetToIdle(); }, 0.35f, false);
	}
}

void AHVNFighterCharacter::OnAttackOverlapBegin(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// Only count hits while hitbox is live
	if (GetWorld()->GetTimeSeconds() > ActiveAttackEndTime) return;

	AHVNFighterCharacter* Other = Cast<AHVNFighterCharacter>(OtherActor);
	if (!Other || Other == this || Other->IsIncapacitated()) return;

	Other->ReceiveAttackHit(this, ActiveAttackDamage, ActiveAttackType);
}

bool AHVNFighterCharacter::IsAttackActive() const
{
	return GetWorld() && GetWorld()->GetTimeSeconds() <= ActiveAttackEndTime
		&& ActiveAttackType != EHVNAttackType::None;
}

void AHVNFighterCharacter::PlayVictory()
{
	bIsBlocking = false;
	SetState(EHVNFighterState::VictoryDance);
	PlayDialogue(bIsPlayerOne ? TEXT("হেমায়েত বিজয়ী!") : TEXT("নান্নুয়া বিজয়ী!"));
}

void AHVNFighterCharacter::PlayDialogue(const FString& Line)
{
	// TODO: play voice + show subtitle on HUD
	UE_LOG(LogTemp, Log, TEXT("[%s] %s"), *FighterName.ToString(), *Line);
}

// ---------- Helpers ----------
void AHVNFighterCharacter::SetState(EHVNFighterState NewState)
{
	FighterState = NewState;
	if (NewState == EHVNFighterState::Defeat || NewState == EHVNFighterState::VictoryDance)
		GetCharacterMovement()->DisableMovement();
}

void AHVNFighterCharacter::ResetToIdle()
{
	ActiveAttackType = EHVNAttackType::None;
	ActiveAttackDamage = 0.f;
	SetState(bIsBlocking ? EHVNFighterState::Block : EHVNFighterState::Idle);
}

void AHVNFighterCharacter::FaceOpponent()
{
	AHVNFighterCharacter* Opp = GetOpponent();
	if (!Opp) return;
	FVector Dir = Opp->GetActorLocation() - GetActorLocation();
	Dir.Z = 0.f;
	if (Dir.SizeSquared() > 1.f)
		SetActorRotation(Dir.Rotation());
}

AHVNFighterCharacter* AHVNFighterCharacter::GetOpponent() const
{
	UWorld* World = GetWorld();
	if (!World) return nullptr;
	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		APawn* Pawn = It->Get()->GetPawn();
		if (Pawn && Pawn != this)
			if (AHVNFighterCharacter* F = Cast<AHVNFighterCharacter>(Pawn))
				return F;
	}
	return nullptr;
}
