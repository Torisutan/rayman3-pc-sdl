#!/bin/sh
# Linux packages of the 32-bit program: an AppImage, its folder as an archive, a .deb. Never game data.
#
#   tools/linux/package.sh VERSION PROGRAM OUT_DIR [deb] [appimage] [tarball]
#
# PROGRAM: what tools/build.py made, build/linux/Rayman3. It is installed as usr/bin/rayman3-pc-sdl; it asks for the game's folder itself.
# appimage, tarball: SDL3_LIB, the 32-bit libSDL3.so.0 that goes in. It has to load X11, Wayland and the sound systems when it runs, as
#   SDL's own build does; one that is linked with them (Debian's) does not start where one is missing and is refused.
# appimage: APPIMAGETOOL and APPIMAGE_RUNTIME (the type 2 runtime for i686).
# glibc and the graphics drivers always come from the system: build where glibc is old (.github/workflows/linux.yml).
set -eu

[ $# -ge 3 ] || { sed -n '4p' "$0" >&2; exit 2; }
VERSION=$1
PROGRAM=$(readlink -f "$2")
OUT=$3
shift 3

ME=rayman3-pc-sdl
ID=io.github.torisutan.rayman3_pc_sdl
ARCH=i686
SRC=$(readlink -f "$(dirname "$0")/../..")
[ "$(od -An -t x1 -j 4 -N 1 "$PROGRAM" | tr -d ' ')" = 01 ] || { echo "package.sh: $PROGRAM is not a 32-bit program" >&2; exit 1; }
mkdir -p "$OUT"
OUT=$(readlink -f "$OUT")
ROOT=$OUT/root
rm -rf "$ROOT"

needed() { readelf -d "$1" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p'; }

install -D -m 755 "$PROGRAM" "$ROOT/usr/bin/$ME"
strip --strip-unneeded "$ROOT/usr/bin/$ME"
install -D -m 644 "$SRC/tools/linux/$ID.desktop" "$ROOT/usr/share/applications/$ID.desktop"
install -D -m 644 "$SRC/tools/linux/$ID.metainfo.xml" "$ROOT/usr/share/metainfo/$ID.metainfo.xml"
mkdir -p "$ROOT/usr/share/icons/hicolor/256x256/apps"
python3 -I "$SRC/tools/make_icon.py" "$ROOT/usr/share/icons/hicolor/256x256/apps/$ID.png"
install -D -m 644 "$SRC/README.md" "$ROOT/usr/share/doc/$ME/README.md"
install -D -m 644 "$SRC/tools/linux/copyright" "$ROOT/usr/share/doc/$ME/copyright"

# the folder of the AppImage
make_appdir() {
    : "${SDL3_LIB:?needed for $1}"
    for f in "$SDL3_LIB" "$ROOT/usr/bin/$ME"; do
        extra=$(needed "$f" | grep -v -x -E 'libSDL3\.so\.0|lib(c|m|gcc_s)\.so\.6|lib(dl|pthread)\.so\.[0-9]|librt\.so\.1|libgcc_s\.so\.1|ld-linux\.so\.2' || true)
        [ -z "$extra" ] || { echo "package.sh: $f needs" $extra >&2; exit 1; }
    done
    APPDIR=$OUT/AppDir
    rm -rf "$APPDIR"
    cp -a "$ROOT" "$APPDIR"
    install -D -m 644 "$(readlink -f "$SDL3_LIB")" "$APPDIR/usr/lib/libSDL3.so.0"
    strip --strip-unneeded "$APPDIR/usr/lib/libSDL3.so.0"
    cp "$ROOT/usr/share/applications/$ID.desktop" "$ROOT/usr/share/icons/hicolor/256x256/apps/$ID.png" "$APPDIR/"
    cat > "$APPDIR/AppRun" <<EOF
#!/bin/sh
HERE=\$(dirname "\$(readlink -f "\$0")")
export LD_LIBRARY_PATH="\$HERE/usr/lib\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH}"
exec "\$HERE/usr/bin/$ME" "\$@"
EOF
    chmod 755 "$APPDIR/AppRun"
    install -m 644 "$SRC/recomplauncher.json" "$APPDIR/recomplauncher.json"
}

for target in "$@"; do
    case "$target" in
    deb)
        PKG=$OUT/deb
        rm -rf "$PKG"
        cp -a "$ROOT" "$PKG"
        mkdir -p "$PKG/DEBIAN"
        cat > "$PKG/DEBIAN/control" <<EOF
Package: $ME
Version: $VERSION
Architecture: i386
Maintainer: Torisutan <Torisutan@users.noreply.github.com>
Installed-Size: $(du -sk "$ROOT" | cut -f1)
Depends: libc6, libsdl3-0 (>= 3.4)
Section: games
Priority: optional
Homepage: https://github.com/Torisutan/rayman3-pc-sdl
Description: engine for Rayman 3: Hoodlum Havoc (no game data)
 A portable build of the Rayman 3 engine, made from a decompilation of the PC
 version, with SDL3, a Vulkan 1.3 and an OpenGL 3.3 renderer. It plays the data
 of your own copy of the game and asks for its folder at the first start.
EOF
        dpkg-deb --root-owner-group --build "$PKG" "$OUT/${ME}_${VERSION}_i386.deb"
        rm -rf "$PKG"
        ;;
    appimage)
        : "${APPIMAGETOOL:?needed for appimage}" "${APPIMAGE_RUNTIME:?needed for appimage}"
        make_appdir appimage
        ARCH=$ARCH "$APPIMAGETOOL" --runtime-file "$APPIMAGE_RUNTIME" "$APPDIR" "$OUT/$ME-$VERSION-$ARCH.AppImage"
        rm -rf "$APPDIR"
        ;;
    tarball)        # AppRun starts it
        make_appdir tarball
        rm -rf "$OUT/$ME-$VERSION-linux-$ARCH"
        mv "$APPDIR" "$OUT/$ME-$VERSION-linux-$ARCH"
        tar -C "$OUT" -cJf "$OUT/$ME-$VERSION-linux-$ARCH.tar.xz" "$ME-$VERSION-linux-$ARCH"
        rm -rf "$OUT/$ME-$VERSION-linux-$ARCH"
        ;;
    *)
        echo "package.sh: unknown target $target (deb, appimage, tarball)" >&2
        exit 2 ;;
    esac
done
