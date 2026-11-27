// Fill out your copyright notice in the Description page of Project Settings.


#include "WidgetCaptureComponent2D.h"
#include "Slate/WidgetRenderer.h"

// Sets default values for this component's properties
UWidgetCaptureComponent2D::UWidgetCaptureComponent2D()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// Tick in the editor so that bCaptureEveryFrame preview works
	bAutoActivate = true;
	bTickInEditor = true;

	bApplyGammaCorrection = false;
	bOverrideRenderTargetFormat = false;
}


// Called when the game starts
void UWidgetCaptureComponent2D::BeginPlay()
{
	if (WidgetClass && Widget == nullptr)
	{
		Widget = CreateWidget(GetWorld(), WidgetClass);
	}

	Super::BeginPlay();

	if (Widget)
	{
		SlateWidget = Widget->TakeWidget();
	}

	if (!WidgetRenderer)
	{
		WidgetRenderer = new FWidgetRenderer(bApplyGammaCorrection);
	}
}


void UWidgetCaptureComponent2D::OnRegister()
{
	Super::OnRegister();

	if (WidgetClass && Widget == nullptr)
	{
		Widget = CreateWidget(GetWorld(), WidgetClass);
	}

	if (Widget)
	{
		SlateWidget = Widget->TakeWidget();
	}

	if (!WidgetRenderer)
	{
		WidgetRenderer = new FWidgetRenderer(bApplyGammaCorrection);
	}
}


void UWidgetCaptureComponent2D::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (Widget)
	{
		Widget->RemoveFromParent();
		Widget->ReleaseSlateResources(false);
		Widget = nullptr;
	}

	if (SlateWidget.IsValid())
	{
		SlateWidget.Reset();
	}


	if (WidgetRenderer)
	{
		BeginCleanup(WidgetRenderer);
		WidgetRenderer = nullptr;
	}
}


// Called every frame
void UWidgetCaptureComponent2D::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!WidgetRenderer)
	{
		return;
	}

	if (Widget == nullptr && !SlateWidget.IsValid())
	{
		return;
	}

	const FVector2D DrawSize(
		TextureTarget->SizeX,
		TextureTarget->SizeY
	);
	const FIntPoint CurrentDrawSize(
		TextureTarget->SizeX,
		TextureTarget->SizeY
	);
	if (TextureTarget)
	{
		WidgetRenderer->DrawWidget(
			TextureTarget,
			SlateWidget.ToSharedRef(),
			DrawSize,
			DeltaTime);
	}
}


UUserWidget* UWidgetCaptureComponent2D::GetUserWidgetObject() const
{
	return Widget;
}

