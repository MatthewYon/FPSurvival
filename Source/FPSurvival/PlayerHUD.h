// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUD.generated.h"

/**
 * 
 */
UCLASS()
class FPSURVIVAL_API UPlayerHUD : public UUserWidget
{
	GENERATED_BODY()


public:
	void ShowStats(int score, int wave);
	void ChangeText(FText newText);
	void ShowNextWave(FText newText);

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UTextBlock* GameStats;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UTextBlock* InteractText;

	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UTextBlock* NextWaveText;

};
