#include "WebSocketGameInstance.h"
#include "WebSocketsModule.h"

void UWebSocketGameInstance::Init()
{
	Super::Init();

	if (!FModuleManager::Get().IsModuleLoaded("WebSockets"))
	{
		FModuleManager::Get().LoadModule("WebSockets");
	}

	WebSocket = FWebSocketsModule::Get().CreateWebSocket("ws://localhost:6886");

	WebSocket->OnConnected().AddLambda([]()
									   { GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, "WebSocket Connectedd!"); });

	WebSocket->OnConnectionError().AddLambda([](const FString &Error)
											 { GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, Error); });

	WebSocket->OnClosed().AddLambda([](int32 StatusCode, const FString &Reason, bool bWasClean)
									{ GEngine->AddOnScreenDebugMessage(-1, 15.0f, bWasClean ? FColor::Green : FColor::Red, "Connection Closed: " + Reason); });

	WebSocket->OnMessage().AddLambda([](const FString &MessageString)
									 { GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Cyan, "Message Received: " + MessageString); });

	WebSocket->OnMessageSent().AddLambda([](const FString &MessageString)
										 { GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, "Message Sent: " + MessageString); });

	WebSocket->Connect();
}

void UWebSocketGameInstance::Shutdown()
{
	if (WebSocket && WebSocket->IsConnected())
	{
		WebSocket->Close();
	}
	Super::Shutdown();
}
