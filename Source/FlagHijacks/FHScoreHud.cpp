// Fill out your copyright notice in the Description page of Project Settings.


#include "FHScoreHud.h"
#include "Components/TextBlock.h"
#include "Components/HorizontalBox.h"
#include "ShooterPlayerController.h"

void UFHScoreHud::NativeConstruct()
{
    Super::NativeConstruct();

    StartHud();
}

void UFHScoreHud::StartHud()
{
    // Inicializa com valores padrão
    if (BlueScoreText)
    {
        BlueScoreText->SetText(FText::FromString(TEXT("0")));
    }

    if (RedScoreText)
    {
        RedScoreText->SetText(FText::FromString(TEXT("0")));
    }

    if (BlueTeamWin)
    {
        BlueTeamWin->SetVisibility(ESlateVisibility::Hidden);
    }

    if (RedTeamWin)
    {
        RedTeamWin->SetVisibility(ESlateVisibility::Hidden);
    }
    
    if (RestartButton)
    {
        RestartButton->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UFHScoreHud::UpdateScore(int32 BlueScore, int32 RedScore)
{
    if (BlueScoreText)
    {
        BlueScoreText->SetText(FText::AsNumber(BlueScore));
    }

    if (RedScoreText)
    {
        RedScoreText->SetText(FText::AsNumber(RedScore));
    }
}

void UFHScoreHud::EndGame(bool IsBlueTeam)
{
    if (IsBlueTeam)
    {
        BlueTeamWin->SetVisibility(ESlateVisibility::Visible);
    }
    else
    {
        RedTeamWin->SetVisibility(ESlateVisibility::Visible);
    }

    RestartButton->SetVisibility(ESlateVisibility::Visible);
}

//Função chamada pelo Botão do HUD para Reinício da partida
void UFHScoreHud::RestartGame()
{
    //Pega o PlayerController
    if (APlayerController* PC = GetOwningPlayer())
    {
        //E então o ShooterPlayerController
        AShooterPlayerController* SPC = Cast<AShooterPlayerController>(PC);
        if (SPC)
        {
            SPC->ServerRestartGame();
        }
    }
}