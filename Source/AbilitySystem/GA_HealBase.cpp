// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_HealBase.h"
#include "LabAbilitySystemComponent.h"
#include "HealthAttributeSet.h"

bool UGA_HealBase::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags)) return false;

	auto ASC = ActorInfo->AbilitySystemComponent.Get();

	float Health = ASC->GetNumericAttribute(UHealthAttributeSet::GetHealthAttribute());
	float MaxHealth = ASC->GetNumericAttribute(UHealthAttributeSet::GetMaxHealthAttribute());

	return Health < MaxHealth;
}
