// Fill out your copyright notice in the Description page of Project Settings.


#include "RogueInteractionComponent.h"

#include "RogueGameTypes.h"
#include "ActionRoguelike/Core/RogueInteractionInterface.h"
#include "Engine/OverlapResult.h"

TAutoConsoleVariable<bool> CVarInteractonDebugDrawing(TEXT("game.interaction.DebugDraw"), false,
	TEXT("Enable interaction component debug rendering (0 = off, 1 = enabled)"), ECVF_Cheat);

URogueInteractionComponent::URogueInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URogueInteractionComponent::Interact()
{
	IRogueInteractionInterface::Execute_Interact(SelectedActor);
}

void URogueInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                               FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	APlayerController* PlayerController = CastChecked<APlayerController>(this->GetOwner());
	FVector Center = PlayerController->GetPawn()->GetActorLocation();
	FVector CameraLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
	
	ECollisionChannel CollisionChannel = COLLISION_INTERACTION;
	FCollisionShape Shape;
	Shape.SetSphere(InteractionRadius);
	
	float InteractionRadiusSquared = InteractionRadius * InteractionRadius;
	
	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByChannel(Overlaps, Center, FQuat::Identity, CollisionChannel, Shape);
	
	AActor* BestActor = nullptr;
	float HeighestWeight = -1.0f;
	
	bool bEnabledDebugDraw = CVarInteractonDebugDrawing.GetValueOnGameThread();
	
	for (FOverlapResult& Overlap : Overlaps)
	{
		FVector Origin;
		FVector BoxExtends;
		Overlap.GetActor()->GetActorBounds(true, Origin, BoxExtends);
		
		FVector OverlapDirection = (Origin - CameraLocation).GetSafeNormal();
		
		float DistanceToSqrd = (Origin - Center).SizeSquared();
		float NormalizedDistanceTo = 1.0f - (DistanceToSqrd / InteractionRadiusSquared);
		
		float DotResult = FVector::DotProduct(OverlapDirection,  PlayerController->GetControlRotation().Vector());
		float NormalizedDotResult = DotResult * 0.5f + 0.5f;
			
		float Weight = (NormalizedDotResult * DirectionWeightScale) + (NormalizedDistanceTo * DistanceToWeightScale);
		if (Weight > HeighestWeight)
		{
			BestActor = Overlap.GetActor();
			HeighestWeight = Weight;
		}
		
		if (bEnabledDebugDraw)
		{
			DrawDebugBox(GetWorld(), Origin, FVector(50.0f), FColor::Red);
			FString debugString = FString::Printf(TEXT("Weight: %f, Dot: %f, Dist: %f" ), Weight, NormalizedDotResult, NormalizedDistanceTo);
			DrawDebugString(GetWorld(), Origin, debugString, nullptr, FColor::White, 0.0f, true); 
		}
	}
	SelectedActor = BestActor;
	
	if (bEnabledDebugDraw)
	{
		if (BestActor != nullptr)
		{
			DrawDebugBox(GetWorld(), BestActor->GetActorLocation(), FVector(60.0f), FColor::Green);
		}
		DrawDebugSphere(GetWorld(), Center, InteractionRadius, 32, FColor::White);
	}
}

