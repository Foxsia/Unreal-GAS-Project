// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_Dash.generated.h"

class UAbilityTask_ApplyRootMotionConstantForce;

UCLASS()
class ABILITYSYSTEM_API UGA_Dash : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_Dash();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities|Dash")
	float DashDistance = 600.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities|Dash")
	float DashDuration = 0.25f;

	UPROPERTY()
	TObjectPtr<UAbilityTask_ApplyRootMotionConstantForce> DashTask;

	UFUNCTION()
	void OnDashFinished();
public:
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, FGameplayTagContainer* OptionalRelevantTags = nullptr
	) const override;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
