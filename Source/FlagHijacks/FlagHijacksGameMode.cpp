// Copyright Epic Games, Inc. All Rights Reserved.

#include "FlagHijacksGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerStart.h"
#include "FHPlayerState.h"
#include "FHGameState.h"


AFlagHijacksGameMode::AFlagHijacksGameMode()
{
	// stub
}

//#04
//Função que vai definir o time dos jogadores a medida que estes forem entrando no jogo.
AActor* AFlagHijacksGameMode::FindPlayerStart_Implementation(AController* Player, const FString& IncomingName)
{
    //Puxa o PlayerStatus a parti do PlayerController
    auto* PS = Cast<AFHPlayerState>(Player->PlayerState);
    if (PS)
    {
        //Se o PlayerStatus do jogador não foi inicializado
        if (! PS->GetIsInitialized())
        {
            //Conta os jogadores no jogo
            PlayerCounter++;

            //Recebe o time de acordo com a ordem de entrada
            //Azul se PlayerCounter for impar, Vermelho se for par
            bool bAssignToBlueTeam = (PlayerCounter % 2 == 1);
            PS->SetIsBlueTeam(bAssignToBlueTeam);

            //Marca o PlayerStatus como inicializado
            PS->SetIsInitialized(true);
        }
    }

    return Super::FindPlayerStart_Implementation(Player, IncomingName);
}

//#06
//Função que determina o SpawnPoint do jogador com base no time ao qual ele pertence
//Essa função não é chamada no Respawn do Player pois o SpawnPoint, definido aqui, fica registrado no jogador e é retornado através da função ShouldSpawnAtStartSpot (#05) (chamada pela função #04)
AActor* AFlagHijacksGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    // Puxa o PlayerStatus a parti do PlayerController
    auto* PS = Cast<AFHPlayerState>(Player->PlayerState);
    if (PS)
    {
        //Pega todos os PlayerStarts da cena
        TArray<AActor*> PlayerStarts;
        UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);

        //Define a tag do PlayerStart com base no time do jogador
        FName DesiredTag = PS->GetIsBlueTeam() ? FName("BLUE") : FName("RED");

        //Faz a busca entre os PlayerStarts pela tag definida
        for (AActor* Start : PlayerStarts)
        {
            APlayerStart* PSActor = Cast<APlayerStart>(Start);
            if (PSActor && PSActor->PlayerStartTag == DesiredTag)
            {
                //Retorna o SpawnPoint encontrado
                return PSActor; 
            }
        }
    }

    // Se não encontrar nada, chama a função padrão para a definição do SpawnPoint
    return Super::ChoosePlayerStart_Implementation(Player);
}

//Função responsável por incrementar o placar 
void AFlagHijacksGameMode::AddScore(bool bIsBlueTeam)
{
    //Busca o GameStatus 
    AFHGameState* GS = GetGameState<AFHGameState>();
    if (GS)
    {
        //Soma +1 ao score do time no GameStatus
        if (bIsBlueTeam)
        {
            GS->BlueTeamScore++;
        }
        else
        {
            GS->RedTeamScore++;
        }

        //Verifica se um dos dois times atingiu o VictoryScore (decretando o final do jogo).
        if ((GS->BlueTeamScore == GS->VictoryScore) || (GS->RedTeamScore == GS->VictoryScore))
        {
            EndGame(bIsBlueTeam);
        }
    }
}

//Função que verifica o final da partida
void AFlagHijacksGameMode::EndGame(bool bIsBlueTeamWin)
{
    //Atualiza o controlador de Time Vencedor no Game Status (VictoryTeam), o que dispara as coisas também para o HUD
    AFHGameState* GS = GetGameState<AFHGameState>();
    if (GS)
    {
        GS->VictoryTeam = bIsBlueTeamWin; //Converte diretamewnte o valor booleano para int32 no Game Status
    }
}


//Função que Reinicializa a partida do lado servidor
void AFlagHijacksGameMode::RestartGame()
{
    //Busca o GameStatus 
    AFHGameState* GS = GetGameState<AFHGameState>();
    if (GS)
    {
        //Infomra ao Game Status que nenhum time é vencedor (VictoryTeam = 2). Isso reinicializa as variáveis no GS e também o HUD
        GS->VictoryTeam = 2;
        GS->BlueTeamScore = 0;
        GS->RedTeamScore = 0;
    }
    

    // Itera sobre todos os PlayerControllers da partida
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        if (PC)
        {
            // Pega o Pawn possuído pelo PlayerController
            AShooterCharacter* Char = Cast<AShooterCharacter>(PC->GetPawn());
            if (Char)
            {
                // Chama a função de morte do servidor
                Char->ServerSideDeath();
            }
        }
    }


}