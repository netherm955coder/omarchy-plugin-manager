# Omarchy Plugin Manager

Early development build of a native Qt Quick application for Linux and Wayland.

## Current capabilities

Browse installed Omarchy shell plugins, filter them, and invoke Omarchy’s own add, enable, disable, update and remove commands.

## Requirements

Omarchy 4.5+ with the `omarchy plugin` command. Build dependencies: CMake, C++17, Qt 6 Core, Gui, Network, Qml, Quick, QuickControls2, DBus and Test, plus qt6-svg for the icon.

## Build and run

```sh
bin/test
./build/omarchy-plugin-manager
cmake --install build --prefix "$HOME/.local"
```

Uninstall the local install by removing only paths listed in `build/install_manifest.txt` after reviewing them. The application can run from its build directory without installation.

## Keyboard

Ctrl+R refreshes; Ctrl+Q quits. Tab and Shift+Tab navigate controls.

## Troubleshooting

If the window does not open, check that Qt 6 Quick and a Wayland compositor are installed. Run `QT_QPA_PLATFORM=offscreen bin/test` to test without a display. The status line shows backend errors. For Omarchy actions, run `omarchy plugin --help`; for Ollama, check `ollama list`; for gaming, check the relevant tool directly.

## Current limits

Plugin discovery from remote registries, source review, backups and rollback, compatibility analysis, and git version display are pending. Do not install an unknown repository.

## Security

Omarchy shell plugins are unsandboxed code. The application accepts only HTTPS GitHub repository URLs, then uses upstream validation. The user confirms actions in the GUI.

## Development

See [Research](docs/RESEARCH.md), [Architecture](docs/ARCHITECTURE.md), [Roadmap](ROADMAP.md), [Progress](PROGRESS.md), [Bugs](BUGS.md), [Contributing](CONTRIBUTING.md) and [Security policy](SECURITY.md). License: MIT; Omarchy scaffold attribution is in LICENSE.
