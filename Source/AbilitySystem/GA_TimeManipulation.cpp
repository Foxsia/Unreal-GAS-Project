// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_TimeManipulation.h"

UGA_TimeManipulation::UGA_TimeManipulation()
{
}

bool UGA_TimeManipulation::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	if (TimeManipulationComponent && TimeManipulationComponent->IsActive())
	{
		return false;
	}

	return true;
}

void UGA_TimeManipulation::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AActor* OwningActor = GetOwningActorFromActorInfo();
	TimeManipulationComponent = OwningActor ? OwningActor->FindComponentByClass<UTimeManipulationComponent>() : nullptr;

	if (TimeManipulationComponent)
	{
		TimeManipulationComponent->StartTimeControl(this);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGA_TimeManipulation::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	AbilitySpecHandle = Spec.Handle;
}
