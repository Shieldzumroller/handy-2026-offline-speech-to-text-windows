<p align="center"><img src="screenshots/logo.png" alt="Handy 2026 logo" width="96"></p>
<h1 align="center">Handy 2026</h1>
<p align="center">Push-to-talk dictation that runs fully offline: press a shortcut, speak, and the transcript is pasted into whatever app you are typing in</p>
<p align="center"><b>Handy 2026 0.10.3 — free download for Windows 10/11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.10.3-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_handy-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Handy is an open-source desktop speech-to-text application built by CJ Pais (cjpais/Handy on GitHub, about 44.1k stars and 4.3k forks at the time of writing and repository created in February 2025). It is a single-purpose tool: you hold a keyboard shortcut, say what you need, let go, and the text lands in the field you were typing in. Everything runs on your own machine, so no audio leaves the computer.

Under the hood Handy is a Tauri v2 shell around transcribe-cpp. Voice activity is trimmed with Silero VAD before anything is decoded, then the audio goes through whichever model you picked: Whisper ggml models (Small 487 MB, Medium 492 MB, Turbo 1.6 GB, Large 1.1 GB) with GPU acceleration where the platform offers it, or Parakeet V3, a CPU-optimised model with automatic language detection. Version 0.10.0 added audio file transcription and auto language detection across all models, and 0.10.3 ships the Cohere 2.0 model line. The 0.9.x series introduced the streaming overlay and the shortcut behaviour settings.

This page covers the Windows build: the x64 installer attached to release v0.10.3 (published 7 December 2026, around 17.2 MB, code-signed through Azure Trusted Signing), the model download sizes, the MSI alternative, running it next to administrator apps, and the first-run setup. Screenshots are from the project's own release notes.

## Screenshots

![Handy 0.10.3 model picker in Settings with the Change languages and Live preview buttons, Whisper and Parakeet models on this computer with size and speed columns, and the Translate tab](screenshots/handy-2026-1.jpg)

![Handy shortcut settings showing Shortcut Behavior on Auto with Hold, Cancel Shortcut, Microphone and Toggle, Mute While Recording options](screenshots/handy-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_handy-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Hold, tap or both:** The default Windows shortcut is Ctrl+Space and its behaviour defaults to hold-or-toggle: a quick tap stops and starts recording, holding records until you let go, and the Shortcut Behavior dropdown offers Auto, Hold and Toggle. Bindings are rebindable and there is a separate cancel shortcut.
- **Two model families in one picker:** Settings > Models lists everything that can run locally with sizes, speed ratings and a language summary, plus a Live preview button. Whisper models cover the classic accuracy tiers; Parakeet models are the fast CPU-friendly path, including Parakeet V3 with automatic language detection and Cohere Transcribe.
- **Local by default:** Audio is captured locally, trimmed by Silero VAD, decoded by transcribe-cpp on the same machine and stored in a local SQLite history database. Nothing is uploaded unless you enable post-processing, which is off by default and ships with profiles for OpenAI, Z.AI and OpenRouter.
- **Transcribe files, not just the mic:** The Transcribe File button accepts recordings and long audio is chunked automatically. Results land in History next to the dictations, and a Recordings Folder button opens the working files.
- **Streaming overlay and history:** A floating overlay shows text as it is being written while you speak, and the History view keeps every transcript with its timestamp so a missed paste is easy to recover.
- **Dictionary, languages and translation:** A custom dictionary corrects product names and jargon, per-language settings control auto detection, and a Translate to English toggle turns dictated speech into English text. Language and model are switched straight from the picker.
- **Automation hooks:** Command-line flags such as --toggle-transcription, --toggle-post-process, --cancel, --start-hidden, --no-tray and --debug drive a running instance, which is how you wire Handy into Rainmeter, AutoHotkey or a Stream Deck. Ctrl+Shift+D opens the debug panel.
- **Bring your own models:** Drop Whisper GGML .bin files or GGUF models into %APPDATA%\com.pais.handy\models and restart; Handy lists them as Custom Models. Files already in the shared Hugging Face cache are picked up too.

## What's new in 0.10.3

- **Hold, tap or both**
- **Two model families in one picker**
- **Local by default**
- **Transcribe files, not just the mic**

## How to install

1. Download Handy_0.10.3_x64-setup.exe from the v0.10.3 release on GitHub (or the 31.4 MB MSI if you deploy through Group Policy) and run it. No Python, no CUDA toolkit and no Visual C++ redistributable dance: the Tauri build is self-contained.
2. Launch Handy and allow microphone access. The onboarding flow walks through your shortcut and model; the Windows defaults are Ctrl+Space for plain dictation and Ctrl+Shift+Space for dictation with post-processing, and shortcut behaviour starts on Auto (hold or toggle).
3. Open Settings > Models and pick a model. Parakeet V3 or Whisper Small on a laptop, Turbo or Large if you have a GPU. The download is roughly 487 MB to 1.6 GB depending on the choice, and the model loads once and stays resident.
4. Click into any text field, hold the shortcut, speak, then release. Handy trims silence with VAD, transcribes locally, pastes the text and keeps a copy in History.
5. For longer recordings use Transcribe File in the main window; for automation call handy.exe --toggle-transcription from a hotkey script or run it with --start-hidden at login.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. The release also publishes an arm64 build for Windows on Arm | Windows 11 x64 with the Handy_0.10.3_x64-setup.exe installer |
| Installer | Two Windows packages per release: the NSIS installer at 17.2 MB and the MSI at 32.9 MB, both signed. A winget manifest exists as cjpais.Handy but is maintained outside the project | The NSIS setup from the GitHub release page, which picks the install location |
| Speech model | Models are not bundled. Whisper Small is 487 MB, Medium 492 MB, Turbo 1.6 GB, Large 1.1 GB; Parakeet Unified EN 0.6B Q8_0 is 731 MB. Handy downloads the selected one on first use, or you can drop the file into the models folder | Parakeet V3 or Whisper Small for laptops, Turbo or Large when accuracy matters more than speed |
| Memory and disk | The project does not publish a hard RAM floor. Budget the model size above for disk plus room for the transcript database; near 2 GB of free space covers the app with two models | 8 GB of RAM for Turbo or Large, 4 GB is workable with Small or Parakeet on CPU |
| GPU | GPU acceleration is used when the platform build exposes it, otherwise transcription falls back to CPU. Parakeet V3 is the model the project recommends for CPU-only machines | Any modern GPU for Whisper Turbo or Large, Parakeet V3 on integrated graphics |
| Permissions | Windows microphone access and nothing else. Text is pasted with the clipboard method, which restores your previous clipboard afterwards. The default installer installs per user, and dictation needs no elevated rights of its own | Run Handy at the same privilege level as the app you dictate into |

## Compatibility

- Windows 10 and Windows 11 x64 with the NSIS installer or the MSI; Windows on Arm uses the arm64 build from the same release
- winget install cjpais.Handy is available, though the manifest is community-maintained
- Handy cannot paste into applications running as administrator unless Handy itself is started as administrator; the transcript is still saved in History
- The transcription hook for rewriting text before pasting is documented for macOS and Linux only
- Tray icon, start-hidden and no-tray flags make it workable on machines where only a keyboard shortcut should be visible

## FAQ

<details>
<summary>Is Handy really free?</summary>

Yes. The source is public on GitHub under an open source license, there is no account, subscription or telemetry server, and the speech models are downloaded from the project's blob storage or Hugging Face. Donations and GitHub Sponsors are optional.

</details>

<details>
<summary>Does it work without internet?</summary>

After the model download, yes. Capture, VAD, transcription and history are all local. The only network calls are the model download, update checks and any post-processing endpoint you configure yourself.

</details>

<details>
<summary>Which model should I pick?</summary>

Parakeet V3 if you are on CPU or want automatic language detection, Whisper Small for a small offline footprint, Turbo or Large when you have a discrete GPU and want the best accuracy. All of them can be swapped from the model picker without reinstalling.

</details>

<details>
<summary>Why does the shortcut not work in some apps?</summary>

On Windows, apps running elevated cannot receive simulated input from a non-elevated process. Start Handy as administrator to dictate into them. On macOS the fn or Globe key only works on Apple keyboards because Apple reports it through a vendor-specific HID usage.

</details>

<details>
<summary>Where are transcripts and models stored?</summary>

Under %APPDATA%\com.pais.handy\ on Windows. The models folder inside it holds .bin and .gguf files, and the history database sits alongside the app settings.

</details>

<details>
<summary>Can I install models by hand?</summary>

Yes. Put the .bin or .gguf file in the models directory, restart Handy and it appears under Downloaded or Custom Models. This is the documented workaround for proxies and restricted networks.

</details>

<details>
<summary>What is new in 0.10.3?</summary>

It is a bugfix release over 0.10.2 with the Cohere 2.0 model line: tray icon and cold-start remote-control fixes, a transcribe-cpp bump, WASAPI buffer fallback on Windows, and translated labels on the recording overlay.

</details>

<details>
<summary>Does it paste into terminals and remote sessions?</summary>

It pastes into anything that accepts clipboard input. In RDP or VM sessions the paste travels over the shared clipboard and can lag behind Handy's clipboard restore; if the text does not arrive, it is still in History and can be copied from there.

</details>

<details>
<summary>Where can I download Handy 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Handy 2026 0.10.3 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: handy 2026 free download, handy 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_handy-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


*Search tags: handy 2026 · handy 2026 free download · handy 2026 full version · handy 2026 offline installer · handy 2026 windows 11 · handy 2026 windows 10 · handy 2026 setup · handy 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Hannah Weiss.
