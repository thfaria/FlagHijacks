// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FHScoreHud.generated.h"

/**
 * 
 */
UCLASS()
class FLAGHIJACKS_API UFHScoreHud : public UUserWidget
{
	GENERATED_BODY()
	
public:
    // Função para atualizar placar
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateScore(int32 BlueScore, int32 RedScore);

    //Função que mostra quem venceu
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void EndGame(bool IsBlueTeam);

    //Função chamada pelo Botão do HUD para Reinício da partida
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void RestartGame();

    //Função que inicializa o HUD
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void StartHud();

protected:
    virtual void NativeConstruct() override;

    // Referências ligadas ao WBP_GameHud
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* BlueScoreText;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* RedScoreText;

    UPROPERTY(meta = (BindWidget))
    class UHorizontalBox* BlueTeamWin;

    UPROPERTY(meta = (BindWidget))
    class UHorizontalBox* RedTeamWin;

    UPROPERTY(meta = (BindWidget))
    class UHorizontalBox* RestartButton;
};