// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerHUD.h"
#include "Components/TextBlock.h"
#include "EnvironmentQuery/EnvQueryTypes.h"

void UPlayerHUD::ShowStats(int score, int wave)
{
	if (GameStats)
	{
		FString HUDText = "Score: ";
		HUDText.AppendInt(score);
		HUDText.Append("\nWave: ");
		HUDText.AppendInt(wave);

		GameStats->SetText(FText::FromString(HUDText));
	}
}

void UPlayerHUD::ChangeText(FText newText)
{
	InteractText->SetText(newText);
}

void UPlayerHUD::ShowNextWave(FText newText)
{
	NextWaveText->SetText(newText);
}
