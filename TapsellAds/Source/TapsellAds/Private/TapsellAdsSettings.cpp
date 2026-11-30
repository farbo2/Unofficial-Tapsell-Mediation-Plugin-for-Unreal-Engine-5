#include "TapsellAdsSettings.h"

UTapsellAdsSettings::UTapsellAdsSettings()
	: SdkVersion(TEXT("1.4.0-alpha05"))
	, bAutoInitialize(true)
	, InitTimeoutSeconds(10.f)
	, bVerboseLogging(false)
	, bSimulateWhenNotOnDevice(true)
	, SimulatedLatency(0.4f)
	, bEnableAdMob(false)
	, AdMobAppId(TEXT("ca-app-pub-3940256099942544~3347511713"))
	, bEnableUnityAds(false)
	, bEnableFyber(false)
	, bEnableAppLovin(false)
	, bEnableIronSource(false)
	, bEnableLiftoff(false)
	, bEnableMintegral(false)
	, bEnableYandex(false)
	, bEnableWortise(false)
	, bEnableChartboost(false)
{
}
