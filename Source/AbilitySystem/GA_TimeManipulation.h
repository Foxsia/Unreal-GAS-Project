// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include <TimeManipulationComponent.h>
#include "GA_TimeManipulation.generated.h"

UCLASS()
class ABILITYSYSTEM_API UGA_TimeManipulation : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_TimeManipulation();

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec);

	FGameplayAbilitySpecHandle AbilitySpecHandle;

	UFUNCTION(BlueprintCallable)
	void StopTimeManipulation();

protected:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Time Manipulation")
	UTimeManipulationComponent* TimeManipulationComponent;
};
