// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FLag.generated.h"

UCLASS()
class FLAGHIJACKS_API AFLag : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFLag();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnRep_FlagHolder();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


	//Função chamada quando o Player toca a bandeira
	UFUNCTION(BlueprintCallable, Category = "Flag")
	void TouchTheFlag(AActor* Holder);

	//Função que altera a FlagHolder
	void HandleCatchTheFlag(AActor* Holder);
	
	//Função que faz o Player (CLiente) pegar a bandeira
	void ClientCatchTheFlag(AActor* Holder);


	//Função que limpa a FlagHolder
	void HandleDropTheFlag();

	//Função que faz o Player (Cliente) derrubar a bandeira
	void ClientDropTheFlag();


	//Função que marca que a bandeira foi entregue
	void HandleDelivededTheFlag(bool IsBlueTeam);

	//Função do lado cliente que volta com a bandeira para o centro do mapa
	void ClientResetTheFlag();

	//Função que troca a cor da bandeira dependendo do time que a estiver segurando
	void ChangeFlagColor(FLinearColor Color);

private:
	//Referencia para o Player que carrega a bandeira
	UPROPERTY(ReplicatedUsing = OnRep_FlagHolder)
	AActor* FlagHolder;

	//Variável que guarda o local inicial da bandeira na fase
	UPROPERTY(Replicated)
	FVector FlagInitialLocation;

	//Variável que indica se a bandeira esta em jogo ou no ponto inicial da fase
	UPROPERTY(Replicated)
	bool FlagInGame;

	//Variável que registra a cor da bandeira dependendo de quem esta com ela 
	UPROPERTY(Replicated)
	FLinearColor FlagColor;
};
