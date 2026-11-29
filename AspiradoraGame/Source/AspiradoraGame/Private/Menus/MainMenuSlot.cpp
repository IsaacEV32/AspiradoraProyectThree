// Fill out your copyright notice in the Description page of Project Settings.


#include "Menus/MainMenuSlot.h"
UMainMenuSlot::UMainMenuSlot(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	SetIsFocusable(true);
}
void UMainMenuSlot::NativePreConstruct()
{
	Super::NativePreConstruct();
	TextBlock->SetText(ButtonText.IsEmpty() ? FText::FromString(TEXT("Button Text")) : ButtonText);
}
void UMainMenuSlot::NativeConstruct()
{
	Super::NativeConstruct();
	Button->OnHovered.AddDynamic(this, &UMainMenuSlot::OnButtonHovered);
	Button->OnPressed.AddDynamic(this, &UMainMenuSlot::OnButtonPressed);

	SetHighlightState(false);
}
void UMainMenuSlot::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	OnFocused.Broadcast(this, true);



	Super::NativeOnAddedToFocusPath(InFocusEvent);
}
void UMainMenuSlot::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	OnFocused.Broadcast(this, false);

	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
}
void UMainMenuSlot::OnButtonHovered()
{
	Button->SetFocus();
}
void UMainMenuSlot::OnButtonPressed()
{
	OnPressed.Broadcast(this);
}
void UMainMenuSlot::SetHighlightState(bool isHighlighted)
{
	Border->SetBrushColor(isHighlighted ? BorderHighlightColor : FColor::Transparent);
}