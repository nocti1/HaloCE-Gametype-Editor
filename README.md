<p align="center">
    <img src="Assets/Banner.png" alt="HaloCE Gametype Editor">
</p>
<p align="center">
    <img src="Assets/Subtitle.svg" alt="A fully-featured gametype editor for Halo Custom Edition and Halo: Combat Evolved.">
</p>

This tool was created to edit the native gametype format for Halo (blam.lst) with greater ease and flexibility; It allows for custom values to be set, as well as bypassing some issues present saving gametypes in certain versions of the game.

HaloCE Gametype Editor allows values to be set for all known properties, including setting values outside of the original ranges available in-game. Some things outside of these ranges will work fine, but some may have unintended consequnces.

### <img src="Assets/Icon.png" width="18px" height="20px"><img src="Assets/Features.svg" hspace="8px" alt="Features">
- Edit gametypes with a familiar interface that follows the game's own menus
- Both Halo Custom Edition and Halo: Combat Evolved gametypes supported: the game is detected when a gametype is opened, gametype conversion is also supported
- Set custom values for any property in the Advanced tab, which lists every property in file order along with its offset in blam.lst
- Details page with information for each property
- Valid checksum (CRC) recalculation, which also repairs modified/broken gametypes
- Automatic gametype backup
- Automatic update checking
- 7 different themes

### <img src="Assets/Icon.png" width="20px" height="20px"><img src="Assets/StructDifferences.svg" hspace="8px" alt="Struct Differences">
- The two games use the same settings but store them differently in places in blam.lst, so gametypes made for one are not compatible in the other
- The editor detects which game a gametype is for when you open it, and is shown in the Game dropdown at the top of the Advanced tab
- Change the Game dropdown to convert the gametype to the other game, or click Save As then choose the other game from the list in the file save dialog
- Halo Custom Edition may have been intended to support more gametype customisation at some stage (e.g. Force Flag Reset for Single Flag CTF games, which has a `[TODO]` label in-game and functionality is left unfinished)

```mermaid
%%{init: {"theme": "base", "themeVariables": {"primaryColor": "#0b1e3d", "primaryTextColor": "#ffffff", "primaryBorderColor": "#51a9ff", "lineColor": "#51a9ff", "secondaryColor": "#12305c", "tertiaryColor": "#081528", "clusterBkg": "#081528", "clusterBorder": "#51a9ff", "titleColor": "#51a9ff", "edgeLabelBackground": "#081528", "fontFamily": "Interstate, Segoe UI, Arial, sans-serif"}}}%%
flowchart TB
    subgraph CE["Halo Custom Edition"]
        direction LR
        A1["0x00 – 0x7B<br>Shared settings"]
        A2["0x7C – 0x9B<br>Unused<br>(Combat Evolved's area)"]
        A3["0x9C – 0xD7<br>Game mode settings<br>(unused from 0xB8)"]
        A4["0xD8<br>Checksum"]
        A1 --- A2 --- A3 --- A4
    end
    subgraph PC["Halo: Combat Evolved"]
        direction LR
        B1["0x00 – 0x7B<br>Shared settings"]
        B2["0x7C – 0x97<br>Game mode settings<br>(same layout, 0x20 earlier)"]
        B3["0x98<br>Checksum"]
        B4["0x9C – 0xDB<br>Unused<br>(Custom Edition's area)"]
        B1 --- B2 --- B3 --- B4
    end
    CE ~~~ PC
```

### <img src="Assets/Icon.png" width="20px" height="20px"><img src="Assets/BugFixes.svg" hspace="8px" alt="Bug Fixes">
Bugs and quirks in Halo Custom Edition's own gametype menus that this editor works around:
- **Capture The Flag: Score Limit:** the in-game Force Flag Reset option does not save its own setting; it overwrites the Captures To Win instead (1 when set to No, 3 when set to Yes), so a Capture The Flag gametype made in-game ends after 1 or 3 captures no matter what you pick
- **Capture The Flag: Time Limit:** the in-game Time limit option for Capture The Flag does not save what you choose (e.g. choosing None saves 20 minutes, choosing 15 minutes saves 30 minutes)
- **Capture The Flag: Force Flag Reset:** the option is unfinished in-game and shows a `[TODO]` label, it was indended to control whether teams swap offense and defense when the Single Flag timer runs out (immediately/after a period of the flag being idle), but it does nothing
- **Capture The Flag: Gametype saved with no Time Limit:** when a CTF gametype that actually has no time limit is opened in the game's own editor, Captures to win shows `<missing string>`
- **Settings shared between game modes:** each game mode reuses the same few fields for different things (e.g. the Single Flag timer in CTF is Speed With Ball in Oddball, and Team scoring in Race), so changing a gametype's mode can leave a value behind that the new mode has no option for - In the Normal tab, these are marked with `(custom)` so they can be spotted and corrected
- **Invalid checksums:** a gametype changed by hand (or by a primitive tool) keeps its old checksum (CRC); the editor writes a correct one on every save
- **Gametypes from the other game:** a gametype saved by Halo: Combat Evolved keeps its game mode settings in a different place to Halo Custom Edition (and the reverse), the editor reads either and saves a clean copy for the game you choose

### <img src="Assets/Icon.png" width="20px" height="20px"><img src="Assets/Requirements.svg" hspace="8px" alt="Requirements">
- Windows 10 21H2 or later
- [.NET Framework 4.7.2 runtime](https://dotnet.microsoft.com/en-us/download/dotnet-framework/thank-you/net472-web-installer)

Developed with Halo Custom Edition 1.00.10.0621, but generated gametypes work with other versions too.

### <img src="Assets/Icon.png" width="20px" height="20px"><img src="Assets/GettingStarted.svg" hspace="8px" alt="Getting Started">
- Ensure requirements above are fulfilled
- Before you begin, please make sure you have at least 1 gametype saved in your Halo save game folder (usually located in `C:\Users\User\Documents\My Games\Halo CE` for Custom Edition, or `C:\Users\User\Documents\My Games\Halo` for Combat Evolved
- [Download the latest version of HaloCE Gametype Editor from GitHub releases](https://github.com/nocti1/HaloCE-Gametype-Editor/releases/latest)
- Run `HaloCE Gametype Editor.exe` and click Open to load your gametype's blam.lst file
- Edit the gametype to your desired configuration
- Once you've finished editing, you can click Save to save to the current gametype file, or Save As to save it to another file/game

### <img src="Assets/Icon.png" width="20px" height="20px"><img src="Assets/Interface.svg" hspace="10px" alt="Interface">

**Normal interface:** Edit gametypes with an interface similar to the original game's menus.

<img src="Assets/Normal.png" alt="Normal interface">

**Advanced interface:** Edit any value directly by double-clicking a property (or pressing Enter) to change it; the Details box explains the selected property.

<img src="Assets/Advanced.png" alt="Advanced interface">

**Settings tab:** View information, change settings, check for updates.

<img src="Assets/Settings.png" alt="Settings tab">



### <img src="Assets/Icon.png" width="20px" height="20px"><img src="Assets/Feedback.svg" hspace="10px" alt="Feedback">
Feel free to get in touch if you have any feedback, issues, testing information, etc:
- Message me on Invid.au: `noctilucent`
- Message me on Discord: `nocti1`
- Send me an Email: `noctilucent@invid.au`
- [Raise an issue on GitHub](https://github.com/nocti1/HaloCE-Gametype-Editor/issues/new)

###### <sub>Thanks to Kybo_Ren, ZiON, Thomas K, and Chronocide for their work past work.</sub>