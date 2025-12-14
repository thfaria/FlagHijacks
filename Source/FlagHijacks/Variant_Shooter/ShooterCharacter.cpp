// Copyright Epic Games, Inc. All Rights Reserved.


#include "ShooterCharacter.h"
#include "ShooterWeapon.h"
#include "EnhancedInputComponent.h"
#include "Components/InputComponent.h"
#include "Components/PawnNoiseEmitterComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "Camera/CameraComponent.h"
#include "TimerManager.h"
#include "ShooterGameMode.h"
#include "FHPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "FHGameState.h"


AShooterCharacter::AShooterCharacter()
{
	// create the noise emitter component
	PawnNoiseEmitter = CreateDefaultSubobject<UPawnNoiseEmitterComponent>(TEXT("Pawn Noise Emitter"));

	// configure movement
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 600.0f, 0.0f);

	//Referêcia da bandeira carregada
	FlagCarried = nullptr;
}

void AShooterCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	//Replicar a vida
	DOREPLIFETIME(AShooterCharacter, CurrentHP);
	
	//Replicar a quatidade de balas
	DOREPLIFETIME(AShooterCharacter, Bullets);
}

void AShooterCharacter::OnRep_CurrentHP()
{
	// Atualiza HUD no cliente
	OnDamaged.Broadcast(FMath::Max(0.0f, CurrentHP / MaxHP));

	if (CurrentHP <= 0.0f)
	{
		// Função que lida com as ações ligadas a morte do Player do lado Cliente(desabilita movimentos, tiros e dispara animação de morte)
		ClientSideDeath();
	}
}

void AShooterCharacter::OnRep_Bullets()
{
	// Atualiza HUD no cliente
	OnBulletCountUpdated.Broadcast(Magazine, Bullets);
}


void AShooterCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		// reset HP to max
		CurrentHP = MaxHP;

		// update the HUD
		OnDamaged.Broadcast(FMath::Max(0.0f, CurrentHP / MaxHP));
	}
}

void AShooterCharacter::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// clear the respawn timer
	GetWorld()->GetTimerManager().ClearTimer(RespawnTimer);
}

void AShooterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	//Busca o Game State para verificar se o jogo terminou ou não
	AFHGameState* GS = GetWorld() ? GetWorld()->GetGameState<AFHGameState>() : nullptr;
	if (GS)
	{
		//Só habilita os inputs se o jogo não tiver terminado
		if (GS->VictoryTeam == 2)
		{
			// base class handles move, aim and jump inputs
			Super::SetupPlayerInputComponent(PlayerInputComponent);

			// Set up action bindings
			if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
			{
				// Firing
				EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AShooterCharacter::DoStartFiring);
				EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AShooterCharacter::DoStopFiring);

				// Switch weapon
				EnhancedInputComponent->BindAction(SwitchWeaponAction, ETriggerEvent::Triggered, this, &AShooterCharacter::DoSwitchWeapon);
			}
		}
	}
}

float AShooterCharacter::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	// O cliente chama o servidor
	if (HasAuthority())
	{
		return HandleTakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	}
	else
	{
		// Se estamos no cliente, chama o servidor
		ServerTakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);		
		return Damage;
	}
}

void AShooterCharacter::ServerTakeDamage_Implementation(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float d = HandleTakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
}


float AShooterCharacter::HandleTakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	// ignore if already dead
	if (CurrentHP <= 0.0f)
	{
		return 0.0f;
	}

	// Reduce HP
	CurrentHP -= Damage;

	// Have we depleted HP?
	if (CurrentHP <= 0.0f)
	{
		//Chama a função que lida com a morte do Player do lado do Servidor (Respawn do player)
		ServerSideDeath();
	}

	return Damage;
}

void AShooterCharacter::DoStartFiring()
{
	// O cliente chama o servidor
	if (HasAuthority())
	{
		HandleStartFiring();
	}
	else
	{
		// Se estamos no cliente, chama o servidor
		ServerStartFiring();
	}
}

void AShooterCharacter::ServerStartFiring_Implementation()
{
	HandleStartFiring();
}

void AShooterCharacter::HandleStartFiring()
{
	// fire the current weapon
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFiring();
	}
}


void AShooterCharacter::DoStopFiring()
{
	// O cliente chama o servidor
	if (HasAuthority())
	{
		HandleStopFiring();
	}
	else
	{
		// Se estamos no cliente, chama o servidor
		ServerStopFiring();
	}
}

void AShooterCharacter::ServerStopFiring_Implementation()
{
	HandleStopFiring();
}

void AShooterCharacter::HandleStopFiring()
{
	// fire the current weapon
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFiring();
	}
}

void AShooterCharacter::DoSwitchWeapon()
{
	// ensure we have at least two weapons two switch between
	if (OwnedWeapons.Num() > 1)
	{
		// deactivate the old weapon
		CurrentWeapon->DeactivateWeapon();

		// find the index of the current weapon in the owned list
		int32 WeaponIndex = OwnedWeapons.Find(CurrentWeapon);

		// is this the last weapon?
		if (WeaponIndex == OwnedWeapons.Num() - 1)
		{
			// loop back to the beginning of the array
			WeaponIndex = 0;
		}
		else {
			// select the next weapon index
			++WeaponIndex;
		}

		// set the new weapon as current
		CurrentWeapon = OwnedWeapons[WeaponIndex];

		// activate the new weapon
		CurrentWeapon->ActivateWeapon();
	}
}

void AShooterCharacter::AttachWeaponMeshes(AShooterWeapon* Weapon)
{
	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);

	// attach the weapon actor
	Weapon->AttachToActor(this, AttachmentRule);

	// attach the weapon meshes
	Weapon->GetFirstPersonMesh()->AttachToComponent(GetFirstPersonMesh(), AttachmentRule, FirstPersonWeaponSocket);
	Weapon->GetThirdPersonMesh()->AttachToComponent(GetMesh(), AttachmentRule, FirstPersonWeaponSocket);
	
}

void AShooterCharacter::PlayFiringMontage(UAnimMontage* Montage)
{
	
}

void AShooterCharacter::AddWeaponRecoil(float Recoil)
{
	// apply the recoil as pitch input
	AddControllerPitchInput(Recoil);
}

void AShooterCharacter::UpdateWeaponHUD(int32 CurrentAmmo, int32 MagazineSize)
{
	// update the bullet counter
	Magazine = MagazineSize;
	Bullets = CurrentAmmo;
}

FVector AShooterCharacter::GetWeaponTargetLocation()
{
	// trace ahead from the camera viewpoint
	FHitResult OutHit;

	const FVector Start = GetFirstPersonCameraComponent()->GetComponentLocation();
	const FVector End = Start + (GetFirstPersonCameraComponent()->GetForwardVector() * MaxAimDistance);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	GetWorld()->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, QueryParams);

	// return either the impact point or the trace end
	return OutHit.bBlockingHit ? OutHit.ImpactPoint : OutHit.TraceEnd;
}

void AShooterCharacter::AddWeaponClass(const TSubclassOf<AShooterWeapon>& WeaponClass)
{
	// do we already own this weapon?
	AShooterWeapon* OwnedWeapon = FindWeaponOfType(WeaponClass);

	if (!OwnedWeapon)
	{
		// spawn the new weapon
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.TransformScaleMethod = ESpawnActorScaleMethod::MultiplyWithRoot;

		AShooterWeapon* AddedWeapon = GetWorld()->SpawnActor<AShooterWeapon>(WeaponClass, GetActorTransform(), SpawnParams);

		if (AddedWeapon)
		{
			// add the weapon to the owned list
			OwnedWeapons.Add(AddedWeapon);

			// if we have an existing weapon, deactivate it
			if (CurrentWeapon)
			{
				CurrentWeapon->DeactivateWeapon();
			}

			// switch to the new weapon
			CurrentWeapon = AddedWeapon;
			CurrentWeapon->ActivateWeapon();
		}
	}
}

void AShooterCharacter::OnWeaponActivated(AShooterWeapon* Weapon)
{
	// update the bullet counter
	Magazine = Weapon->GetMagazineSize();
	Bullets = Weapon->GetBulletCount();

	// set the character mesh AnimInstances
	GetFirstPersonMesh()->SetAnimInstanceClass(Weapon->GetFirstPersonAnimInstanceClass());
	GetMesh()->SetAnimInstanceClass(Weapon->GetThirdPersonAnimInstanceClass());
}

void AShooterCharacter::OnWeaponDeactivated(AShooterWeapon* Weapon)
{
	// unused
}

void AShooterCharacter::OnSemiWeaponRefire()
{
	// unused
}

AShooterWeapon* AShooterCharacter::FindWeaponOfType(TSubclassOf<AShooterWeapon> WeaponClass) const
{
	// check each owned weapon
	for (AShooterWeapon* Weapon : OwnedWeapons)
	{
		if (Weapon->IsA(WeaponClass))
		{
			return Weapon;
		}
	}

	// weapon not found
	return nullptr;

}

//Função que lida com as ações ligadas a morte do Player do lado Cliente (desabilita movimentos, tiros e dispara animação de morte)
void AShooterCharacter::ClientSideDeath()
{
	if (FlagCarried)
	{
		//Processa derrubada da bandeira do lado Servidor
		ServerDropFlag(FlagCarried);

		//Limpa referencia à bandeira carregada do lado do Cliente
		ClientCleanFlagCarried();
	}

	// deactivate the weapon
	if (IsValid(CurrentWeapon))
	{
		CurrentWeapon->DeactivateWeapon();
	}

	// stop character movement
	GetCharacterMovement()->StopMovementImmediately();

	// disable controls
	DisableInput(nullptr);

	// reset the bullet counter UI
	Magazine = 0;
	Bullets = 0;

	// call the BP handler
	BP_OnDeath();	
}

//Função que lida com as ações ligadas a morte do Player do lado Servidor (Respawn do player)
void AShooterCharacter::ServerSideDeath()
{
	// schedule character respawn
	GetWorld()->GetTimerManager().SetTimer(RespawnTimer, this, &AShooterCharacter::OnRespawn, RespawnTime, false);
}


void AShooterCharacter::OnRespawn()
{
	// destroy the character to force the PC to respawn
	Destroy();
}

//Função, do lado Servidor, que, na bandeira, limpa a referencia de quem a esta segurando
void AShooterCharacter::ServerDropFlag_Implementation(AFLag* FlagCarriedRef)
{
	FlagCarriedRef->HandleDropTheFlag();
}

//Função, do lado Servidor, que, na bandeira, vai marcar quem a esta segurando
void AShooterCharacter::ServerCatchFlag_Implementation(AFLag* FlagCarriedRef)
{
	FlagCarriedRef->HandleCatchTheFlag(this);	
}

//Função, do lado Servidor, que, na bandeira, vai reseta-la ao centro da fase
void AShooterCharacter::ServerDeliveFlag_Implementation(AFLag* FlagCarriedRef, bool IsBlueTeam)
{
	FlagCarriedRef->HandleDelivededTheFlag(IsBlueTeam);
}

//Função para limpar a referencia da bandeira no lado do Cliente
void AShooterCharacter::ClientCleanFlagCarried()
{
	FlagCarried = nullptr;
}