// Fill out your copyright notice in the Description page of Project Settings.


#include "AM_SpawnFireball.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTagContainer.h"

void UAM_SpawnFireball::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	FGameplayTag EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Fireball.Spawn"));

	FGameplayEventData Payload;
	Payload.EventTag = EventTag;
	Payload.Instigator = MeshComp->GetOwner();
	Payload.Target = MeshComp->GetOwner();

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(MeshComp->GetOwner(), EventTag, Payload);
}
