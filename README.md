# Outfit Gallery Plus 1.1 — R2 source

Unofficial Skyrim Special Edition modification of [Outfit Gallery 2.6.10](https://github.com/nagyosamu2-oss/OutfitGallery/tree/c89d4f4edf80319f393a33a1e94b9ce58d74dec2). [Nexus Mods 205632](https://www.nexusmods.com/skyrimspecialedition/mods/205632?tab=files) · File 867778.

## Review the changes

[Download the complete corresponding source](OGPlus-1.1-Source-R2.zip) and extract it. The project root is the **Source** folder inside that archive. The individual C++ files here are copies of the changed and added files for browser review. Use the archive for the complete build, including dependencies.

- [Plugin selection](PlusScope.h) and [persistence and categorization](GalleryPlus.h)
- [Outfit editor UI](ClothingEditorUI.inc) and [query filtering](TryOnCustomization.inc)
- [Build notes](BUILD-PLUS.md)

The December 26, 2026 changes add body-slot filters, multi-plugin selections saved across sessions, paging, individual favorites, optional name mapping and Chinese UI controls. OpenAI Codex generated the added code and documentation from user requirements. R2 repackages the same DLL without a redundant nested dependency archive. No game assets, personal plugin mappings or translation pack are included.

## Build on Windows x64

1. Install Visual Studio 2022 Build Tools with MSVC v143 (14.44), Windows SDK 10.0.22621, CMake 3.24+ and Ninja.
2. Extract the source archive to a short writable path. Open Command Prompt in the extracted Source folder. If necessary, adjust the path to VsDevCmd.bat in build.cmd.
3. Run `build.cmd OutfitGallery`. The Release output is `b/bin/OutfitGallery.dll`. Logs are written to config.log and build.log. The bundled CommonLibSSE-NG 10.1.0 source is under lib. Other build dependencies are under deps.

## SHA-256 of distributed files

- Nexus R2 archive (867778) — `1a6b5808b70a28e63614727e8309fb98dc169a39f966d8f93f78421879ab9a28`
- Source R2 archive — `debf3737fd86866ee528916c8cd31e9db7f42ac347b574d41041a8850be9f1f3`
- Distributed DLL — `924ca305c07495e99ad5b1baa82b7ece71e06b1cc6c79810c1000f41389c8017`

## License

Copyright in the original work remains with the Outfit Gallery contributors. Distributed under [GNU GPL version 3](LICENSE.txt) without warranty. Third-party terms and notices are included in the source archive. This is an independent modification, not an official upstream release.
