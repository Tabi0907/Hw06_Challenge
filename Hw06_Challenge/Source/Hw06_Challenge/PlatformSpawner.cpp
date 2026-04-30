#include "PlatformSpawner.h" // 본인 헤더가 1순위 (에러 방지 핵심!)
#include "Movingplatform.h"   // 타 클래스 헤더는 그 다음

APlatformSpawner::APlatformSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void APlatformSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (!PlatformClass) return;

	for (int32 i = 0; i < SpawnCount; i++)
	{
		// 랜덤 위치 계산 (도전 과제 2-1)
		FVector RandomLocation = GetActorLocation() + FVector(
			FMath::RandRange(-SpawnRange, SpawnRange),
			FMath::RandRange(-SpawnRange, SpawnRange),
			FMath::RandRange(0.f, 300.f)
		);

		// 동적 스폰 실행 (도전 과제 2-2)
		AMovingplatform* NewPlatform = GetWorld()->SpawnActor<AMovingplatform>(PlatformClass, RandomLocation, FRotator::ZeroRotator);

		if (NewPlatform)
		{
			// 랜덤 속성 부여 (도전 과제 2-3)
			float RandomSpeed = FMath::RandRange(100.f, 500.f);
			NewPlatform->MoveVelocity = FVector(RandomSpeed, 0.f, 0.f);
			NewPlatform->MaxRange = FMath::RandRange(300.f, 800.f);
		}
	}
}