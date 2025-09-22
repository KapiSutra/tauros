// Copyright 2019-Present tarnishablec. All Rights Reserved.

#pragma once

#include <eos_connect_types.h>

#include "CoreMinimal.h"
#include "TaurosEosTypes.generated.h"

USTRUCT(BlueprintType)
struct FT_Eos_Connect_LoginCallbackInfo
{
	GENERATED_BODY()

	EOS_Connect_LoginCallbackInfo LoginCallbackInfo;
};
