#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
v=$(cat VERSION)
[[ $v =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
deps=${DEPS:-/tmp/stand}
mkdir -p dist
for suffix in Windows-x64.zip Linux-x64.tar.gz macOS-universal.zip; do
  cp "Downloads/Cuero-$suffix" "dist/Cuero-$v-$suffix"
done
makensis -V2 "-DVERSION=$v" "-DSDL_DLL=$(realpath "$deps/win/SDL2.dll")" packaging/windows.nsi

root=$(mktemp -d)
trap 'rm -rf "$root"' EXIT
chmod 755 "$root"
mkdir -p "$root"/{DEBIAN,usr/lib/cuero-congas/vst3,usr/share/doc/cuero}
install -m755 packaging/debian/config "$root/DEBIAN/"
sh Source/vendor/pulso/common/tools/build/debian/hooks.sh "$root" Cuero cuero-congas "$v"
install -m644 packaging/debian/templates "$root/DEBIAN/"
cat > "$root/DEBIAN/control" <<CONTROL
Package: cuero-congas
Version: $v
Section: sound
Priority: optional
Architecture: amd64
Maintainer: Cuero contributors <100535891+lambdawalker@users.noreply.github.com>
Depends: debconf, libc6, libstdc++6, libgcc-s1, libasound2t64 | libasound2, libx11-6, libx11-xcb1, libxcb1, libxext6, libxrandr2, libcairo2
Description: Cuero physical modeling congas instrument
 Standalone application and stereo and multi-output VST3 plug-ins.
CONTROL
mkdir -p "$root/usr/bin"
install -Dm755 Source/standalone/out/Cuero "$root/usr/lib/cuero-congas/Cuero"
install -Dm644 "$deps/linux/libSDL2-2.0.so" "$root/usr/lib/cuero-congas/libSDL2-2.0.so.0"
ln -s ../lib/cuero-congas/Cuero "$root/usr/bin/cuero"
install -Dm644 packaging/cuero.desktop "$root/usr/share/applications/cuero.desktop"
cp -r bin/{Cuero,CueroMulti}-"$v".vst3 "$root/usr/lib/cuero-congas/vst3/"
cp Source/standalone/PLAY.txt "$root/usr/share/doc/cuero/"
notices="$root/usr/share/doc/cuero/copyright"
cat Source/standalone/out/Cuero.app/Contents/Resources/Notices.txt > "$notices"
for license in Source/DPF/LICENSE Source/DPF/dgl/src/pugl-upstream/COPYING Source/vendor/{bx,bgfx,bimg}/LICENSE; do
  printf '\n%s\n' "$license" >> "$notices"
  cat "$license" >> "$notices"
done
dpkg-deb --root-owner-group --build "$root" "dist/Cuero-${v}-Linux-amd64.deb"
uv run -m zipfile -c "dist/Cuero-$v-Linux-VST3.zip" bin/{Cuero,CueroMulti}-"$v".vst3 "$notices" Source/standalone/PLAY.txt
