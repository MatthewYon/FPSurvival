// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_Shooter/ShooterGameMode.h"
#include "ShooterUI.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "NavigationSystem.h"
#include "Enemy.h"
#include "ShooterCharacter.h"
#include "PlayerHUD.h"
#include "EngineUtils.h"

void AShooterGameMode::BeginPlay()
{
	Super::BeginPlay();

	NavArea = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this);

	PlayerREF = Cast<AFPSurvivalCharacter>(GetWorld()->GetFirstPlayerController()->GetCharacter());

	
	
	SpawnDelay = 5;
	SpawnRate = 1;
	EnemiesAmount = 5;
	EnemiesMax = 30;
	WaveNumber = 0;

	score = 100;
	

	
	// create the UI
	//ShooterUI = CreateWidget<UShooterUI>(UGameplayStatics::GetPlayerController(GetWorld(), 0), ShooterUIClass);
	//ShooterUI->AddToViewport(0);
}


void AShooterGameMode::SpawnEnemy()
{
	if (NavArea)
	{
		if (EnemiesAlive >= EnemiesMax)
		{
			GetWorld()->GetTimerManager().ClearTimer(SpawnerTH);
		}
		else
		{
			if(EnemiesToSpawn > 0)
			{
				NavArea->K2_GetRandomLocationInNavigableRadius(GetWorld(), FVector::Zero(), RandomLocation, 3000.0f);
				FRotator Rotation(0.0f,0.0f, 0.0f);

				GetWorld()->SpawnActor<AEnemy>(Enemy, RandomLocation, Rotation);

				EnemiesAlive++;
				EnemiesToSpawn--;
			}
			else if (EnemiesAlive <= 0)
			{
				StartWave();
			}
			else
			{
				GetWorld()->GetTimerManager().ClearTimer(SpawnerTH);
			}
		}
	}
}

void AShooterGameMode::EnemyDied()
{
	EnemiesAlive--;
	if (!GetWorld()->GetTimerManager().IsTimerActive(SpawnerTH))
	{
		GetWorld()->GetTimerManager().SetTimer(SpawnerTH, this, &AShooterGameMode::SpawnEnemy, SpawnRate, true);
	}
}

void AShooterGameMode::StartWave()
{
	if (PlayerREF != nullptr)
	{
		if (PlayerREF->PlayerHUD != nullptr)
		{
			PlayerREF->PlayerHUD->ShowNextWave(FText::FromString(" Next wave incoming..."));
		}
	}
	EnemiesToSpawn = EnemiesAmount;
	WaveNumber++;

	EnemiesAmount += int(roundf(EnemiesAmount * 0.5));
	GetWorld()->GetTimerManager().SetTimer(SpawnerTH, this, &AShooterGameMode::SpawnEnemy, SpawnRate, true, SpawnDelay);
	if (PlayerREF != nullptr)
	{
		if (PlayerREF->PlayerHUD != nullptr)
		{
			PlayerREF->PlayerHUD->ShowNextWave(FText::FromString(" "));
		}
	}
}

void AShooterGameMode::KillEnemies()
{
	for (TActorIterator<AEnemy> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		ActorItr->EnemyDead();
		ModifyScore(400);
	}
}

void AShooterGameMode::ModifyScore(int points)
{
	score += points;
	PlayerREF->PlayerHUD->ShowStats(score, WaveNumber);
}

int AShooterGameMode::GetScore()
{
	return score;
}
