// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EngineComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEngineUpdated);

class UFuelTankComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TRANSPORTSYSTEM_API UEngineComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	virtual void InitializeComponent() override;

	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
    UEngineComponent();

    UPROPERTY(BlueprintAssignable, Category = "Engine|Events")
    FOnEngineUpdated OnEngineUpdated;

    UFUNCTION(BlueprintCallable, Category = "Engine")
    bool StartEngine();

    UFUNCTION(BlueprintCallable, Category = "Engine")
    void StopEngine();

    UFUNCTION(BlueprintCallable, Category = "Engine")
    void SetLoad(float NewLoad);

    UFUNCTION(BlueprintPure, Category = "Engine")
    bool CanStartEngine() const;
    UFUNCTION(BlueprintPure, Category = "Engine")
    bool HasFuelTank() const;

    UFUNCTION(BlueprintPure, Category = "Engine")
    float GetLoad() const;

    UFUNCTION(BlueprintPure, Category = "Engine")
    float GetTemperature() const;

    UFUNCTION(BlueprintPure, Category = "Engine")
    bool IsRunning() const;

    UFUNCTION(BlueprintPure, Category = "Engine")
    bool IsOverheated() const;

    UFUNCTION(BlueprintPure, Category = "Engine")
    float GetMinTemperature() const;

    UFUNCTION(BlueprintPure, Category = "Engine")
    float GetMaxTemperature() const;
private:

	void ValidateSettings();
    float CalculateFuelConsumptionRate() const;
    float CalculateHeatingRate() const;
    float UpdateRunningEngine(float DeltaTime);
    void UpdateCooling(float DeltaTime);

    UPROPERTY(Transient)
    TObjectPtr<UFuelTankComponent> FuelTank = nullptr;

    // Runtime State

    UPROPERTY(VisibleInstanceOnly, Transient, Category = "Engine|State")
    bool bIsRunning = false;

    UPROPERTY(VisibleInstanceOnly, Transient, Category = "Engine|State")
    bool bIsOverheated = false;

    UPROPERTY(VisibleInstanceOnly, Transient, Category = "Engine|State")
    float Load = 0.0f;

    UPROPERTY(VisibleInstanceOnly, Transient, Category = "Engine|State")
    float Temperature = 20.0f;

    // Initial Settings
    UPROPERTY(EditAnywhere, Category = "Engine|Settings", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float InitialLoad = 0.0f;

    // Temperature Settings

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Temperature")
    float MinTemperature = 20.0f;

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Temperature")
    float MaxTemperature = 100.0f;

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Temperature")
    float OverheatResetTemperature = 80.0f;

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Temperature", meta = (ClampMin = "0.0"))
    float CoolingSpeed = 5.0f;

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Temperature", meta = (ClampMin = "0.0"))
    float MaxHeatingSpeed = 10.0f;

    // Fuel Settings

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Fuel", meta = (ClampMin = "0.0"))
    float MinFuelConsumption = 0.2f;

    UPROPERTY(EditAnywhere, Category = "Engine|Settings|Fuel", meta = (ClampMin = "0.0"))
    float MaxFuelConsumption = 1.0f;
};
