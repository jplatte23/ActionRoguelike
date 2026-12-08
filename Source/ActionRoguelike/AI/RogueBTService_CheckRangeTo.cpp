#include "RogueBTService_CheckRangeTo.h"

#include "AIController.h"
#include "RogueGameTypes.h"
#include "BehaviorTree/BlackboardComponent.h"


URogueBTService_CheckRangeTo::URogueBTService_CheckRangeTo()
{
	TargetActorKey.SelectedKeyName = NAME_TargetActor;
}

void URogueBTService_CheckRangeTo::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();
	check(BBComp);
	
	AActor* TargetActor = Cast<AActor>(BBComp->GetValueAsObject(TargetActorKey.SelectedKeyName));
	if (TargetActor)
	{
		FVector TargetLocation = TargetActor->GetActorLocation();
		AAIController* Controller = OwnerComp.GetAIOwner();
		APawn* OwningPawn = Controller->GetPawn();
		check(OwningPawn);
		FVector OriginLocation = OwningPawn->GetActorLocation();
	
		float DistanceTo = FVector::Dist(OriginLocation, TargetLocation);
	
		bool bWithinRange = DistanceTo < MaxAttackRange;
		bool bHasLOS = Controller->LineOfSightTo(TargetActor);
		
		BBComp->SetValueAsBool(WithinRangeKey.SelectedKeyName, bWithinRange && bHasLOS);
	}
}
