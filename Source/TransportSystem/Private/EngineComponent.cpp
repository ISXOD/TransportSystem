// Fill out your copyright notice in the Description page of Project Settings.


#include "EngineComponent.h"
#include "FuelTankComponent.h"
#include "GameFramework/Actor.h"
#include <limits>

UEngineComponent::UEngineComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	bWantsInitializeComponent = true;
}

void UEngineComponent::InitializeComponent()
{
	Super::InitializeComponent();
	ValidateSettings();
	bIsRunning = false;
	bIsOverheated = false;
	Load = InitialLoad;
	Temperature = MinTemperature;
}

void UEngineComponent::BeginPlay()
{
	Super::BeginPlay();
	if (AActor* Owner = GetOwner())
	{
		FuelTank = Owner->FindComponentByClass<UFuelTankComponent>();
	}
	if (!IsValid(FuelTank))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: FuelTankComponent not found"), *GetNameSafe(GetOwner()));
	}
}

void UEngineComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!FMath::IsFinite(DeltaTime) || DeltaTime <= 0.0f) return;

	const bool bWasRunning = bIsRunning;
	const bool bWasOverheated = bIsOverheated;
	const float PreviousTemperature = Temperature;

	if (!IsValid(FuelTank)) bIsRunning = false;

	float RemainingTime = DeltaTime;

	if (bIsRunning) RemainingTime -= UpdateRunningEngine(DeltaTime);

	if (!bIsRunning && RemainingTime > 0.0f) UpdateCooling(RemainingTime);

	if (bWasRunning != bIsRunning || bWasOverheated != bIsOverheated || PreviousTemperature != Temperature)
		OnEngineUpdated.Broadcast();
}


bool UEngineComponent::StartEngine()
{
	if (bIsRunning) return true;

	if (!CanStartEngine()) return false;

	bIsRunning = true;
	OnEngineUpdated.Broadcast();
	return true;
}

void UEngineComponent::StopEngine()
{
	if (!bIsRunning) return;

	bIsRunning = false;
	OnEngineUpdated.Broadcast();
}

void UEngineComponent::SetLoad(float NewLoad)
{
	if (!FMath::IsFinite(NewLoad)) return;
	NewLoad = FMath::Clamp(NewLoad, 0.0f, 100.0f);
	if (Load == NewLoad) return;
	Load = NewLoad;
	OnEngineUpdated.Broadcast();
}

float UEngineComponent::GetLoad() const
{
	return Load;
}

bool UEngineComponent::HasFuelTank() const
{
	return IsValid(FuelTank);
}

bool UEngineComponent::CanStartEngine() const
{
	return !bIsRunning && HasFuelTank() && !bIsOverheated && FuelTank->GetFuelAmount() > 0.0f;
}

float UEngineComponent::GetTemperature() const
{
	return Temperature;
}

bool UEngineComponent::IsRunning() const
{
	return bIsRunning;
}

bool UEngineComponent::IsOverheated() const
{
	return bIsOverheated;
}

float UEngineComponent::GetMinTemperature() const
{
	return MinTemperature;
}

float UEngineComponent::GetMaxTemperature() const
{
	return MaxTemperature;
}

void UEngineComponent::ValidateSettings()
{
	InitialLoad = FMath::IsFinite(InitialLoad) ? FMath::Clamp(InitialLoad, 0.0f, 100.0f) : 0.0f;

	if (!FMath::IsFinite(MinTemperature) || !FMath::IsFinite(MaxTemperature) || MaxTemperature <= MinTemperature)
	{
		MinTemperature = 20.0f;
		MaxTemperature = 100.0f;
	}

	OverheatResetTemperature = FMath::IsFinite(OverheatResetTemperature) 
		? FMath::Clamp(OverheatResetTemperature, MinTemperature,MaxTemperature)
		: FMath::Clamp(80.0f, MinTemperature, MaxTemperature);

	CoolingSpeed = FMath::IsFinite(CoolingSpeed) ? FMath::Max(0.0f, CoolingSpeed) : 5.0f;

	MaxHeatingSpeed = FMath::IsFinite(MaxHeatingSpeed) ? FMath::Max(0.0f, MaxHeatingSpeed) : 10.0f;

	MinFuelConsumption = FMath::IsFinite(MinFuelConsumption) ? FMath::Max(0.0f, MinFuelConsumption) : 0.2f;

	MaxFuelConsumption = FMath::IsFinite(MaxFuelConsumption) ? FMath::Max(MinFuelConsumption, MaxFuelConsumption)
		: FMath::Max(MinFuelConsumption, 1.0f);
}

float UEngineComponent::CalculateFuelConsumptionRate() const
{
	return FMath::Lerp(
		MinFuelConsumption,
		MaxFuelConsumption,
		Load / 100.0f
	);
}

float UEngineComponent::CalculateHeatingRate() const
{
	return MaxHeatingSpeed * (Load / 100.0f);
}

float UEngineComponent::UpdateRunningEngine(float DeltaTime)
{
	const float AvailableFuel = FuelTank->GetFuelAmount();

	if (AvailableFuel <= 0.0f)
	{
		bIsRunning = false;
		return 0.0f;
	}

	const float FuelRate = CalculateFuelConsumptionRate();
	const float HeatingRate = CalculateHeatingRate();

	const float Infinity = std::numeric_limits<float>::infinity();

	const float TimeToFuelEmpty = FuelRate > 0.0f ? AvailableFuel / FuelRate : Infinity;

	const float TimeToOverheat = Temperature >= MaxTemperature ? 0.0f 
		: (HeatingRate > 0.0f ? (MaxTemperature - Temperature) / HeatingRate : Infinity);

	const float RunningTime = FMath::Min3( DeltaTime, TimeToFuelEmpty, TimeToOverheat);

	const bool bReachedFuelLimit = TimeToFuelEmpty <= RunningTime;

	const bool bReachedHeatLimit = TimeToOverheat <= RunningTime;

	constexpr float StopTimeTolerance = 0.001f;

	const bool bStopAtFuel = bReachedFuelLimit 
		|| (bReachedHeatLimit && TimeToFuelEmpty <= RunningTime + StopTimeTolerance);

	const bool bStopAtHeat = bReachedHeatLimit
		|| (bReachedFuelLimit && TimeToOverheat <= RunningTime + StopTimeTolerance);

	Temperature = bStopAtHeat ? MaxTemperature : FMath::Min(MaxTemperature, Temperature + HeatingRate * RunningTime);

	if (Temperature >= MaxTemperature)
	{
		bIsOverheated = true;
		bIsRunning = false;
	}

	if (bStopAtFuel) bIsRunning = false;

	const float FuelToConsume = bStopAtFuel ? AvailableFuel : FuelRate * RunningTime;

	FuelTank->ConsumeFuel(FuelToConsume);

	if (!IsValid(FuelTank) || FuelTank->GetFuelAmount() <= 0.0f) bIsRunning = false;

	return RunningTime;
}

void UEngineComponent::UpdateCooling(float DeltaTime)
{
	Temperature = FMath::Max(
		MinTemperature,
		Temperature - CoolingSpeed * DeltaTime
	);

	if (bIsOverheated
		&& Temperature <= OverheatResetTemperature)
	{
		bIsOverheated = false;
	}
}