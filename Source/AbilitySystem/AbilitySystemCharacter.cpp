// Copyright Epic Games, Inc. All Rights Reserved.

#include "AbilitySystemCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "AbilitySystem.h"

AAbilitySystemCharacter::AAbilitySystemCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	LabAbilitySystemComp = CreateDefaultSubobject<ULabAbilitySystemComponent>(TEXT("AbilitySystem"));
	HealthSet = CreateDefaultSubobject<UHealthAttributeSet>(TEXT("HealthSet"));

	TimeManipulationComponent = CreateDefaultSubobject<UTimeManipulationComponent >(TEXT("TimeManipulationComponent"));

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

UAbilitySystemComponent* AAbilitySystemCharacter::GetAbilitySystemComponent() const
{
	return LabAbilitySystemComp;
}

void AAbilitySystemCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAbilitySystemCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AAbilitySystemCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAbilitySystemCharacter::Look);
	}
	else
	{
		UE_LOG(LogAbilitySystem, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AAbilitySystemCharacter::BeginPlay()
{
	Super::BeginPlay();

	LabAbilitySystemComp->InitAbilityActorInfo(this, this);

	if (DefaultAttributesEffect)
	{
		LabAbilitySystemComp->ApplyGameplayEffectToSelf(DefaultAttributesEffect->GetDefaultObject<UGameplayEffect>(), 1.0f, LabAbilitySystemComp->MakeEffectContext());
	}

	if (StaminaRegenEffect)
	{
		FGameplayEffectContextHandle Context = LabAbilitySystemComp->MakeEffectContext();
		Context.AddSourceObject(this);
		FGameplayEffectSpecHandle Spec = LabAbilitySystemComp->MakeOutgoingSpec(StaminaRegenEffect, 1.0f, Context);

		LabAbilitySystemComp->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}

	GetCharacterMovement()->MaxWalkSpeed = HealthSet->GetMovementSpeed();

	if (HealAbilityClass)
	{
		LabAbilitySystemComp->GiveAbility(FGameplayAbilitySpec(HealAbilityClass, 1));
	}

	if (SpeedBoostAbilityClass)
	{
		LabAbilitySystemComp->GiveAbility(FGameplayAbilitySpec(SpeedBoostAbilityClass, 1));
	}

	if (DashAbilityClass)
	{
		LabAbilitySystemComp->GiveAbility(FGameplayAbilitySpec(DashAbilityClass, 1));
	}

	if (FireballAbilityClass)
	{
		LabAbilitySystemComp->GiveAbility(FGameplayAbilitySpec(FireballAbilityClass, 1));
	}

	if (TimeManipulationClass)
	{
		LabAbilitySystemComp->GiveAbility(FGameplayAbilitySpec(TimeManipulationClass, 1));
	}
}

void AAbilitySystemCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AAbilitySystemCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AAbilitySystemCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AAbilitySystemCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AAbilitySystemCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AAbilitySystemCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}
