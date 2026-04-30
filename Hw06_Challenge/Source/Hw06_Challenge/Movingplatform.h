#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Movingplatform.generated.h"

UCLASS()
class HW06_CHALLENGE_API AMovingplatform : public AActor
{
	GENERATED_BODY()

public:
	AMovingplatform();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	FVector MoveVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxRange;

private:
	FVector StartLocation;

	FTimerHandle DisappearTimerHandle;
	bool bIsActive = true;

	void TogglePlatform();
};