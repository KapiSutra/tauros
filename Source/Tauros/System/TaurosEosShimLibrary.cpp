// Copyright 2019-Present tarnishablec. All Rights Reserved.


#include "TaurosEosShimLibrary.h"
#include "EOSShared.h"
#include <eos_common.h>

void UTaurosEosShimLibrary::ExtractLoginCallbackInfo(const FT_Eos_Connect_LoginCallbackInfo& CallbackInfo,
                                                     FString& ResultCode, FString& EosPuid, FString& ContinuanceToken)
{
	ResultCode = LexToString(CallbackInfo.LoginCallbackInfo.ResultCode);
	EosPuid = LexToString(CallbackInfo.LoginCallbackInfo.LocalUserId);

	// Convert ContinuanceToken to string using EOS_ContinuanceToken_ToString
	ContinuanceToken.Empty();
	const EOS_ContinuanceToken Token = CallbackInfo.LoginCallbackInfo.ContinuanceToken;
	if (Token != nullptr)
	{
		int32 BufferLen = 0;
		const EOS_EResult QueryLenResult = EOS_ContinuanceToken_ToString(Token, nullptr, &BufferLen);
		if (QueryLenResult == EOS_EResult::EOS_Success && BufferLen > 0)
		{
			TArray<char> Buffer;
			Buffer.SetNumUninitialized(BufferLen);
			int32 CopyLen = BufferLen;
			const EOS_EResult CopyResult = EOS_ContinuanceToken_ToString(Token, Buffer.GetData(), &CopyLen);
			if (CopyResult == EOS_EResult::EOS_Success && CopyLen > 0)
			{
				ContinuanceToken = UTF8_TO_TCHAR(Buffer.GetData());
			}
		}
	}
}
