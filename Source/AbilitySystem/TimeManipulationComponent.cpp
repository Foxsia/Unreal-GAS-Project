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
	ResourceCostPerSecond = 1.0f;

	ULabAbilitySystemComponent* ASC = Cast<ULabAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()));

	if (ASC)
	{
		static const FGameplayTag AffectedByTimeControlTag = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("AbilitySystem.AffectedByTimeControl"));
		static const FGameplayTag ResourceCostTag = UGameplayTagsManager::Get().AddNativeGameplayTag(FName("AbilitySystem.Resource.Cost"));

		ASC->AddLooseGameplayTag(AffectedByTimeControlTag);
		ASC->AddLooseGameplayTag(ResourceCostTag);
	}
}


void UTimeManipulationComponent::StartTimeControl(UGameplayAbility* Ability)
{
	if (!bIsControlling)
	{
		bIsControlling = true;
		TimeControlAbility = Ability;
		ControlledTime = 0.0f;
		CurrentResourceCostPerSecond = ResourceCostPerSecond;
		ApplyTimeControlEffectsToWorld();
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

	CurrentResourceCostPerSecond = ResourceCostPerSecond;
	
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
		else
		{
			ApplyResourceCost();
		}
	}
}

void UTimeManipulationComponent::ApplyTimeControlEffectsToWorld()
{
	if (bIsControlling)
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), TimeDilationFactor);
	}
	else
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	}
}

void UTimeManipulationComponent::ApplyResourceCost()
{
	float ResourceCost = CurrentResourceCostPerSecond * GetWorld()->GetDeltaSeconds();

	UGA_TimeManipulation* OwningAbility = Cast<UGA_TimeManipulation>(GetOwner());

	ULabAbilitySystemComponent* ASC = Cast<ULabAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()));

	FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromHandle(OwningAbility->GetCurrentAbilitySpecHandle());

	FGameplayEffectContext Context = FGameplayEffectContext();
	Context.AddSourceObject(this);

	const FGameplayTag CostTag = FGameplayTag::RequestGameplayTag(FName("AbilitySystem.Resource.Cost"));
	const FGameplayAbilityActorInfo ActorInfo = *ASC->AbilityActorInfo.Get();
	const FGameplayEffectSpecHandle CostSpec = OwningAbility->MakeOutgoingGameplayEffectSpec(OwningAbility->GetCurrentAbilitySpecHandle(), &ActorInfo, FGameplayAbilityActivationInfo(), nullptr, Spec->Level);

	const FGameplayAbilityActivationInfo ActivationInfo = FGameplayAbilityActivationInfo(GetOwner());

	if (OwningAbility && Spec)
	{
		OwningAbility->ApplyCost(OwningAbility->GetCurrentAbilitySpecHandle(), &ActorInfo, ActivationInfo);
	}
}

