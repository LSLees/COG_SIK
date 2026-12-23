<h1 align="center" id="title">Steam Integration Kit</h1>

![picture 0](images/6f3d2ad67199b30042afea1c0dc53375551cf3cbb8c2f620c176679762b7a5e3.png)  

<p id="description">SIK (Steam Integration Kit) is a plugin that enables seamless integration between Steam and Unreal Engine. The plugin is the ultimate option for steam integration for beginners, and advanced users both, as it has nodes to support both the types! </p>

- [Discord Support](https://discord.gg/betidestudio)
- [Mail Support](mailto:support@betide.studio)
- [Unreal Engine Marketplace Version](https://www.unrealengine.com/marketplace/en-US/product/steam-integration-kit)

- ✨Staring the repo is always a good thing, for us and you ;)

<h2>🚀 Setup Information</h2>

- [Building from Github](https://youtu.be/ClfForiuUeo)
- [Video Playlist](https://youtu.be/BhjRKwfacyw)
- [Documentation](https://sik.betide.studio)

<h2>🎮 Supported Versions</h2>

- Targets Unreal Engine 5.8 and 5.9. The .uplugin sets no `EngineVersion`, so neither version is excluded; build the plugin from source for the engine you use.
- Steamworks SDK differences are detected at compile time (see **Source/SteamIntegrationKit/Public/SIK_SteamCompat.h**):
  - **Music Remote**: Valve removed it in SDK 1.63. The nodes still exist but are deprecated; on newer SDKs they do nothing and return false.
  - **Request Current Stats / Cache Current Stats**: removed in SDK 1.61, because Steam now syncs stats before the game starts. On newer SDKs the nodes only report whether the user is logged on, and they no longer trigger the User Stats Received event.
  - **Set Steam Persona Name / Get Steam User Restrictions**: removed in SDK 1.62. On newer SDKs the first always fails and the second returns 0 (no known restriction).
  - **Timeline**: needs SDK 1.60 or newer.

<h2>🧐 SDK Interfaces Exposed</h2>

- Apps
- Friends
- Game Server
- Game Server Stats
- Inventory
- Input
- Matchmaking
- Matchmaking Servers
- Music
- Music Remote (SDK 1.62 and older)
- Networking
- Networking Utils
- Parties
- Remote Storage
- Screenshots
- Timeline (SDK 1.60 and newer)
- User Generated Content (UGC)
- User
- User Stats
- Utils

<h2>🛠️ Installation Steps:</h2>

- This version uses the Engine's Steam Plugin and SDK by default, so no separate Steam SDK is needed. Marketplace version uses it's own Subsystem and SDK; to build against those instead, set `bUseEngineSteam` to false in **Source/SteamIntegrationKit/SteamIntegrationKit.Build.cs**.

<h2>🍰 Contribution Guidelines:</h2>

Being a open-source project it's important for the people to contribute to the plugin. Just make sure to write clean code and include all the required headers.
  
<h2>💻 Built with</h2>

Technologies used in the project:

*   Unreal Engine
*   C++

<h2>🛡️ License:</h2>

This project is licensed under the MIT License

