// Fill out your copyright notice in the Description page of Project Settings.

#include "FHGameState.h"
#include "Net/UnrealNetwork.h"
#include "FHScoreHud.h"
#include "Kismet/GameplayStatics.h"
#include "ShooterPlayerController.h"
#include "Base.h"
//#include "FLag.h"

AFHGameState::AFHGameState()
{
    //Armazena o ponteiro para o ShooterPlayerController
    PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (PC)
    {
        SPC = Cast<AShooterPlayerController>(PC);
        if (SPC)
        {
            if (SPC->GetPawn())
            {
                SC = Cast<AShooterCharacter>(SPC->GetPawn());
            }
            //UE_LOG(LogTemp, Error, TEXT("Não achou o ShooterPlayerController a partir do Game State"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Não achou o PlayerController a partir do Game State"));
    }

    //Armazena o ponteiro para a Bandeira
    TArray<AActor*> Found;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AFLag::StaticClass(), Found);
    if (Found.Num() > 0)
    {
        FlagActor = Cast<AFLag>(Found[0]);
    }


    StartGameState();
}

void AFHGameState::StartGameState()
{
    //Inicializa variáveis de placar
    RedTeamScore = 0;
    BlueTeamScore = 0;
    VictoryScore = 3;
    VictoryTeam = 2; //2 - Sem vencedor; 1 - Time Azul; 0 - Time Vermelho
}


void AFHGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFHGameState, RedTeamScore);
	DOREPLIFETIME(AFHGameState, BlueTeamScore);
	DOREPLIFETIME(AFHGameState, VictoryScore);
    DOREPLIFETIME(AFHGameState, VictoryTeam);
}

void AFHGameState::OnRep_UpdateScore()
{
    if (PC)
    {
        if (SPC && SPC->ScoreHud)
        {
            SPC->ScoreHud->UpdateScore(BlueTeamScore, RedTeamScore);
        }
    }
}

//Função que apresenta a mensagem de final de jogo
void AFHGameState::OnRep_EndGame()
{
    if (PC)
    {
        if (SPC && SPC->ScoreHud)
        {
            //Se VictoryTeam foi alterado para 2 significa que o jogo esta reinicializando 
            if (VictoryTeam == 2)
            {
                //StartGameState();
                SPC->ScoreHud->StartHud();
                
                //Liga as bases para o reinicio da partida
                TurnBases(true);
            }
            else //Caso contrário VictoryTeam mostra qual time venceu o jogo (Time Azul = 1 | Time Vermelho = 0)
            {
                //Converte o valor de VictoryTeam para boleano (Time Azul = 1 = True | Time Vermelho = 0 = False)
                SPC->ScoreHud->EndGame(!!VictoryTeam);
                
                //Desliga as bases no fim da partida
                TurnBases(false);
            }
        }
    }
}

//Função que habilita ou desabilita as bases para o recebimento das bandeiras
void AFHGameState::TurnBases(bool IsBaseOn)
{
    // Pega todos os atores da classe Base no mundo
    TArray<AActor*> FoundBases;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABase::StaticClass(), FoundBases);

    // Itera e habilita ou desabilita a base
    for (AActor* Actor : FoundBases)
    {
        ABase* Base = Cast<ABase>(Actor);
        if (Base)
        {
            Base->BaseOn(IsBaseOn);
        }
    }
}