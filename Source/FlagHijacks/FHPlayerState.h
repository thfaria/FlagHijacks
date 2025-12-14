// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "FHPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class FLAGHIJACKS_API AFHPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
    AFHPlayerState();

protected:
    UPROPERTY(ReplicatedUsing = OnRep_Team)
    bool bIsBlueTeam;

    UPROPERTY(ReplicatedUsing = OnRep_Team)
    bool bIsInitialized;

public:
    // Getter
    bool GetIsBlueTeam() const { return bIsBlueTeam; }

    // Setter (só o servidor pode mudar)
    void SetIsBlueTeam(bool bNewValue);

    // Getter
    bool GetIsInitialized() const { return bIsInitialized; }

    // Setter (só o servidor pode mudar)
    void SetIsInitialized(bool bNewValue);

protected:
    UFUNCTION()
    void OnRep_Team();
};

