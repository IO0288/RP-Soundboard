# RP Soundboard translations

The English source strings are embedded in the C++ code and Qt Designer forms.
`rpsb_zh_CN.ts` contains the Simplified Chinese translations.

## Updating the translation

Use Qt 5.15's Linguist tools. From the repository root:

```sh
lupdate src -ts src/translations/rpsb_zh_CN.ts -locations relative -no-obsolete
lrelease src/translations/rpsb_zh_CN.ts -qm src/translations/rpsb_zh_CN.qm
```

Edit `rpsb_zh_CN.ts` with Qt Linguist (or any text editor), then run `lrelease`
again. `rpsb_zh_CN.qm` is embedded in the plugin through `src/qtres.qrc`, so
the packaged plugin does not load translation files from disk.

The translations are applied when the plugin is loaded. Changing the language
in RP Soundboard's settings is saved immediately, but requires a TeamSpeak
restart because TeamSpeak registers plugin menu and hotkey descriptions only
at load time.

## Qt base translations

`qt_zh_CN.qm` comes from the Qt 5.15.2 `qttranslations` package and provides
translations for Qt's own standard UI strings. It is distributed under the same
Qt licensing terms as the other Qt components used by this project. It only
needs to be replaced when upgrading the Qt version used for releases.

Qt 5.15's catalog does not include the `QPlatformTheme` contexts used by
`QDialogButtonBox` and `QMessageBox` at runtime. Those standard button texts
are marked with `QT_TRANSLATE_NOOP` in `src/Language.cpp` and translated at the
top of the `QPlatformTheme` context in `rpsb_zh_CN.ts`. Keep those 18 entries
when updating the catalog.
