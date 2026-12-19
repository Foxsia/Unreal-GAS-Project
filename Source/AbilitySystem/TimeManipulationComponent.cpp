// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeManipulationComponent.h"
#include "LabAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTagContainer.h"
#include "GameplayTagsManager.h"
#include <GA_TimeManipulation.h>
#include <Kismet/GameplayStatics.h>

// Sets default values for this component's properties
UTimeManipulationComponent::UTimeManipulationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	bIsControlling = false;
	ControlledTime = 0.0f;

	TimeDilationFactor = 0.5f;
	MaxControlTime = 5.0f;
}


void UTimeManipulationComponent::StartTimeControl(UGameplayAbility* Ability)
{
	if (!bIsControlling)
	{
		bIsControlling = true;
		TimeControlAbility = Ability;
		ControlledTime = 0.0f;
		ApplyTimeControlEffectsToWorld();
		GetWorld()->GetTimerManager().SetTimer(ResourceCostTimerHandle, this, &UTimeManipulationComponent::ApplyResourceCost, 1.0f, true);
	}
	else
	{
		StopTimeControl();
	}
}

void UTimeManipulationComponent::StopTimeControl()
{
	if (bIsControlling)
	{
		bIsControlling = false;
		GetWorld()->GetTimerManager().ClearTimer(ResourceCostTimerHandle);
		ControlledTime = 0.0f;
		CurrentResourceCostPerSecond = 0.0f;
		ApplyTimeControlEffectsToWorld();

		if (IsValid(TimeControlAbility))
		{
			UGA_TimeManipulation* Ability = Cast<UGA_TimeManipulation>(TimeControlAbility);

			TimeControlAbility = nullptr;

			if (Ability)
			{
				Ability->StopTimeManipulation();
			}
		}
	}
}

bool UTimeManipulationComponent::IsControllingTime() const
{
	return bIsControlling;
}

// Called when the game starts
void UTimeManipulationComponent::BeginPlay()
{
	Super::BeginPlay();
	
}


// Called every frame
void UTimeManipulationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsControlling)
	{
		ControlledTime += DeltaTime;
		ApplyTimeControlEffectsToWorld();

		if (ControlledTime >= MaxControlTime)
		{
			StopTimeControl();
		}
	}
}

void UTimeManipulationComponent::ApplyTimeControlEffectsToWorld()
{
	AActor* Player = GetOwner();
	
	if (bIsControlling)
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), TimeDilationFactor);

		if (Player)
		{
			Player->CustomTimeDilation = 1.0f / TimeDilationFactor;
		}
	}
	else
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);

		if (Player)
		{
			Player->CustomTimeDilation = 1.0f;
		}
	}
}

void UTimeManipulationComponent::ApplyResourceCost()
{
	if (!IsValid(TimeControlAbility)) return;

	ULabAbilitySystemComponent* ASC = Cast<ULabAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()));

	if (!StaminaCostEffect) return;

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();

	Context.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(StaminaCostEffect, 1.0f, Context);

	if (SpecHandle.IsValid())
	{
		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

