#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "IWebSocket.h"
#include "WebSocketGameInstance.generated.h"

UCLASS()
class MYPROJECT2_API UWebSocketGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void Shutdown() override; // Đã sửa tên nhen

protected:
	TSharedPtr<IWebSocket> WebSocket;
};
