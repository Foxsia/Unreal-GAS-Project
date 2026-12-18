// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FireballProjectile.h"
#include "GA_Fireball.generated.h"

class UGameplayEffect;

UCLASS()
class ABILITYSYSTEM_API UGA_Fireball : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_Fireball();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fireball")
	TSubclassOf<AFireballProjectile> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fireball")
	float SpawnDistance = 70.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fireball")
	float SpawnHeight = 50.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fireball")
	UAnimMontage* CastingMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Fireball")
	FGameplayTag SpawnFireballTag;

	UFUNCTION()
	void OnSpawnFireballEvent(FGameplayEventData Payload);

	UFUNCTION()
	void OnMontageCompleted();

	UFUNCTION()
	void OnMontageInterrupted();

	void SpawnFireball();
public:
	void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
