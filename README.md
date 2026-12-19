# RP Soundboard
Easy to use soundboard for Teamspeak 3

A simple yet powerful soundboard that requires no complicated setup! Just install and it's ready to use. No extra tools, no fiddling with push-to-talk settings etc.
It comes with a set of predefined sounds but of course you can choose your own.

# Download and Info
- Manual downloads: https://github.com/MGraefe/RP-Soundboard/releases

# Features
- Almost any file type (mp3, mp4, wav, flac, ogg, avi, mkv, ...) is supported
- Supports playback of video files (just sound of course, this aint a video player)
- Crop sounds to play only your favorite portion of a sound
- Adjust volume gain for each sound file
- Set keyboard hotkeys for each of your buttons
- English and Simplified Chinese interface; follows the system language by default

# Language
The interface language can be changed under **Settings → Language**. A changed
language is saved immediately and is applied the next time TeamSpeak starts.
English is always available as the fallback. The choice is a local preference:
exporting and importing configurations does not include or overwrite it. See the
[translation notes](src/translations/README.md) for details about the translation
catalogs.

# Build version
Release tags use names such as `v1.5.3`. Commits after a tag keep git's
descriptive version, for example `v1.5.3-2-gd677d66`. Branches and pull
requests without any reachable tag fall back to a development version such as
`v0.0.0-dev.gd677d66`; a local `-dirty` suffix marks uncommitted changes. Set
`RPSB_BUILD_VERSION` to override the detected version. The generated version is
used both by the plugin and by the `.ts3_plugin` package name.

# Installation
## On Windows
* Simply double-click the downloaded ts3_plugin file and follow the instructions.
* If double-clicking doesn't work, you can also drag&drop the plugin file onto `package_inst.exe` in your Teamspeak installation folder
## On Linux
* Use the `package_inst` executable from your Teamspeak installation. From within the Teamspeak installation folder execute:
  ```bash
  LD_LIBRARY_PATH=.:$LD_LIBRARY_PATH ./package_inst <path-to-download>
  ```
* alternatively you can open the download with any archive manager (it's just a renamed zip file) and extract the contents of the `plugins` folder to `~/.ts3client/plugins/`
