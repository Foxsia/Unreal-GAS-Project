// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_Fireball.h"
#include "GameFramework/Character.h"
#include <Abilities/Tasks/AbilityTask_PlayMontageAndWait.h>
#include <Abilities/Tasks/AbilityTask_WaitGameplayEvent.h>

UGA_Fireball::UGA_Fireball()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;
}

void UGA_Fireball::OnSpawnFireballEvent(FGameplayEventData Payload)
{
    SpawnFireball();
}

void UGA_Fireball::OnMontageCompleted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_Fireball::OnMontageInterrupted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UGA_Fireball::SpawnFireball()
{
    ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());

    if (!Character || !ProjectileClass)
    {
        return;
    }

    FVector SpawnLocation = Character->GetActorLocation() + Character->GetActorForwardVector() * SpawnDistance + FVector::UpVector * SpawnHeight;

    FRotator SpawnRotation = Character->GetActorRotation();

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = Character;
    SpawnParams.Instigator = Character;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

    AFireballProjectile* Projectile = GetWorld()->SpawnActor<AFireballProjectile>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);

    if (Projectile)
    {
        Projectile->IgnoreOwnerCollision(Character);
    }
}

void UGA_Fireball::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    UAbilityTask_WaitGameplayEvent* EventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, SpawnFireballTag, nullptr, true, true);

    if (!EventTask)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    EventTask->EventReceived.AddDynamic(this, &UGA_Fireball::OnSpawnFireballEvent);

    EventTask->ReadyForActivation();

    if (CastingMontage)
    {
        UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, CastingMontage);

        if (!MontageTask)
        {
            EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
            return;
        }

        MontageTask->OnCompleted.AddDynamic(this, &UGA_Fireball::OnMontageCompleted);
        MontageTask->OnInterrupted.AddDynamic(this, &UGA_Fireball::OnMontageInterrupted);
        MontageTask->OnCancelled.AddDynamic(this, &UGA_Fireball::OnMontageInterrupted);

        MontageTask->ReadyForActivation();
    }
    else
    {
        SpawnFireball();
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }
}
