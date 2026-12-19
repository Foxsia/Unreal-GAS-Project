// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include <Abilities/GameplayAbility.h>
#include "TimeManipulationComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ABILITYSYSTEM_API UTimeManipulationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTimeManipulationComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time Manipulation")
	float TimeDilationFactor = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time Manipulation")
	float MaxControlTime = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Time Manipulation")
	TSubclassOf<UGameplayEffect> StaminaCostEffect;

	UFUNCTION(BlueprintCallable, Category = "Time Manipulation")
	void StartTimeControl(UGameplayAbility* Ability);

	UFUNCTION(BlueprintCallable, Category = "Time Manipulation")
	void StopTimeControl();

	UFUNCTION(BlueprintPure, Category = "Time Manipulation")
	bool IsControllingTime() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY()
	UGameplayAbility* TimeControlAbility;

	bool bIsControlling;
	float ControlledTime;
	FTimerHandle ResourceCostTimerHandle;
	float CurrentResourceCostPerSecond;

	void ApplyTimeControlEffectsToWorld();
	void ApplyResourceCost();
};
