#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Movingplatform.h" // 헤더 포함
#include "PlatformSpawner.generated.h"

UCLASS()
class HW06_CHALLENGE_API APlatformSpawner : public AActor
{
	GENERATED_BODY()

public:
	APlatformSpawner();

protected:
	virtual void BeginPlay() override;

public:
	// 소환할 클래스 (BP_Movingplatform 선택용)
	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AMovingplatform> PlatformClass;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 SpawnCount = 5;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnRange = 1000.f;
};