# DS9 app icon sources

Source: Smithsonian `si_logo-primary-color.svg`, with the wordmark removed.
Colors: blue #009ADE, yellow #FFCD00 (from the official SVG).

| File | What it is |
|---|---|
| `si-sun-mark.svg` | Original sun-on-circle mark, wordmark removed |
| `sun-foreground.svg` | Sun only, transparent, centered on a 1024 canvas (Icon Composer foreground layer) |
| `master-1024.svg/.png` | Flat icon: sun on an 824 px rounded square (rx 185) in a 1024 canvas |
| `build-icons.sh` | Builds App.icns and Assets.car into ./build (see below) |
| `AppIcon.icon/` | Icon Composer bundle written by hand: solid blue fill + glass sun layer (option C) |

## Option B: rebuild App.icns on a Mac (preferred over the Pillow build)

    mkdir App.iconset
    for s in 16 32 128 256 512; do
      sips -z $s $s master-1024.png --out App.iconset/icon_${s}x${s}.png
      d=$((s*2)); sips -z $d $d master-1024.png --out App.iconset/icon_${s}x${s}@2x.png
    done
    iconutil -c icns App.iconset -o App.icns
    cp App.icns ../SAOImageDS9.app/Contents/Resources/App.icns

## Option C: compile AppIcon.icon to Assets.car (needs full Xcode 26)

Optional: open `AppIcon.icon` in Icon Composer (free from developer.apple.com/icon-composer)
to preview and tune the glass, dark, tinted and clear looks, then save.

    mkdir -p build-car
    xcrun actool AppIcon.icon --compile build-car \
      --platform macosx --minimum-deployment-target 10.11 \
      --app-icon AppIcon --output-partial-info-plist build-car/partial.plist \
      --output-format human-readable-text --warnings --errors --notices
    cp build-car/Assets.car ../SAOImageDS9.app/Contents/Resources/

Then add to `Info.plist`: `CFBundleIconName` = `AppIcon` (keep `CFBundleIconFile`).
Record here the exact command that worked.

## One-step build

`./build-icons.sh` runs both of the above into `./build/` (actool flags follow
Chromium's `tools/mac/icons/compile_car.py`). `./build-icons.sh --install` also
copies `App.icns` and `Assets.car` into the app template and adds
`CFBundleIconName = AppIcon` to `Info.plist`. Don't commit `build/`.
