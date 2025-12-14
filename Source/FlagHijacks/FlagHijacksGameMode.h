// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FlagHijacksGameMode.generated.h"

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class AFlagHijacksGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFlagHijacksGameMode();

	//#01
	//virtual void PostLogin(APlayerController* NewPlayer) override;

	//#02
	//virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)  override;

	//#03
	//virtual void RestartPlayer(AController* NewPlayer) override;

	//#04
	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName) override;

	//#05
	//virtual bool ShouldSpawnAtStartSpot(AController* Player) override;

	//#06
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	//#07
	//virtual void RestartPlayerAtPlayerStart(AController* NewPlayer, AActor* StartSpot) override;

	//#08
	//virtual void FinishRestartPlayer(AController* NewPlayer, const FRotator& StartRotation) override;

	//Função que soma ponto no placar a partir da entrega da bandeira
	void AddScore(bool bIsBlueTeam);

	//Função que verifica o final da partida
	void EndGame(bool bIsBlueTeamWin);

	//Função que Reinicializa a partida
	void RestartGame();


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = GameMode)
	int32 PlayerCounter = 0;
};




