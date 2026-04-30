#include "Movingplatform.h"

AMovingplatform::AMovingplatform()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	MoveVelocity = FVector(200.f, 0.f, 0.f);
	MaxRange = 500.f;
}

void AMovingplatform::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();

	// 2초마다 토글 함수 반복 호출 (도전 과제 1)
	GetWorld()->GetTimerManager().SetTimer(DisappearTimerHandle, this, &AMovingplatform::TogglePlatform, 2.0f, true);
}

void AMovingplatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 왕복 이동 로직
	FVector CurrentLocation = GetActorLocation();
	CurrentLocation += (MoveVelocity * DeltaTime);
	SetActorLocation(CurrentLocation);

	float DistanceMoved = FVector::Dist(StartLocation, CurrentLocation);
	if (DistanceMoved >= MaxRange)
	{
		FVector MoveDirection = MoveVelocity.GetSafeNormal();
		StartLocation = StartLocation + (MoveDirection * MaxRange);
		SetActorLocation(StartLocation);
		MoveVelocity = -MoveVelocity;
	}
}

void AMovingplatform::TogglePlatform()
{
	bIsActive = !bIsActive;
	SetActorHiddenInGame(!bIsActive);
	SetActorEnableCollision(bIsActive);
}