// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_Shooter/ShooterPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "ShooterCharacter.h"
#include "ShooterBulletCounterUI.h"
#include "FlagHijacks.h"
#include "Widgets/Input/SVirtualJoystick.h"
#include "FlagHijacksGameMode.h"
#include "FHScoreHud.h"
#include "FlagHijacksGameMode.h"


void AShooterPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController())
	{
		if (SVirtualJoystick::ShouldDisplayTouchInterface())
		{
			// spawn the mobile controls widget
			MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

			if (MobileControlsWidget)
			{
				// add the controls to the player screen
				MobileControlsWidget->AddToPlayerScreen(0);

			} else {

				UE_LOG(LogFlagHijacks, Error, TEXT("Could not spawn mobile controls widget."));

			}
		}

		// create the bullet counter widget and add it to the screen
		BulletCounterUI = CreateWidget<UShooterBulletCounterUI>(this, BulletCounterUIClass);

		if (BulletCounterUI)
		{
			BulletCounterUI->AddToPlayerScreen(0);
		} 
		else 
		{
			UE_LOG(LogFlagHijacks, Error, TEXT("Could not spawn bullet counter widget."));
		}


		// create the Score Hud widget and add it to the screen
		ScoreHud = CreateWidget<UFHScoreHud>(this, ScoreHudClass);

		if (ScoreHud)
		{
			ScoreHud->AddToViewport(0);
		}
		else
		{
			UE_LOG(LogFlagHijacks, Error, TEXT("Could not spawn Score Hud widget."));
		}
	}
}

//Função executada no Cliente faz o subscribe para os delegates responsáveis por atualizar os HUDs
void AShooterPlayerController::OnRep_Pawn()
{
	Super::OnRep_Pawn();

	if (IsLocalController())
	{
		// is this a shooter character?
		if (AShooterCharacter* ShooterCharacter = Cast<AShooterCharacter>(GetPawn()))
		{
			if (IsValid(ShooterCharacter))
			{
				// add the player tag
				ShooterCharacter->Tags.Add(PlayerPawnTag);

				// subscribe to the pawn's delegates
				ShooterCharacter->OnBulletCountUpdated.AddDynamic(this, &AShooterPlayerController::OnBulletCountUpdated);
				ShooterCharacter->OnDamaged.AddDynamic(this, &AShooterPlayerController::OnPawnDamaged);

				// force update the life bar
				ShooterCharacter->OnDamaged.Broadcast(1.0f);
			}
		}
	}
}

void AShooterPlayerController::SetupInputComponent()
{
	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// add the input mapping contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

//Função executada no servidor faz o subscribe para o delegate da destruição do Pawn.
//Subscribe do lado do servidor pois a função que trata esse evento chama o Game Mode (servidor) para fazer o Respawn do Player
void AShooterPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	//subscribe to the pawn's OnDestroyed delegate
	InPawn->OnDestroyed.AddDynamic(this, &AShooterPlayerController::OnPawnDestroyed);
}

void AShooterPlayerController::OnPawnDestroyed(AActor* DestroyedActor)
{
	if(BulletCounterUI)
	{
		// reset the bullet counter HUD
		BulletCounterUI->BP_UpdateBulletCounter(0, 0);
	}

	//Chama o Restart Player do Game Mode
	//Garante que está no servidor
	if (HasAuthority()) 
	{
		//Puxa o GameMode
		if (AFlagHijacksGameMode* GM = Cast<AFlagHijacksGameMode>(GetWorld()->GetAuthGameMode()))
		{
			// Chama a função RestartPlayer passando o PlayerController atual
			GM->RestartPlayer(this);
		}
	}
}

void AShooterPlayerController::OnBulletCountUpdated(int32 MagazineSize, int32 Bullets)
{
	if (IsLocalPlayerController())
	{
		// update the UI
		if (IsValid(BulletCounterUI))
		{
			BulletCounterUI->BP_UpdateBulletCounter(MagazineSize, Bullets);
		}
	}
}

void AShooterPlayerController::OnPawnDamaged(float LifePercent)
{
	if (IsLocalPlayerController())
	{
		if (IsValid(BulletCounterUI))
		{
			BulletCounterUI->BP_Damaged(LifePercent);
		}
	}
}

//Função que vai chamar, do lado Servidor, o Restart da partida
void AShooterPlayerController::ServerRestartGame_Implementation()
{
	//Pega o Game Mode
	AFlagHijacksGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFlagHijacksGameMode>() : nullptr;
	if (GM)
	{
		GM->RestartGame();
	}
}
