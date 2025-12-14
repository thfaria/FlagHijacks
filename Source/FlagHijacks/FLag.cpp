// Fill out your copyright notice in the Description page of Project Settings.


#include "FLag.h"
#include "ShooterCharacter.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/Character.h"
#include "FlagHijacksGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "FHPlayerState.h"
#include "ShooterPlayerController.h"
#include "FHGameState.h"


void AFLag::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AFLag, FlagHolder);
    DOREPLIFETIME(AFLag, FlagInitialLocation);
    DOREPLIFETIME(AFLag, FlagInGame);
    DOREPLIFETIME(AFLag, FlagColor);
}

// Sets default values
AFLag::AFLag()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = false;

    //Referência para o Ator que carrega a bandeira
    FlagHolder = nullptr;

    //Marca que a bandeira esta no centro da fase 
    FlagInGame = false;

    //Cor inicial da bandeira (bandeira sem dono)
    FlagColor = FLinearColor::Black;

    // Replicação
    bReplicates = true;
    SetReplicateMovement(true);
    bOnlyRelevantToOwner = false;  
}

// Called when the game starts or when spawned
void AFLag::BeginPlay()
{
	Super::BeginPlay();

    // Armazena a posição inicial da Bandeira quando o jogo começa
    FlagInitialLocation = GetActorLocation();	
}

// Called every frame
void AFLag::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//Função chamada quando o Player toca a bandeira
void AFLag::TouchTheFlag(AActor* Holder)
{
    AFHGameState* GS = GetWorld() ? GetWorld()->GetGameState<AFHGameState>() : nullptr;

    //Só executa se o jogo não tiver sido vencido (VictoryTeam == 2)
    if (GS && (GS->VictoryTeam == 2))
    {
        //E se estiver livre
        if (Holder && !FlagHolder)
        {
            AShooterCharacter* Player = Cast<AShooterCharacter>(Holder);
            if (Player)
            {
                Player->ServerCatchFlag(this);
            }
        }
    }
}

//Função, do lado servidor, que altera a referencia de quem esta segurando a bandeira
void AFLag::HandleCatchTheFlag(AActor* Holder)
{
    if (Holder && !FlagHolder)
    {
        //Guarda o Player que esta de posse da bandeira
        FlagHolder = Holder; 

        //Avisa que a bandeira esta em jogo
        FlagInGame = true; 

        //Determina a cor da bandeira a partir do time ao qual o Carregador pertence
        AShooterCharacter* Player = Cast<AShooterCharacter>(Holder);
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
                    FlagColor = PS->GetIsBlueTeam() ? FLinearColor::Blue : FLinearColor::Red;
                }
            }
        }
    }
}

//Função chamada do lado cliente quando o Segurador da Bandeira é alterado pelo servidor
void AFLag::ClientCatchTheFlag(AActor* Holder)
{
    if (!Holder) return;

    AShooterCharacter* Player = Cast<AShooterCharacter>(Holder);
    if (Player)
    {
        // Anexa a bandeira ao mesh do jogador
        AttachToActor(Player, FAttachmentTransformRules::KeepRelativeTransform);

        //Ajusta o offset (pra não ficar colada dentro do jogador)
        SetActorRelativeLocation(FVector(-100, 0, 50));

        //Jogador recebe a referencia da bandeira
        Player->FlagCarried = this;
    }
}


//Função, do lado servidor, que limpa a referencia de quem esta segurando a bandeira
void AFLag::HandleDropTheFlag()
{
    FlagHolder = nullptr; //Avisa que ninguém esta de posse da bandeira
    FlagInGame = true; //Avisa que a bandeira esta em jogo
    FlagColor = FLinearColor::Black; //Seta a cor da bandeira para Preto (sem dono)
}

//Função chamada do lado cliente quando a referencia ao Holder é apagada (ninguem esta segurando a bandeira)
void AFLag::ClientDropTheFlag()
{
    // Desanexa a bandeira do player
    DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

    //Ajusta a bandeira em relação ao solo
    FHitResult Hit;
    FVector Start = GetActorLocation();
    FVector End = Start - FVector(0.f, 0.f, 1000.f); // desce para encontrar o chão
        
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this); //Ignora a própria Bandeira
        
    //bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);
    bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, Params);
    if(bHit)
    {
        //UE_LOG(LogTemp, Warning, TEXT("ZZZ - ImpactPOint = %s"), *Hit.ImpactPoint.ToString());
        //Posiciona a Bandeira em cima da superfície tocada
        SetActorLocation(Hit.ImpactPoint);
    }
}

//Função, do lado servidor, para voltar com a bandeira para o local inicial
void AFLag::HandleDelivededTheFlag(bool IsBlueTeam)
{
    //Avisa que ninguém esta de posse da bandeira
    FlagHolder = nullptr; 

    //Avisa que a bandeira esta de volta ao centro do mapa
    FlagInGame = false; 

    //Seta a cor da bandeira para Preto (sem dono)
    FlagColor = FLinearColor::Black; 

    //Chama a função no Game Mode responsável por incrementar o placar
    AFlagHijacksGameMode* GM = Cast<AFlagHijacksGameMode>(UGameplayStatics::GetGameMode(this));
    if (GM)
    {
        GM->AddScore(IsBlueTeam);
    }
}

void AFLag::ClientResetTheFlag()
{
    //Desanexa a bandeira de algum Jogador que possa estar carregando esta
    DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

    //Volta para a posição inicial
    SetActorLocation(FlagInitialLocation);
}

//Função do lado cliente acionada quando há mudança na FlagHolder
void AFLag::OnRep_FlagHolder()
{
    //Se FlagHolder cheio a bandeira esta de posse de alguém
    if (FlagHolder)
    {
        //Chama a função do lado do Cliente para pegar a bandeira 
        ClientCatchTheFlag(FlagHolder);
    }
    else
    {
        //Se a bandeira esta solta verifica se esta em jogo (o carregador morreu) ou não (bandeira foi entregue na base)
        if (FlagInGame)
        {
            //Chama a função do lado do Cliente para soltar a bandeira 
            ClientDropTheFlag();
        }
        else
        {
            //Chama a função do lado do Cliente para retornar com a bandeira ao centro do mapa
            ClientResetTheFlag();
        }        
    }

    //Muda a cor da bandeira dependendo de quem estiver segurando a mesma
    ChangeFlagColor(FlagColor);
}

//Função que troca a cor da bandeira
void AFLag::ChangeFlagColor(FLinearColor Color)
{
    UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(GetDefaultSubobjectByName(TEXT("Pano")));
    if (Mesh)
    {
        UMaterialInstanceDynamic* DynMat = Mesh->CreateAndSetMaterialInstanceDynamic(0);

        if (DynMat)
        {
            DynMat->SetVectorParameterValue("Base Color", Color);
        }
    }
}