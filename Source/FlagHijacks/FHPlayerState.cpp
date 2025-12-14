// Fill out your copyright notice in the Description page of Project Settings.


#include "FHPlayerState.h"
#include "Net/UnrealNetwork.h"

AFHPlayerState::AFHPlayerState()
{
    bIsBlueTeam = true; // default
    bIsInitialized = false; // default
}

void AFHPlayerState::SetIsBlueTeam(bool bNewValue)
{
    if (HasAuthority()) // só o servidor pode decidir o time
    {
        bIsBlueTeam = bNewValue;
        OnRep_Team();
    }
}

void AFHPlayerState::SetIsInitialized(bool bNewValue)
{
    if (HasAuthority()) // só o servidor pode decidir o time
    {
        bIsInitialized = bNewValue;
        OnRep_Team();
    }
}

void AFHPlayerState::OnRep_Team()
{
    // Aqui você pode atualizar a cor do personagem, UI, etc
    UE_LOG(LogTemp, Warning, TEXT("Player %s mudou para o time %s. Já foi inicializado? %s"),
        *GetPlayerName(),
        bIsBlueTeam ? TEXT("Azul") : TEXT("Vermelho"),
        bIsInitialized ? TEXT("SIM") : TEXT("NAO"));
}

void AFHPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AFHPlayerState, bIsBlueTeam);
    DOREPLIFETIME(AFHPlayerState, bIsInitialized);
}
