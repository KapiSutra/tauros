// Copyright 2019-Present tarnishablec. All Rights Reserved.

#pragma once

#include <eos_common.h>

#include "CoreMinimal.h"
#include "eos_connect_types.h"
#include "TaurosEosTypes.h"
#include "UE5Coro.h"
#include "Online/OnlineServicesEOS.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Online/OnlineServices.h"
#include "TaurosSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class TAUROS_API UTaurosSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Deinitialize() override;
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	void InitializeOnlineServices();

	UE5Coro::TCoroutine<TOptional<FExternalAuthToken>> T_Eos_ExternalToken_Oss(
		const ULocalPlayer* LocalPlayer,
		const FString& TokenType,
		const EOS_EExternalAccountType AccountType
	);

	UFUNCTION(BlueprintCallable, Category = "Tauros | EOS", meta=(Latent, LatentInfo = LatentInfo),
		DisplayName="EOS External Token Oss")
	FVoidCoroutine K2_Eos_ExternalToken_Oss(APlayerController* PlayerController,
	                                        const FString TokenType,
	                                        const FString AccountType,
	                                        FString& AuthToken,
	                                        bool& bIsValid,
	                                        FLatentActionInfo LatentInfo);

	UE5Coro::TCoroutine<TOptional<FExternalAuthToken>> T_Eos_ExternalToken_Oidc(
		const FString& Issuer,
		const FString& ClientId,
		const TOptional<FString>& ClientSecret,
		const uint32 LoopbackPort,
		const FString& LoopbackRoute
	);

	UE5Coro::TCoroutine<EOS_Connect_LoginCallbackInfo> T_Eos_Connect_Login(
		const ULocalPlayer* LocalPlayer,
		const EOS_EExternalCredentialType ExternalCredentialType,
		const FString Token
	);

	UFUNCTION(BlueprintCallable, Category = "Tauros | EOS", meta=(Latent, LatentInfo = LatentInfo),
		DisplayName="EOS Connect Login")
	FVoidCoroutine K2_Eos_Connect_Login(APlayerController* PlayerController,
	                                    const FString ExternalCredentialType,
	                                    const FString Token,
	                                    FT_Eos_Connect_LoginCallbackInfo& LoginCallbackInfo,
	                                    FLatentActionInfo LatentInfo);

	/**
	 * https://dev.epicgames.com/docs/zh-Hans/game-services/connect/connect-reference#validate-id-tokens-on-backend-without-the-eos-sdk
	 * 
	 * @param EosProductUserId 
	 * @param JsonWebToken 
	 */
	UFUNCTION(BlueprintPure, Category = "Tauros | EOS", DisplayName="EOS Connect Copy Id Token",
		meta=(AutoCreateRefTerm="EosProductUserId"))
	void K2_Eos_Connect_CopyIdToken(const FString& EosProductUserId, FString& JsonWebToken) const;


	IEOSPlatformHandlePtr GetEosPlatformHandle() const;


#if 0
	UE_DEPRECATED (5, "Use Dwebble Oidc")
	UFUNCTION (BlueprintCallable)
	void Eos_OidcAuthCode_Authorize_Old(const ULocalPlayer* LocalPlayer, const FString& Issuer);
#endif

protected:
	FTSTicker::FDelegateHandle TickHandle;

	struct FOnlineServicesInfo
	{
		UE::Online::IOnlineServicesPtr OnlineServices = nullptr;

		void Reset()
		{
			OnlineServices.Reset();
		}
	};

	FOnlineServicesInfo OnlineServicesInfo;

	// TOptional<uint32> Oidc_LoopbackPort = {19654};
};


namespace Tauros
{
}
