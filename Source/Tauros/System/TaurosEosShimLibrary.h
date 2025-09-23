// Copyright 2019-Present tarnishablec. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "HttpHeader.h"
#include "TaurosEosTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TaurosEosShimLibrary.generated.h"

/**
 * 
 */
UCLASS()
class TAUROS_API UTaurosEosShimLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category="Tauros | Eos")
	static void ExtractConnectLoginCallbackInfo(const FT_Eos_Connect_LoginCallbackInfo& CallbackInfo,
	                                            FString& ResultCode,
	                                            FString& EosPuid,
	                                            FString& ContinuanceToken,
	                                            bool& bSuccess);

	UFUNCTION(BlueprintPure, Category="Tauros | Eos", meta=(AutoCreateRefTerm="EosJwt"))
	static FHttpHeader MakeEosHttpHeader(const FString& EosJwt);
};
