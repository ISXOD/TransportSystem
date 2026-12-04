// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FuelTankComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFuelTankUpdated);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TRANSPORTSYSTEM_API UFuelTankComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UFuelTankComponent();
	UPROPERTY(BlueprintAssignable, Category = "Fuel")
	FOnFuelTankUpdated OnFuelTankUpdated;

protected:
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable, Category = "Fuel")
	float GetFuelAmount() const;
	UFUNCTION(BlueprintCallable, Category = "Fuel")
	float ConsumeFuel(float Amount);
	UFUNCTION(BlueprintPure, Category = "Fuel")
	float GetMaxFuelCapacity() const;
private:
	UPROPERTY(EditAnywhere, Category = "Fuel", meta = (ClampMin = "0.0"))
	float MaxFuelCapacity = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Fuel", meta = (ClampMin = "0.0"))
	float InitialFuel = 10.0f;

	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Fuel")
	float CurrentFuel = 0.0f;
		
};
