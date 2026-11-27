// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Blueprint/UserWidget.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Widgets/SWidget.h"
#include "WidgetCaptureComponent2D.generated.h"

class FWidgetRenderer;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SPACEINTERTWINING_API UWidgetCaptureComponent2D : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWidgetCaptureComponent2D();

	/** The class of User Widget to create and display an instance of */
	UPROPERTY(EditAnywhere, Category = UserInterface)
	TSubclassOf<UUserWidget> WidgetClass;

	/** Output render target of the widget capture that can be read in materials. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = WidgetCapture)
	TObjectPtr<UTextureRenderTarget2D> TextureTarget;

	/** Returns the render target to which the user widget is rendered */
	UFUNCTION(BlueprintCallable, Category = UserInterface)
	UTextureRenderTarget2D* GetRenderTarget() const { return TextureTarget; }

	/** Returns the user widget object displayed by this component */
	UFUNCTION(BlueprintCallable, Category = UserInterface, meta = (UnsafeDuringActorConstruction = true))
	UUserWidget* GetUserWidgetObject() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	/** Called when the game ends in order to delete texture renderer */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Helper class for drawing widgets to a render target. */
	class FWidgetRenderer* WidgetRenderer;

	/**
	 * Widget components that appear in the world will be gamma corrected by the 3D renderer.
	 * In some cases, widget components are blitted directly into the backbuffer, in which case gamma correction should be enabled.
	 */
	UPROPERTY(EditAnywhere, Category = UserInterface, AdvancedDisplay)
	bool bApplyGammaCorrection;
	bool bOverrideRenderTargetFormat;

	/** The slate window that contains the user widget content */
	TSharedPtr<class SVirtualWindow> SlateWindow;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void OnRegister() override;

private:
	/** The User Widget object displayed and managed by this component */
	UPROPERTY(Transient, DuplicateTransient)
	TObjectPtr<UUserWidget> Widget;

	/** The Slate widget to be displayed by this component.  Only one of either Widget or SlateWidget can be used */
	TSharedPtr<SWidget> SlateWidget;

	/** The slate widget currently being drawn. */
	TWeakPtr<SWidget> CurrentSlateWidget;
};

