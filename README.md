# Run Sackboy Run

[![CI](https://github.com/MattFor/run-sackboy-run/actions/workflows/ci.yml/badge.svg)](https://github.com/MattFor/run-sackboy-run/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
![|](https://img.shields.io/badge/-6e7681?style=flat)
[![Discord](https://img.shields.io/badge/Discord-5865F2?logo=discord&logoColor=white)](https://discord.gg/T2yNra8A9x)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-FF5E5B?logo=kofi&logoColor=white)](https://ko-fi.com/mattfor)

Rebuild Run Sackboy! Run! from the player's own copy as one app for 64-bit Android phones.

![Four views of the game at the shape of a phone screen: the title page, a run, the sticker album and the shop](docs/images/showcase.png)

The game is by [Firesprite](https://firesprite.com) and [PlayStation Mobile](https://www.playstation.com). It left Google Play and has only 32-bit code, which new phones do not run. This recipe builds on [run-sackboy-run-arm64](https://github.com/KLM-corporation/run-sackboy-run-arm64) by [KLM-corporation](https://github.com/KLM-corporation), which runs that code on a 64-bit phone.

## Features

- A patcher app makes the game on the phone from the player's own copy. It needs no computer.
- One APK holds the game and its data. There are no OBB files to copy.
- The picture fills the whole screen, also beside the camera.
- The dash works with a short, slow or quick swipe.
- The store works offline. No offers open by themselves.
- Choose the player name that the game shows.
- Hold the icon of the game for **Back up save** and **Restore save**.
- A new build installs over the old one and keeps the progress.

## Requirements

- The player's own `com.playstation.runsackboyrun` 1.0.4 and its two OBB files
- An ARM64 phone with Android 12 or newer. The patcher app needs Android 13.

To build on a computer:

- Linux with `git`, `unzip`, `python3` and JDK 17
- Android SDK: platform 35, build-tools 36.0.0, CMake 3.22.1 and NDK r27

## Install

Download [run-sackboy-run-patcher.apk](https://github.com/MattFor/run-sackboy-run/releases/latest/download/run-sackboy-run-patcher.apk) and open it on the phone. It holds no file of the game: it asks for the original APK and its two OBB files, builds the game and hands it to Android's installer. Keep the app, because it has the signing key for updates. **Clear storage** also deletes the key.

To build on a computer:

```sh
git clone https://github.com/MattFor/run-sackboy-run
cd run-sackboy-run
./install
```

`./install` links `run-sackboy-run-build` into `~/.local/bin`. Keep the clone: the link points into it.

## Usage

```sh
export ANDROID_HOME=~/Android/Sdk
run-sackboy-run-build com.playstation.runsackboyrun_1.0.4.apk obb-folder run-sackboy-run.apk
adb install -r run-sackboy-run.apk
```

The APK holds the game, so keep it private. [docs/details.md](docs/details.md) has the checksums of the original files, the options and what the recipe changes.

## Removal

```sh
./install --remove
```

This removes the link. The signing key stays in `~/.local/share/run-sackboy-run-tools`, and the build folder in `~/.cache/run-sackboy-run-tools`.

## License

MIT, see [LICENSE](LICENSE). By [MattFor](https://github.com/MattFor).
