<div align="center">

<img src=".github/images/android/banner.png" alt="Skylanders: Swap Force for Android" width="100%">

<p>
<a href="https://github.com/PixDel/SkylandersCoreOfLight-Android/releases"><img src=".github/images/android/get-col.png" alt="Get Core of Light for Android" width="320"></a>
</p>

<p>
<sub><a href="#getting-started">Getting started</a> · <a href="#which-disc">Which disc</a> · <a href="#on-android">On Android</a> · <a href="https://github.com/PixDel/SkylandersCoreOfLight-Android">Core of Light for Android</a> · <a href="https://github.com/PixDel/SwapForceRecomp-Android/issues">Report a problem</a></sub>
</p>

</div>

> [!NOTE]
> **Based on [SwapForceRecomp](https://github.com/tsapZ/SwapForceRecomp) by tsapZ**, the native recompilation of Skylanders: Swap Force
> for **Windows and Linux**. Playing on a PC? Get it there, or all six games at once with his
> [Skylanders: Core of Light](https://github.com/tsapZ/SkylandersCoreOfLight). This repository is an independent
> Android port of it by PixDel; the recompilation, the portal and the menus are tsapZ's work and that of the
> projects it builds on ([Credits](#credits)). Problems of the Android version belong here, not in his repository.

**Skylanders: Swap Force** (Xbox 360, 2013) on Android, natively: no emulator, the game's code recompiled for ARM64.
This port adds what Android needs: an ARM64 build, a Vulkan driver that draws the game right on Adreno GPUs,
touch controls, a settings menu made for handhelds, and the native renderer.

The game is played **through [Core of Light for Android](https://github.com/PixDel/SkylandersCoreOfLight-Android)**,
the launcher for Spyro's Adventure, Giants, Swap Force and Trap Team. There is no APK of the game itself: this
repository's [releases](../../releases) hold its package (`SwapForceRecomp-<version>-android-arm64.zip`, the recompiled
program and its libraries), and Core of Light downloads it by itself.

Nothing of the game comes with this project. You bring your own disc.

> Unofficial fan project. Not affiliated with or endorsed by Activision or Vicarious Visions.

## Getting started

1. Install **Core of Light for Android** from [its releases](https://github.com/PixDel/SkylandersCoreOfLight-Android/releases)
   and choose its install folder (the microSD card usually has the most room).
2. Tap **Swap Force** and choose your own Xbox 360 disc of it: an ISO or an unpacked folder ([which one](#which-disc)).
3. Core of Light downloads this game's package, installs it and sets up your disc. Press **A** to play.

Removing the game later (its settings, last row) keeps your Skylanders, and its saves if you like.

## Which disc

| Disc | Languages | |
|---|---|---|
| Skylanders - Swap Force (Europe) (En,De) | English, German | the disc this port is made for |
| Skylanders - Swap Force (Europe) (Es,It) | Spanish, Italian | same code: works |
| Skylanders - Swap Force (Europe) (Fr,Nl) | French, Dutch | same code: works |
| Skylanders - Swap Force (USA, Australia) (En,Fr) | English, French | same code: works |
| Skylanders - Swap Force (Latin America) (En,Es,Pt) | English, Spanish, Portuguese | same code: works |
| Skylanders - Swap Force (Russia) | Russian | another build (version 0.0.0.40): doesn't run |

The port is made for the European English / German disc (PAL, title `415608E9`). Its SHA-256 is in
[docs/game/default.xex.sha256](docs/game/default.xex.sha256); the setup, the game and the launcher
check it. Another pressing with the same code works as well: they also compare the code part of the file ([docs/game/default.xex.code](docs/game/default.xex.code)). The discs marked "same code" above were checked that way (their `default.xex`); a disc that isn't in the table and is refused is worth an issue.

## On Android

Tested on the **Ayn Thor** (Snapdragon 8 Gen 2, Adreno 740). You need a Qualcomm Snapdragon device (Adreno GPU)
with Android 10 or newer and about 8 GB for the game. The game starts with the best picture (its original scene
size, the native renderer, 30 FPS); lower the **3D picture size** in its settings if your device can't keep up.
On the Thor it played well that way, at 30 FPS, and depending on the scene even faster with the limit raised.

What is different from tsapZ's Windows version:

- **Always landscape**, the screen's own size; the game draws its 1280x720 picture by default.
- **Settings menu** (the touch Menu button, or Back+RB): made for a handheld. Graphics: **Frame
  rate** (30 or 60), **3D picture size**, **Native renderer** (NativeXRenderer, experimental),
  **Frame generation**, **Graphics driver**, sharpening, texture filtering, glow and **Menu size**.
  Left out: window size and fullscreen, monitor, VSync, render path, graphics card, HD textures,
  FXAA, mods, Discord, keyboard and mouse.
- **Portal**: the virtual portal menu (no USB portal on Android yet); on a two-screen device such as
  the Thor, Core of Light shows it on the second screen.

**Not there yet:** a real USB Portal of Power (the virtual portal menu works), GPUs other than Adreno, online play.
Nobody has played the whole game through on Android yet: please report what breaks in the
[issues](https://github.com/PixDel/SwapForceRecomp-Android/issues), with your device and settings.

## Building the package

The native build as in
[SSARecomp-Android's docs/android.md](https://github.com/PixDel/SSARecomp-Android/blob/android/docs/android.md),
then `tools/android/build.ps1 -Version <x.y.z>` writes `dist/SwapForceRecomp-<x.y.z>-android-arm64.zip` (`-Apk` still builds
a stand-alone APK for testing). tsapZ's own documentation of the game and its recompilation is in [docs/](docs/).

## Credits

- **[tsapZ](https://github.com/tsapZ)**: [SwapForceRecomp](https://github.com/tsapZ/SwapForceRecomp), the recompilation this port is
  made from, with everything that makes the game run natively.
- **Mesa's Turnip** Vulkan driver (T30 by Mr. Purple), downloaded by Core of Light for Adreno GPUs, and
  [NativeXRenderer](https://github.com/Panchovix/NativeXRenderer) by Panchovix for the native renderer.
- The banner at the top is made from morpheus284's Core of Light background (CC BY 4.0).

From tsapZ's project:

- **The players** who report bugs and bring ideas: many of them are in the games now. Who brought
  what: [Made with the players](https://tsapz.github.io/#community).
- **[GiantsRecomp](https://github.com/TheBiemGamer/GiantsRecomp)** by TheBiemGamer brought
  Skylanders Giants to PC and is the template for this project: build setup, tooling and workflow
  (MIT).
- **[ReXGlue SDK](https://github.com/rexglue/rexglue-sdk)** by Tom Clay is the recompiler and
  runtime everything here is built on. It comes from the [Xenia](https://xenia.jp) emulator (Ben
  Vanik and contributors) and is inspired by [XenonRecomp](https://github.com/hedge-dev/XenonRecomp)
  by hedge-dev. Used as a submodule, in TheBiemGamer's fork with our fixes on top; keeps
  its own license.
- **[skylanders-portal](https://github.com/TheBiemGamer/skylanders-portal)** by TheBiemGamer
  provides the portal protocol, software and USB portal, overlay and figure catalog. Submodule,
  in a fork with the shared portal and settings menus on top; keeps its own license.
- **[mitch030504](https://github.com/mitch030504)**: the native Vulkan renderer (*New Vulkan* in the settings),
  added to the SDK in [this pull request](https://github.com/tsapZ/rexglue-sdk/pull/4), with our later changes on
  top; also the Linux port.
- **[morpheus284](https://github.com/morpheus284)**: the stone frame around the menus, cut from his Core of
  Light artwork, and the banner at the top, made from it (CC BY 4.0).
- **[Laytonator2](https://github.com/Laytonator2)**: the PlayStation button prompts, drawn in the PS3's
  style (CC BY 4.0).
- **[CassetteMan897](https://github.com/CassetteMan897)**: help with the title updates.
- **[extract-xiso](https://github.com/XboxDev/extract-xiso)** is included (prebuilt, unmodified) in
  `installer/` to unpack an Xbox 360 ISO. It keeps its own license
  (`installer/extract-xiso.LICENSE.txt`).
- Figure save-data decoding builds on public reverse-engineering of the Skylanders NFC format,
  among others **[SkyReader](https://github.com/reedstrm/SkyReader)**.

Skylanders is a trademark of Activision. This project is not affiliated with or endorsed by
Activision.

## License

The code and documentation in this repository are released under the [MIT license](LICENSE). That
doesn't cover the game or its data, which you need to own and supply yourself, or the third-party
components in `thirdparty/`, which keep their own licenses.
