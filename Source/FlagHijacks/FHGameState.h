// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ShooterPlayerController.h"
#include "ShooterCharacter.h"
#include "FLag.h"
#include "FHGameState.generated.h"

/**
 * 
 */
UCLASS()
class FLAGHIJACKS_API AFHGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
    AFHGameState();

    UPROPERTY(ReplicatedUsing = OnRep_UpdateScore, BlueprintReadOnly, Category = "Score")
    int32 RedTeamScore;

    UPROPERTY(ReplicatedUsing = OnRep_UpdateScore, BlueprintReadOnly, Category = "Score")
    int32 BlueTeamScore;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
    int32 VictoryScore;

    UPROPERTY(ReplicatedUsing = OnRep_EndGame, BlueprintReadOnly, Category = "Score")
    int32 VictoryTeam;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    //Função que apresenta a mensagem de final de jogo
    void EndGame(bool IsBlueTeam);

    //Variável do PlayerControler
    APlayerController* PC;

    //Variável do ShooterPlayerControler
    AShooterPlayerController* SPC;

    //Variável do ShooterCharacter
    AShooterCharacter* SC;

protected:
    UFUNCTION()
    void OnRep_UpdateScore();

    UFUNCTION()
    void OnRep_EndGame();

    void StartGameState();

    //Função que habilita ou desabilita as bases para o recebimento das bandeiras
    void TurnBases(bool IsBaseOn);

    // ponteiro cached para a bandeira
    UPROPERTY()
    AFLag* FlagActor;
};

