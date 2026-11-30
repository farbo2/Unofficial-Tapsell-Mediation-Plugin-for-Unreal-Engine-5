#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "TapsellAdsSettings.generated.h"

UCLASS(Config = Engine, DefaultConfig, meta = (DisplayName = "Tapsell Ads"))
class TAPSELLADS_API UTapsellAdsSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UTapsellAdsSettings();

	virtual FName GetCategoryName() const override { return TEXT("Plugins"); }

	/** Application key from the Tapsell panel. Written into the Android manifest at build time. */
	UPROPERTY(Config, EditAnywhere, Category = "Tapsell")
	FString AppKey;

	/** Version of ir.tapsell:tapsell and the mediation adapters. Read at build time. */
	UPROPERTY(Config, EditAnywhere, Category = "Tapsell")
	FString SdkVersion;

	/** Initialize the SDK when the game instance starts. If off, call Initialize Tapsell yourself (e.g. after consent). */
	UPROPERTY(Config, EditAnywhere, Category = "Tapsell")
	bool bAutoInitialize;

	/** Seconds to wait for the SDK to confirm initialization before On Initialization Failed fires. */
	UPROPERTY(Config, EditAnywhere, Category = "Tapsell", meta = (ClampMin = "2.0"))
	float InitTimeoutSeconds;

	/** Log SDK bridge events (Android logcat tag "TapsellBridge" and LogTapsellAds). Warnings and errors are always logged. */
	UPROPERTY(Config, EditAnywhere, Category = "Tapsell")
	bool bVerboseLogging;

	/** On platforms other than Android (editor, Windows), fire fake callbacks so ad flows can be tested. */
	UPROPERTY(Config, EditAnywhere, Category = "Simulation")
	bool bSimulateWhenNotOnDevice;

	UPROPERTY(Config, EditAnywhere, Category = "Simulation", meta = (ClampMin = "0.0"))
	float SimulatedLatency;

	/** Adds the AdMob adapter to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableAdMob;

	/** AdMob App ID. The default is Google's public test ID: replace it before releasing. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters", meta = (EditCondition = "bEnableAdMob"))
	FString AdMobAppId;

	/** Adds the Unity Ads adapter to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableUnityAds;

	/** Adds the Fyber adapter to the Android build. It also adds the location and external storage permissions to the manifest. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableFyber;

	/** Adds the AppLovin adapter to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableAppLovin;

	/** Adds the ironSource adapter to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableIronSource;

	/** Adds the Liftoff adapter to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableLiftoff;

	/** Adds the Mintegral adapter and its Maven repository to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableMintegral;

	/** Adds the Yandex adapter to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableYandex;

	/** Adds the Wortise adapter and its Maven repository to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableWortise;

	/** Adds the Chartboost adapter and its Maven repositories to the Android build. */
	UPROPERTY(Config, EditAnywhere, Category = "Adapters")
	bool bEnableChartboost;
};
