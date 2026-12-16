# WednesdayOS

**[Launch WednesdayOS on GitHub Pages](https://noderblade.github.io/WednesdayOS/)**

WednesdayOS is an interactive recreation of ZimoNitrome’s *It Is Wednesday My Dudes*. The desktop, apps, and demo run in your browser. The window manager and application logic are written in C and compiled to WebAssembly.

## Getting started

On startup, the BIOS messages and Polywog loading screen run for about six seconds. The desktop then appears with no windows open. Press **Esc** to skip startup. If your browser blocks autoplay, click **Enable sound** to join the soundtrack at the current position. The boot sequence continues either way.

The soundtrack includes a loud scream. You can adjust the volume in the system tray before starting the demo.

| Action | Control |
| --- | --- |
| Watch the full 23-second demo | Click **Play demo** or press **F9**. |
| Start the interactive chorus with the spoken intro | Open **Start → Programs → My Dudes** and click the frog. |
| Jump straight to the cascading windows | Double-click **My Dudes** on the desktop, or tap once on a touchscreen. |
| Add a frog or change its pose and color | Choose **File → New Dude** or open the **View** menu. |
| Move, maximize, or resize a window | Drag the title bar, double-click it, or drag the bottom-right corner. |
| Stop the demo or chorus | Press **Esc**. Click or press any key to dismiss the final blue screen. |
| Change wallpaper, sound effects, or full-screen mode | Open **Start → Control Panel**. |
| Open help | Press **F1**. |

## Applications

- **Pondamp 2004** plays the full soundtrack and eight individual clips.
- **wednesday.txt** saves notes in your browser. Use **File → Download .txt** to export a copy.
- **Pond Paint** lets you draw with different brushes and colors and save the result as a PNG.
- **Solitaire** uses Klondike rules. Select a card or stack, then its destination. Select the same card twice to move it to a foundation when legal.
- **World of Frogs** challenges you to reach the opposite bank on drifting lily pads. Use the arrow keys or click an adjacent tile. Press **Space** to wait a turn.
- **Recycle Bin** holds deleted shortcuts. **Control Panel → Restore shortcuts** restores the defaults even after you empty the bin.

Froggy Explorer serves local `frog://` pages. Frog Club Online uses scripted replies. The drives and network are simulated. Notes, icon positions, and settings persist in browser storage when available. Drawings and games last for the current session.

## Run locally

The repository includes a compiled WebAssembly module. From the repository root, run `python3 -m http.server 8000 --directory dist` and open [localhost:8000](http://localhost:8000/). You can also serve the contents of `dist/` from any static web server.

For offline use, run `python3 bundle.py` and open `build/WednesdayOS.html` directly in your browser. The file embeds the module, interface, images, and audio. The script also creates `build/WednesdayOS.zip` with the source and offline build.

## Build and test

The build uses Zig 0.14.1 with Clang and wasm-ld, Node.js 24, and Python 3.

```sh
./build.sh
```

Set `ZIG` to the executable path if Zig is outside your `PATH`. The script compiles `dist/os.wasm`, runs the tests, and generates the offline files. To test the existing binary without recompiling, run `node test.mjs`.

| File | Responsibility |
| --- | --- |
| `os.c` | Windows, commands, menus, preferences, and PCM sound synthesis |
| `show.h` | BIOS, boot sequence, demo timing, 32 windows, eight resize steps, and the interactive chorus |
| `apps.h` | Desktop applications, virtual folders, playlists, and calendar |
| `games.h` | Solitaire, World of Frogs, and the drawing buffer |
| `dist/host.js` | DOM, Web Audio, input, local storage, and downloads |
| `dist/icons.js` | Vector icons and the Polywog logo |
| `dist/style.css` | Desktop appearance and scaling |

## Deployment

The [GitHub Pages workflow](.github/workflows/pages.yml) builds and tests the project on each push to `main`, then publishes `dist/`. You can also [run the workflow manually](https://github.com/noderblade/WednesdayOS/actions/workflows/pages.yml). For a fork, select **Settings → Pages → Source → GitHub Actions**. Relative asset paths allow the site to run under a project subdirectory.

## Credits and reconstruction

The references are [ZimoNitrome’s video](https://www.youtube.com/watch?v=Oct2xKMGOno) and the [clip on 9GAG](https://9gag.com/gag/a6DwKEq). The original 48 kHz stereo AAC track was extracted without re-encoding. An MP3 fallback is included for browsers without AAC support. WebAssembly synthesizes the short desktop sound effects. Rights to the original material remain with its creators.

The demo renders each window and cursor movement in real time, preserving the original 460 × 344 aspect ratio. The frog and meadow images were generated from scratch. The icons and logo use vector artwork. Some labels and visual details are approximate because of the source resolution. Apps whose behavior was never shown in the clip are interpretations of the desktop icons.

## Contributing

Use English for code, comments, test data, documentation, commit messages, issues, and pull requests.
