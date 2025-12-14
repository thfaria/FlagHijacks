// Fill out your copyright notice in the Description page of Project Settings.


#include "Base.h"
#include "ShooterCharacter.h"
#include "FHPlayerState.h"
#include "ShooterPlayerController.h"

// Sets default values
ABase::ABase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ABase::BeginPlay()
{
	Super::BeginPlay();

    //Mudando a cor da base de acordo com o time a qual ela pertence
    UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(GetDefaultSubobjectByName(TEXT("Wall")));
    if (Mesh)
    {
        // Cria uma instância dinâmica a partir do material já configurado na mesh
        UMaterialInstanceDynamic* DynMat = Mesh->CreateAndSetMaterialInstanceDynamic(0);
        
        if (DynMat)
        {
            FLinearColor Cor = IsBlueTeam ? FLinearColor::Blue : FLinearColor::Red;
            DynMat->SetVectorParameterValue("Base Color", Cor);
        }
    }
}

// Called every frame
void ABase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//Função chamada quando o Player chega a base
void ABase::ReachedBase(AActor* Deliver)
{
    //Verifica se tem um entregador e se a base esta recebendo entregas
    if (Deliver && IsBaseOn)
    {
        AShooterCharacter* Player = Cast<AShooterCharacter>(Deliver);
        if (Player)
        {
            //Puxa o PlayerController a partir do PlayerCharacter
            AShooterPlayerController* PC = Cast<AShooterPlayerController>(Player->GetController());
            if (PC)
            {
                //Puxa o PlayerStatus a partir do PlayerController
                auto* PS = Cast<AFHPlayerState>(PC->PlayerState);
                if (PS)
                {
                    //Verifica se o jogador possui a bandeira e se esta na base correta
                    if ((Player->FlagCarried) && (PS->GetIsBlueTeam() == IsBlueTeam))
                    {
                        //Chama a função Servidor no Player que vai chamar a função servidor na bandeira para processar a entrega
                        Player->ServerDeliveFlag(Player->FlagCarried, IsBlueTeam);
                        
                        //Limpa a referencia da bandeira no player do lado do cliente 
                        Player->ClientCleanFlagCarried();
                    }
                }
            }
        }
    }
}

//Função que troca o status da Base
void ABase::BaseOn(bool IsGameOn)
{
    IsBaseOn = IsGameOn;
}
