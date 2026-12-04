// Fill out your copyright notice in the Description page of Project Settings.


#include "FuelTankComponent.h"

// Sets default values for this component's properties
UFuelTankComponent::UFuelTankComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


// Called when the game starts
void UFuelTankComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentFuel = FMath::Clamp(InitialFuel, 0.0f, MaxFuelCapacity);
	OnFuelTankUpdated.Broadcast();
	
}


float UFuelTankComponent::GetFuelAmount() const
{
	return CurrentFuel;
}

float UFuelTankComponent::GetMaxFuelCapacity() const
{
	return MaxFuelCapacity;
}

float UFuelTankComponent::ConsumeFuel(float Amount)
{
	if (!FMath::IsFinite(Amount) || Amount <= 0.0f || CurrentFuel <= 0.0f) 
		return 0.0f;

    const float PreviousFuel = CurrentFuel;
    const float ConsumedFuel = FMath::Min(Amount, CurrentFuel);
    CurrentFuel -= ConsumedFuel;

    if (CurrentFuel == PreviousFuel) 
		return 0.0f;

    OnFuelTankUpdated.Broadcast();
    return ConsumedFuel;
}

