// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ShooterGameMode.generated.h"

class UShooterUI;

/**
 *  Simple GameMode for a first person shooter game
 *  Manages game UI
 *  Keeps track of team scores
 */
UCLASS(abstract)
class FPSURVIVAL_API AShooterGameMode : public AGameModeBase
{
	GENERATED_BODY()

private:
	class UNavigationSystemV1* NavArea;
	FVector RandomLocation;

	UPROPERTY(EditDefaultsOnly, Category = "Spawn")
	TSubclassOf<class AEnemy> Enemy;

	FTimerHandle SpawnerTH;

	int EnemiesAmount;
	int EnemiesMax;

	int EnemiesToSpawn;
	int EnemiesAlive;

	int SpawnDelay;
	int SpawnRate;

	int WaveNumber;

	int score;
	
protected:

	/** Type of UI widget to spawn */
	UPROPERTY(EditAnywhere, Category="Shooter")
	TSubclassOf<UShooterUI> ShooterUIClass;

	/** Pointer to the UI widget */
	TObjectPtr<UShooterUI> ShooterUI;

	/** Map of scores by team ID */
	TMap<uint8, int32> TeamScores;

protected:

	

public:

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	UFUNCTION()
	void SpawnEnemy();

	UFUNCTION()
	void EnemyDied();

	UFUNCTION()
	void StartWave();

	UFUNCTION()
	void KillEnemies();

	void ModifyScore(int points);

	int GetScore();

	class AFPSurvivalCharacter* PlayerREF;
	
};
