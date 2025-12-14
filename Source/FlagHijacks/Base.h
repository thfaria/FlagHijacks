// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Base.generated.h"

UCLASS()
class FLAGHIJACKS_API ABase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Função chamada quando o Player chega a base
	UFUNCTION(BlueprintCallable, Category = "Base")
	void ReachedBase(AActor* Deliver);

	// Diz a qual time a base pertence (True = Azul, False = Vermelho)
	UPROPERTY(EditAnywhere, Category = "Base")
	bool IsBlueTeam = true;

	// Diz se a base esta "funcionando" para entrega de bandeiras ou não (desabilitada ao final da partida)
	UPROPERTY(EditAnywhere, Category = "Base")
	bool IsBaseOn = true;

	//Função que troca o status da Base
	UFUNCTION(BlueprintCallable, Category = "Base")
	void BaseOn(bool IsGameOn);
};
