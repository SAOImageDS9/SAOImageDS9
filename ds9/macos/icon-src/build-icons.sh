#!/bin/bash
# Build DS9's macOS icons: App.icns (option B) and Assets.car (option C).
#   ./build-icons.sh            build into ./build only
#   ./build-icons.sh --install  also copy into ../SAOImageDS9.app and set CFBundleIconName
set -euo pipefail
cd "$(dirname "$0")"
SRC=$PWD
OUT=$SRC/build
APP=$SRC/../SAOImageDS9.app/Contents
rm -rf "$OUT"; mkdir -p "$OUT"

echo "== $(xcodebuild -version | tr '\n' ' ')"
echo "== macOS $(sw_vers -productVersion)"

echo "== Option B: App.icns"
mkdir "$OUT/App.iconset"
for s in 16 32 128 256 512; do
  sips -z $s $s master-1024.png --out "$OUT/App.iconset/icon_${s}x${s}.png" >/dev/null
  d=$((s*2))
  sips -z $d $d master-1024.png --out "$OUT/App.iconset/icon_${s}x${s}@2x.png" >/dev/null
done
iconutil -c icns "$OUT/App.iconset" -o "$OUT/App.icns"
ls -l "$OUT/App.icns"

echo "== Option C: Assets.car"
# actool wants an asset catalog alongside the .icon (as Chromium's compile_car.py does).
# This one is empty; App.icns stays the pre-macOS-26 fallback via CFBundleIconFile.
mkdir -p "$OUT/car-src/Assets.xcassets" "$OUT/car"
printf '{\n  "info" : { "author" : "xcode", "version" : 1 }\n}\n' > "$OUT/car-src/Assets.xcassets/Contents.json"
cp -R AppIcon.icon "$OUT/car-src/AppIcon.icon"
xcrun actool \
  --output-format=human-readable-text --notices --warnings --errors \
  --platform=macosx --target-device=mac \
  --enable-icon-stack-fallback-generation=disabled \
  --include-all-app-icons \
  --app-icon=AppIcon \
  --minimum-deployment-target=10.11 \
  --output-partial-info-plist="$OUT/car/partial.plist" \
  --compile="$OUT/car" \
  "$OUT/car-src/Assets.xcassets" "$OUT/car-src/AppIcon.icon"
ls -l "$OUT/car"
test -s "$OUT/car/Assets.car" || { echo "ERROR: no Assets.car produced"; exit 1; }
echo "-- AppIcon entries in Assets.car:"
xcrun assetutil --info "$OUT/car/Assets.car" | grep -c '"Name" : "AppIcon"' || true

if [[ "${1:-}" == "--install" ]]; then
  echo "== Installing into SAOImageDS9.app template"
  cp "$OUT/App.icns" "$APP/Resources/App.icns"
  cp "$OUT/car/Assets.car" "$APP/Resources/Assets.car"
  if ! grep -q CFBundleIconName "$APP/Info.plist"; then
    # text insert (not PlistBuddy) so the rest of Info.plist keeps its formatting
    perl -0pi -e 's|(\t<key>CFBundleIconFile</key>\n\t<string>App.icns</string>\n)|$1\t<key>CFBundleIconName</key>\n\t<string>AppIcon</string>\n|' "$APP/Info.plist"
  fi
  plutil -lint "$APP/Info.plist"
  grep -A1 CFBundleIcon "$APP/Info.plist"
  echo "Done. Rebuild: macos/configure && make   (then: touch the .app; killall Dock)"
fi
