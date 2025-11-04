// Copyright Epic Games, Inc. All Rights Reserved.

#include "FPSurvivalCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FPSurvival.h"
#include "FPSurvivalGameMode.h"
#include "PlayerHUD.h"
#include "Blueprint/UserWidget.h"
#include "ShooterPlayerController.h"
#include "ShooterPickup.h"
#include "FPSurvivalGameMode.h"
#include "ShooterGameMode.h"
#include "Components/WidgetComponent.h"
#include "GameOverW.h"

AFPSurvivalCharacter::AFPSurvivalCharacter()
{
	// Set size for collision capsule
	PlayerCollision = GetCapsuleComponent();
	PlayerCollision->InitCapsuleSize(55.f, 96.0f);
	
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;

	PlayerHUDClass = nullptr;
	PlayerHUD = nullptr;

	GameOverClass = nullptr;
	GameOverW = nullptr;
	
	PickUp = nullptr;
}

void AFPSurvivalCharacter::BeginPlay()
{
	Super::BeginPlay();

	health = 100;

	FPSC = GetController<AShooterPlayerController>();

	gm = Cast<AShooterGameMode>(GetWorld()->GetAuthGameMode());

	PlayerCollision->OnComponentBeginOverlap.AddDynamic(this, &AFPSurvivalCharacter::OnPlayerInteractOverlapBegin);
	PlayerCollision->OnComponentEndOverlap.AddDynamic(this, &AFPSurvivalCharacter::OnPlayerinteractOverlapEnd);

	if (PlayerHUDClass)
	{
		check(FPSC);
		PlayerHUD = CreateWidget<UPlayerHUD>(FPSC, PlayerHUDClass);

		check(PlayerHUD);
		PlayerHUD->AddToPlayerScreen();
		PlayerHUD->ShowStats(100,0);
	}
	gm->StartWave();
}

void AFPSurvivalCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (PlayerHUD)
	{
		PlayerHUD->RemoveFromParent();
		PlayerHUD = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}

void AFPSurvivalCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AFPSurvivalCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AFPSurvivalCharacter::DoJumpEnd);

		//Interact
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::Interact);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AFPSurvivalCharacter::LookInput);
	}
	else
	{
		UE_LOG(LogFPSurvival, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AFPSurvivalCharacter::ModifyHealth(int modHealth)
{
	health += modHealth;
	UE_LOG(LogTemp, Warning, TEXT("Player health : %d"), health);

	if (health <= 0)
	{
		if (GameOverClass)
		{
			if (!GameOverW)
			{
				check(FPSC)
				GameOverW = CreateWidget<UGameOverW>(FPSC, GameOverClass);

				check(GameOverW)
				GameOverW->AddToPlayerScreen();
			}
		}
	}
}

void AFPSurvivalCharacter::OnPlayerInteractOverlapBegin(class UPrimitiveComponent* OverlappedComponent,
	class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	PickUp = Cast<AShooterPickup>(OtherActor);
	if (PickUp)
	{
		if (PickUp->PickUpCost > 0)
		{
			FString HUDText = "Score cost: ";
			HUDText.AppendInt(PickUp->PickUpCost);

			PlayerHUD->ChangeText(FText::FromString(HUDText));
		}
	}
}

void AFPSurvivalCharacter::OnPlayerinteractOverlapEnd(class UPrimitiveComponent* OverlappedComponent,
	class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Cast<AShooterPickup>(OtherActor))
	{
		if (PlayerHUD)
		{
			PlayerHUD->ChangeText(FText::FromString((" ")));
		}
	}
	PickUp = nullptr;
}

void AFPSurvivalCharacter::Interact()
{
	if (PickUp)
	{
		int currentScore = gm->GetScore();
		
		if (currentScore >= PickUp->PickUpCost)
		{
			gm->ModifyScore(-PickUp->PickUpCost);

			PickUp->DoInteraction(Cast<IShooterWeaponHolder>(this));
			PickUp = nullptr;

			PlayerHUD->ChangeText(FText::FromString(" "));
		}
	}
}


void AFPSurvivalCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AFPSurvivalCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AFPSurvivalCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AFPSurvivalCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AFPSurvivalCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AFPSurvivalCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}
