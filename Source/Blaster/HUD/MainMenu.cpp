// Fill out your copyright notice in the Description page of Project Settings.


#include "MainMenu.h"

#include "Blaster/GameInstance/BlasterGameInstance.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Kismet/GameplayStatics.h"

void UMainMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	HostButton->OnClicked.AddDynamic(this, &ThisClass::HostButtonClicked);
	JoinButton->OnClicked.AddDynamic(this, &ThisClass::JoinButtonClicked);
}

void UMainMenu::HostButtonClicked()
{
	//GEngine->AddOnScreenDebugMessage(-1, 5.f,FColor::Red, "Hosting...");
	FInputModeGameOnly InputMode;
	GetOwningPlayer()->SetInputMode(InputMode);
	GetOwningPlayer()->SetShowMouseCursor(false);

	/*GEngine->AddOnScreenDebugMessage(-1, 5.f,FColor::Red, MatchType);
	GEngine->AddOnScreenDebugMessage(-1, 5.f,FColor::Red, FString::FromInt(NumPublicConnections));*/
	FString ServerIP = TextBox_IPAddress->GetText().ToString();
	FString SelectedMode = MatchType;       // 玩家选的模式
	FString NumberOfPlayer = FString::FromInt(NumPublicConnections);
	FString TravelURL = FString::Printf(TEXT("%s?GameType=%s?NumOfPlayer=%s"), *ServerIP,  *SelectedMode,*NumberOfPlayer);

	UGameplayStatics::OpenLevel(this, FName(*TravelURL));

	
	/*if (UBlasterGameInstance* GameInstance = Cast<UBlasterGameInstance>(GetGameInstance()))
	{
		GameInstance->GameMatchType = MatchType;
		GameInstance->NumberOfPlayer = NumPublicConnections;
	}
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, LobbyLevel, true, TEXT("Listen"));*/
}

void UMainMenu::JoinButtonClicked()
{
	FInputModeGameOnly InputMode;
	GetOwningPlayer()->SetInputMode(InputMode);
	GetOwningPlayer()->SetShowMouseCursor(false);

	const FString Address = TextBox_IPAddress->GetText().ToString();
	UGameplayStatics::OpenLevel(this, *Address);
}
