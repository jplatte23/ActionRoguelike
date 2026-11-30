#include "RoguePickup.h"

#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"


ARoguePickup::ARoguePickup()
{
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	SphereComponent->SetSphereRadius(128.0f);
	RootComponent = SphereComponent; 
	
	PrimaryActorTick.bCanEverTick = true;
}

void ARoguePickup::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnActorOverlapped);
}

void ARoguePickup::OnActorOverlapped(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}


