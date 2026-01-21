// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyGameMode.h"
#include "GameFramework/GameStateBase.h"
#include "Blaster/GameInstance/BlasterGameInstance.h"
#include "Kismet/GameplayStatics.h"

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	int32 NumberOfPlayer = GameState.Get()->PlayerArray.Num();

	UBlasterGameInstance* GameInstance = Cast<UBlasterGameInstance>(GetGameInstance());
	/*GEngine->AddOnScreenDebugMessage(-1, 5.f,FColor::Red, GameInstance->GameMatchType);
	GEngine->AddOnScreenDebugMessage(-1, 5.f,FColor::Red, FString::FromInt(GameInstance->NumberOfPlayer));*/
	if (GameInstance)
	{
		if (NumberOfPlayer == GameInstance->NumberOfPlayer)
		{
			UWorld* World = GetWorld();
			if (World)
			{
				bUseSeamlessTravel = true;

				FString MatchType = GameInstance->GameMatchType;
				if (MatchType == "FreeForAll")
				{
					World->ServerTravel(FString("/Game/Maps/BlasterMap"));
				}
				else if (MatchType == "Teams")
				{
					World->ServerTravel(FString("/Game/Maps/Teams"));
				}
				else if (MatchType == "CaptureTheFlag")
				{
					World->ServerTravel(FString("/Game/Maps/CaptureTheFlag"));
				}
			}
		}
	}
}

APlayerController* ALobbyGameMode::Login(UPlayer* NewPlayer, ENetRole InRemoteRole, const FString& Portal, const FString& Options, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	// 如果 NumPlayers > 0，说明已经有房主在里面了，后进来的人带的参数应该被忽略，防止覆盖
	int32 CurrentPlayerCount = GetNumPlayers();

	// 调用父类 Login (这会创建 PlayerController)
	APlayerController* NewPC = Super::Login(NewPlayer, InRemoteRole, Portal, Options, UniqueId, ErrorMessage);

	// 3. 如果是第一个玩家（房主），解析他带来的 Options 并存入 GameInstance
	if (CurrentPlayerCount == 0) 
	{
		FString GameType = UGameplayStatics::ParseOption(Options, "GameType");
		FString NumOfPlayer = UGameplayStatics::ParseOption(Options, "NumOfPlayer");
		// 存入服务器的 GameInstance
		UBlasterGameInstance* GameInstance = Cast<UBlasterGameInstance>(GetGameInstance());
		if (GameInstance && !GameType.IsEmpty())
		{
			GameInstance->GameMatchType = GameType;
			if (NumOfPlayer.IsNumeric())
			{
				GameInstance->NumberOfPlayer = FCString::Atoi(*NumOfPlayer);;
			}else
			{
				GameInstance->NumberOfPlayer = 1;
			}
			UE_LOG(LogTemp, Warning, TEXT("房主已连接，服务器模式设置为: %s"), *GameType);
		}
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("普通玩家连接，忽略其配置参数。"));
	}

	return NewPC;
}
