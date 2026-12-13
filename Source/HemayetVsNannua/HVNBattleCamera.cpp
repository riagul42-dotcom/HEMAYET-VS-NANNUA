#include "HVNBattleCamera.h"
#include "HVNFighterCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/SceneComponent.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

AHVNBattleCamera::AHVNBattleCamera()
{
	PrimaryActorTick.bCanEverTick = true;

	Pivot = CreateDefaultSubobject<USceneComponent>(TEXT("Pivot"));
	RootComponent = Pivot;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Pivot);
	Camera->SetRelativeLocation(FVector(0.f, 0.f, CameraHeight));
}

void AHVNBattleCamera::BeginPlay()
{
	Super::BeginPlay();
	// Make this the view target for all local player controllers
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		It->Get()->SetViewTarget(this);
	}
}

void AHVNBattleCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AHVNFighterCharacter* P1 = FindFighter(true);
	AHVNFighterCharacter* P2 = FindFighter(false);
	if (!P1 || !P2) return;

	// Midpoint between fighters
	FVector Mid = (P1->GetActorLocation() + P2->GetActorLocation()) * 0.5f;

	// Separation drives zoom
	float Sep = FVector::Dist2D(P1->GetActorLocation(), P2->GetActorLocation());
	float Dist = FMath::Clamp(MinDistance + Sep * DistancePerSeparation, MinDistance, MaxDistance);

	// Camera looks from "south" (behind arena, +Y side looking -Y toward fighters)
	FVector DesiredCamPos = Mid + FVector(0.f, BackOffset, CameraHeight + Sep * 0.15f);
	FRotator DesiredRot = (Mid - DesiredCamPos).Rotation();

	// Smooth follow
	FVector NewPos = FMath::VInterpTo(GetActorLocation(), DesiredCamPos, DeltaTime, FollowSpeed);
	FRotator NewRot = FMath::RInterpTo(GetActorRotation(), DesiredRot, DeltaTime, FollowSpeed);

	SetActorLocationAndRotation(NewPos, NewRot);
}

AHVNFighterCharacter* AHVNBattleCamera::FindFighter(bool bPlayerOne) const
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AHVNFighterCharacter* F = Cast<AHVNFighterCharacter>(It->Get()->GetPawn());
		if (F && F->bIsPlayerOne == bPlayerOne) return F;
	}
	return nullptr;
}
