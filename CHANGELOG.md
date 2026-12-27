# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.0] - 03:48 CET 27-12-2026

### Added

- `run-sackboy-run-patcher.apk` makes the game on the phone from the player's own APK and OBB files, signs it with a key that stays on the phone, and starts Android's installer. The app holds no game files.
- `run-sackboy-run-build --parts` builds only the files that come from source.

### Changed

- The options have a wide button for the Ko-fi page. The small link is gone.
- Offers no longer open by themselves on the title page or after a run. A tap still opens them.

### Fixed

- The dash works with a short, slow or quick swipe.

## [1.0.0] - 07:58 CET 22-12-2026

### Added

- `run-sackboy-run-build` makes one APK for 64-bit phones from the player's own copy of Run Sackboy! Run! 1.0.4. The game data is inside, so there are no OBB files to copy.
- The picture fills the whole screen, also beside the camera.
- The store works offline and costs nothing, because the publisher closed it.
- **Player name** in the options, on the start screen and on the results. The game shows this name in place of `Me`.
- Hold the icon of the game for **Back up save** and **Restore save**.
- The options and the credits show `MattFor Edition` and its version.
- POSIX `install` script.

[1.1.0]: https://github.com/MattFor/run-sackboy-run/releases/tag/v1.1.0
[1.0.0]: https://github.com/MattFor/run-sackboy-run/releases/tag/v1.0.0
