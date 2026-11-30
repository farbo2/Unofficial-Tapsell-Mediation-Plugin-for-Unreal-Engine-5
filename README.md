# Tapsell Ads for Unreal Engine 5

An **unofficial community plugin** that integrates the [Tapsell Mediation SDK](https://tapsell.ir/) into Unreal Engine projects on Android. It provides a Blueprint-friendly API for requesting and displaying ads, receiving ad events, and optionally enabling mediation adapters for third-party ad networks.

The plugin is designed to keep the ad workflow accessible from Unreal Engine Blueprints while handling the Android SDK integration through a Java bridge.

## Features

- **Full-screen ads:** Interstitial, Rewarded, and App Open.
- **Banner ads:** Multiple standard sizes, adaptive size, and configurable screen position.
- **Blueprint integration:** Request, show, hide, and destroy ads, with Blueprint-assignable callbacks.
- **Initialization control:** Automatic initialization or manual initialization after your consent flow.
- **Consent API:** Pass the user's consent state to the Tapsell SDK.
- **Optional mediation adapters:** Google AdMob, Unity Ads, Fyber, AppLovin, ironSource, Liftoff, Mintegral, Yandex, Wortise, and Chartboost.
- **Editor/desktop simulation:** Exercise ad-flow logic without running the Android SDK.

## Video tutorial

Watch the YouTube tutorial for a walkthrough of implementing Tapsell ads in Unreal Engine:

<a href="https://youtu.be/cjF-b1CdvOg"><img src="https://img.youtube.com/vi/cjF-b1CdvOg/maxresdefault.jpg" alt="Tapsell Ads for Unreal Engine 5 - Implementation Tutorial" width="100%" /></a>

[Watch the implementation tutorial on YouTube](https://youtu.be/cjF-b1CdvOg)

## Supported mediation adapters

The plugin can add the following Tapsell mediation adapter dependencies to the Android Gradle build:

| Ad network | Project setting |
| --- | --- |
| Google AdMob | `Enable AdMob` |
| Unity Ads | `Enable Unity Ads` |
| Fyber | `Enable Fyber` |
| AppLovin | `Enable AppLovin` |
| ironSource | `Enable ironSource` |
| Liftoff | `Enable Liftoff` |
| Mintegral | `Enable Mintegral` |
| Yandex | `Enable Yandex` |
| Wortise | `Enable Wortise` |
| Chartboost | `Enable Chartboost` |

All adapters are **optional** and disabled by default. Enable the networks you intend to use in **Project Settings → Plugins → Tapsell Ads → Adapters**. The plugin adds the corresponding Tapsell mediation adapter dependency during packaging. Mintegral and Wortise each require an additional Maven repository, while Chartboost requires three additional Maven repositories.

Enabling an adapter adds its SDK dependency to the Android project. It does not, by itself, configure your ad-network accounts, create placements, or guarantee that an ad will be served. Complete any required setup in the relevant Tapsell and ad-network dashboards, and verify each network with the SDK versions and accounts used by your project.

### AdMob configuration

When AdMob is enabled, the plugin adds the required AdMob App ID manifest placeholder. The default value is Google's public test App ID:

`ca-app-pub-3940256099942544~3347511713`

Replace it with your own AdMob App ID before releasing your application. The plugin also adds the Android advertising ID permission (`com.google.android.gms.permission.AD_ID`); review your app's advertising ID usage and complete any declarations required by your distribution platform.

### Fyber permissions

The current Fyber adapter integration also adds location and external-storage permissions to the Android manifest. Review the permissions in the packaged manifest and make sure they are appropriate for your application and distribution requirements.

## Compatibility

| Component | Version / support |
| --- | --- |
| Unreal Engine | 5.8 |
| Real ad integration | Android |
| Default Tapsell Mediation SDK | `1.4.0-alpha05` |
| Windows, macOS, Linux, and Editor | Simulated callbacks only, when simulation is enabled |

The SDK version can be changed in **Project Settings → Plugins → Tapsell Ads → SDK Version**. The default is an alpha release, so SDK APIs and behavior may change. The plugin resolves the SDK and enabled adapter artifacts through Gradle; they are not bundled in this repository. Your build environment must be able to access the required Maven repositories.

## Installation

1. Copy the `TapsellAds` folder into your Unreal project's `Plugins` directory:

   ```text
   YourProject/
   └── Plugins/
       └── TapsellAds/
   ```

2. Open the project in Unreal Engine and allow the plugin to compile if prompted.
3. Go to **Edit → Project Settings → Plugins → Tapsell Ads**.
4. Enter your Tapsell **App Key**.
5. Configure the SDK version and enable the mediation adapters your project needs.
6. Package and run the project on an Android device.

If the plugin does not appear, close the editor, regenerate project files if applicable, and reopen the project.

## Configuration

Find the plugin settings under **Project Settings → Plugins → Tapsell Ads**.

### Tapsell settings

| Setting | Description |
| --- | --- |
| App Key | Application key from your Tapsell panel. |
| SDK Version | Maven version used for the Tapsell SDK and mediation adapter artifacts. Defaults to `1.4.0-alpha05`. |
| Auto Initialize | Initializes the SDK when the Game Instance subsystem starts. Enabled by default. |
| Init Timeout Seconds | Time to wait for initialization confirmation before reporting a timeout. Minimum: 2 seconds. |
| Verbose Logging | Enables additional plugin and Java bridge logs. Warnings and errors are logged regardless. |

### Simulation settings

| Setting | Description |
| --- | --- |
| Simulate When Not On Device | Generates simulated callbacks on non-Android platforms. Enabled by default. |
| Simulated Latency | Delay before simulated callbacks are dispatched. |

### Adapter settings

Each adapter has an enable/disable setting. All are disabled by default. AdMob also has an **AdMob App ID** setting, which is only relevant when AdMob is enabled.

When **Auto Initialize** is disabled, call `Initialize Tapsell` yourself. This is useful when you need to wait until your application's consent flow has completed before initializing the SDK.

## Blueprint API

Get the **Tapsell Ads Subsystem** from the Game Instance. With automatic initialization enabled, wait for `On Initialized` before requesting ads.

### Initialization and consent

| Function / event | Purpose |
| --- | --- |
| `Initialize Tapsell` | Starts SDK initialization. Can be called again after a failure to retry. |
| `Is Tapsell Initialized` | Returns whether initialization has completed successfully. |
| `Set User Consent` | Passes the consent value to the Tapsell SDK. |
| `On Initialized` | Broadcast when the SDK confirms successful initialization. |
| `On Initialization Failed` | Broadcast when initialization fails or the configured timeout expires. Includes an error message. |

### Full-screen ads

Supported ad types:

- `Interstitial`
- `Rewarded`
- `AppOpen`

Typical flow:

1. Wait for `On Initialized`.
2. Call `Request Ad` with the ad type and its Tapsell Zone ID.
3. Handle `On Request Succeeded` and save the returned Ad ID.
4. Call `Show Ad` with the same ad type and Ad ID.
5. Handle impression, click, close, failure, and reward events as needed.

Each returned Ad ID is intended to be shown once. Request another ad after the current ad has closed.

### Banner ads

Typical flow:

1. Call `Request Banner` with the Zone ID and desired banner size.
2. Handle `On Banner Request Succeeded` and save the returned Ad ID.
3. Call `Show Banner` with the Ad ID and desired screen position.
4. Use `Set Banner Visible` to hide or show the banner without destroying it.
5. Call `Destroy Banner` when the banner is no longer needed.

Available sizes:

- `Banner_300x50`
- `Banner_320x50`
- `Banner_320x90`
- `Banner_320x100`
- `Banner_250x250`
- `Banner_300x250`
- `Banner_468x60`
- `Banner_728x90`
- `Banner_160x600`
- `Adaptive`

Available positions:

- `Top`
- `Bottom`
- `TopLeft`
- `TopRight`
- `BottomLeft`
- `BottomRight`
- `Center`

The plugin removes its banner views and asks the SDK to destroy active banners when the Android Activity is detached. Test banner behavior across app pause/resume and Activity recreation in your target project.

## Events

The subsystem exposes the following Blueprint-assignable events:

| Event | Description |
| --- | --- |
| `On Initialized` | SDK initialization completed successfully. |
| `On Initialization Failed` | Initialization failed or timed out. Includes an error message. |
| `On Request Succeeded` | A full-screen or banner request succeeded. Includes ad type (for full-screen ads), Zone ID, and Ad ID. |
| `On Request Failed` | A full-screen or banner request failed. Includes ad type (for full-screen ads), Zone ID, and an error message. |
| `On Ad Impression` | A full-screen ad impression was reported. |
| `On Ad Clicked` | A full-screen ad click was reported. |
| `On Ad Closed` | A full-screen ad closed. Includes its completion state. |
| `On Ad Failed` | Showing a full-screen ad failed. Includes an error message. |
| `On Rewarded` | A rewarded ad reported that the reward was earned. |
| `On Banner Request Succeeded` | A banner request succeeded. Includes Zone ID and Ad ID. |
| `On Banner Request Failed` | A banner request failed. Includes Zone ID and an error message. |
| `On Banner Impression` | A banner impression was reported. |
| `On Banner Clicked` | A banner click was reported. |
| `On Banner Failed` | Showing a banner failed. Includes Ad ID and an error message. |

`On Ad Closed` uses these completion states:

- `Completed`
- `Skipped`
- `Unknown`

Native SDK events are dispatched to the Unreal Game Thread before Blueprint delegates are broadcast.

## Platform simulation

Real Tapsell ads are supported on Android only. On other platforms, enable **Simulate When Not On Device** to test your application's ad flow in the Editor or desktop builds.

Simulation generates placeholder request IDs and simulated callbacks. It does **not** display ads, validate Zone IDs, contact mediation networks, or verify your Tapsell or ad-network account configuration.

## Android build notes

- Gradle downloads the Tapsell SDK and enabled mediation adapters from their Maven repositories during the Android build.
- The default Tapsell Maven repository is `https://maven.tapsell.ir`.
- Enabling Mintegral adds `https://dl-maven-android.mintegral.com/repository/mbridge_android_sdk_oversea`.
- The plugin adds `com.google.android.gms.permission.AD_ID` to the Android manifest.
- The plugin sets Tapsell mediation auto-initialization to `false`; initialization is controlled through the plugin's initialization flow.
- Ensure the App Key and Zone IDs belong to the application configured in your Tapsell account.
- Check the final merged Android manifest when enabling adapters that add permissions or manifest entries.
- `Set User Consent`, `Set Banner Visible`, and `Destroy Banner` do not expose Blueprint completion events. Java-side exceptions are written to Android logcat.
- Enable **Verbose Logging** when diagnosing initialization or ad callback issues. The Java bridge uses the `TapsellBridge` log tag.

## Troubleshooting

**The plugin does not appear in Unreal Engine**

- Confirm that the `TapsellAds` folder is inside your project's `Plugins` directory.
- Close the editor, regenerate project files if applicable, and reopen the project.
- Check the Unreal build output for compilation errors.

**Android packaging fails while resolving dependencies**

- Confirm that the build machine can access `maven.tapsell.ir`.
- If Mintegral is enabled, confirm access to `https://dl-maven-android.mintegral.com/repository/mbridge_android_sdk_oversea`.
- If Wortise is enabled, confirm access to `https://maven.wortise.com/artifactory/public`.
- If Chartboost is enabled, confirm access to its Maven repositories: `https://cboost.jfrog.io/artifactory/chartboost-mediation`, `https://cboost.jfrog.io/artifactory/chartboost-ads`, and `https://cboost.jfrog.io/artifactory/chartboost-core`.
- Check that the configured SDK version and enabled adapter artifacts are available.

**Initialization fails**

- Confirm that the App Key is set correctly in Project Settings.
- Enable Verbose Logging and inspect Android logcat.
- Confirm that the configured SDK version is available and that the device has the required network access.

**Ad requests fail**

- Make sure initialization completed before requesting an ad.
- Verify that the Zone ID belongs to the correct application and ad format in your Tapsell panel.
- Inspect `On Request Failed` and Android logcat for the reported error.

**No ads appear outside Android**

- This is expected. Simulation tests callback flow only and does not render ads or contact ad networks.

## Contributing and issue reports

Bug reports, compatibility feedback, and contributions are welcome. When reporting an issue, include:

- Unreal Engine version
- Android version and device model
- Tapsell SDK version configured in Project Settings
- Enabled mediation adapters
- Relevant Unreal build output and Android logcat messages

Do not include private App Keys, AdMob App IDs tied to production accounts, or other credentials in public issue reports.

## License

The plugin source code is distributed under the [MIT License](LICENSE).

The Tapsell SDK, mediation adapters, and third-party network SDKs are separate third-party components and remain subject to their respective licenses and terms.
