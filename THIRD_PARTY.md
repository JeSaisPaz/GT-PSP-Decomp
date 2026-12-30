# Third-party notices

Project code is MITNC-1.0 ("MIT + NO CLAUDE", `LicenseRef-MITNC-1.0`), copyright JeSaisPaz (see LICENSE). Third-party components below keep their own licences; MIT-licensed parts we adapted (lcs-recomp, amt911/gran-turismo-decomp) keep their MIT notices. Third-party components used or referenced:

- **SDL3 3.4.22** (libsdl-org/SDL, tag release-3.4.22): zlib licence. Built from source by `third_party/build_sdl3.sh` into gitignored `work/sdl3/`; headers and static library are linked, not vendored.
- **glslang 16.7.0** (KhronosGroup/glslang): core BSD-3-Clause, SPIR-V generator Apache-2.0, generated Bison parser files GPL-3.0-or-later with Bison exception; compiled shader output is unencumbered. Build-time shader compiler only (`glslangValidator`), not vendored or linked.
- **Vulkan-Headers** (KhronosGroup/Vulkan-Headers, `libvulkan-dev` 1.4.309): headers per-file Apache-2.0 OR MIT, registry Apache-2.0; compile-time only, unpacked into gitignored `work/vulkan/` (not vendored or linked; loader loaded at runtime by SDL).
- **Vulkan-Loader / Mesa lavapipe**: runtime OS/driver components only, not linked or redistributed; test-time lavapipe unpacked into gitignored `work/vulkan/`.
- **lcs-recomp / PSPRecomp** (elmasas/lcs-recomp, commit ab91e87, MIT): its memory, loader and dispatch code is compiled into the game's host. `third_party/fetch_lcs_recomp.sh` fetches it and applies `tools/recomp/patches`. Notice below.
- **PPSSPP**: GPL-2.0-or-later; used only as behaviour documentation and dynamic oracle, no code copied.
- **FFmpeg 7.1.6 (minimal LGPL build: libavcodec H.264 and ATRAC3plus + libswscale + libavutil)**: upstream LGPL-2.1-or-later; built with `--disable-gpl --disable-version3`, no external codecs, by `third_party/build_ffmpeg.sh` into gitignored `work/ffmpeg-lgpl/` (source tarball SHA-256 `d1406dea139dba8b99409d78222272fe25fe30cc5dad7e11c70874f45e4ed17f`). Linked dynamically (shared libraries) by `runtime/hle/avc_decode.cpp` for H.264 movie decode, by `runtime/hle/atrac3p.cpp` for ATRAC3plus, and by `tools/audio/gt-at3wav.c` (ours, built by the same script) for the launcher's menu music; not vendored, no GPL components.
- **amt911/gran-turismo-decomp** (commit 5c2e9876316aa101154e439d8db145df68762161): used under MIT terms by written permission from amt911 to the project owner (email, 2026-12-16; the repository itself has no LICENSE file). From 2026-12-17 rewrite folders may adapt amt911's decompiled function bodies; every adapted folder says so in its header comment (`Adapted in part from amt911/gran-turismo-decomp, MIT by permission`). Files listed on the GPL-derived list stay semantics-only.
- **Game text fonts** (`tools/fonts/src`, from github.com/google/fonts `ofl/`, unmodified, each with its `OFL-*.txt`; SIL OFL-1.1, no Reserved Font Name declared): **Rubik** (upright and italic, Copyright 2015 The Rubik Project Authors), **Source Serif 4** (upright and italic, Copyright 2014 The Source Serif 4 Project Authors), **M PLUS 1p** Regular (Copyright 2016 The M+ Project Authors). `tools/fonts/make_pgf.py` turns them into PGF bitmap fonts, which stay under the OFL. It needs **Pillow** (MIT-CMU), a build tool only.
- **TypeScript 6.0.3** (microsoft/TypeScript, npm `typescript@6.0.3`): Apache-2.0, Microsoft Corp. The launcher carries its `typescript.js` for the lessons; its licence and its `ThirdPartyNoticeText.txt` are in the download's `THIRD_PARTY_NOTICES.txt`. Pinned in `tools/adhoc/package.json` / `package-lock.json`; compiler API used by the GTTS compiler (`tools/gtts/compiler`, `gtts build`).

- **zlib 1.3.1** (madler/zlib): zlib licence. `third_party/build_windows.sh` builds it from source into the Windows game host; Linux uses the system's.
- **psx-spx** ("Nocash PSXSPX", problemkaputt.de): the reverb presets and rate formulas of the PSP's sound mixer are facts taken from its tables (`runtime/hle/sas.cpp`); the echo and delay parameters as documented by **ps2sdk**'s libsd. No text or code copied.
- **pspautotests** (hrydgard/pspautotests, commit 49ed32c; the repository states no licence): numbers a real PSP printed for its audio tests are expected values in `runtime/hle/tests/sas_tests.cpp`. Facts only: no file or code of it is here.

## Rust crates (`rust/Cargo.toml`, `rust/Cargo.lock`)
All permissive. Versions pinned in `rust/gtcore/Cargo.toml`:

- **toml 1.2.3** (toml-rs/toml): MIT OR Apache-2.0. Parses `mod.toml`. Transitive normal-tree licences: MIT OR Apache-2.0 except `winnow`/`zmij` (MIT), `memchr` (Unlicense OR MIT; we choose MIT), `unicode-ident` ((MIT OR Apache-2.0) AND Unicode-3.0).
- **serde 1.0.230** with `derive` (serde-rs/serde): MIT OR Apache-2.0.
- **serde_json 1.0.157** (serde-rs/json): MIT OR Apache-2.0. `preserve_order` stays off for deterministic JSON.
- **semver 1.0.28** (dtolnay/semver): MIT OR Apache-2.0.
- **sha2 0.11.3** (RustCrypto/hashes): MIT OR Apache-2.0.
- **png 0.18.1** (image-rs/image-png) and **flate2 1.1.11** (rust-lang/flate2-rs, already in the tree through `zip`): MIT OR Apache-2.0. Disc art conversion (`rust/gtcore/src/art`). Transitive: fdeflate, bitflags, crc32fast (MIT OR Apache-2.0), miniz_oxide (MIT OR Zlib OR Apache-2.0). Licences as in the crate manifests.
- **Car files** (`rust/gtcar`): **crc32fast 1.5.6** (srijs/rust-crc32fast, MIT OR Apache-2.0, already in the tree) and **bevy_mikktspace 1.0.0** (bevyengine/bevy_mikktspace, Zlib AND (MIT OR Apache-2.0), after MikkTSpace, Copyright (C) 2011 by Morten S. Mikkelsen; makes tangents). GT Beyond Studio also encodes pictures with **texture-compressor 0.2.4** (Tavrin/texture-compressor, MIT OR Apache-2.0; feature `encode`, which game, launcher and server leave out), which uses **libm 0.2.16** (rust-lang/compiler-builtins, MIT). Tests decode with **bcdec_rs 0.2.1** (ScanMountGoat/image_dds, MIT), not shipped.
- **Painting cars** (`rust/carread`, `carmesh`, `carrender`, `carpaint`): **gltf 1.4.1** (gltf-rs, MIT OR Apache-2.0), **image 0.25.10** (image-rs/image, MIT OR Apache-2.0; PNG and JPEG only), **fontdue 0.9.5** (mooman219/fontdue, MIT OR Apache-2.0 OR Zlib) with **ttf-parser 0.25.1** (MIT OR Apache-2.0), **bcdec_rs 0.2.1** (ScanMountGoat/bcdec_rs, MIT) and **libm 0.2** (rust-lang/compiler-builtins, MIT); png, flate2 and toml_edit as above.
- **The converter's box** (`rust/discbox`, for mods that convert from the player's own disc image): **wasmi 2.0.6** with wasmi_core, wasmi_ir and wasmi_collections (wasmi-labs/wasmi, MIT OR Apache-2.0), **wasmparser 0.228.0** (bytecodealliance/wasm-tools, Apache-2.0 WITH LLVM-exception OR Apache-2.0 OR MIT), **string-interner 0.19.0** (MIT OR Apache-2.0) and **spin 0.9.9** (MIT). Its pictures are encoded with texture-compressor, above. Its tests write their modules with **wat 1.264.0** (the same licences as wasmparser), not shipped. `rust/sandbox`, the locked helper it runs in, comes from GT Beyond Studio and uses libc and windows-sys, above.
- **xatlas** (jpcy/xatlas, MIT, Copyright (c) 2018-2020 Jonathan Young, with parts of thekla_atlas and Fast-BVH, MIT): lays a car's paint out flat. A copy in `third_party/xatlas`, changed so that every system gives the same layout: the sines of libm and a stable sort. Its licence is beside it.
- **DejaVu Sans 2.37** (dejavu-fonts.org): the Bitstream Vera and Arev licence, public domain changes; in `rust/carpaint/assets/` with its licence. The letters of texts on cars; linked into what paints.
- **jsonschema 0.66.1 (dev/test-only; `default-features = false`)** (Stranger6667/jsonschema): MIT. Not linked into shipped binaries. Dev-only transitive licences: MIT/Apache-2.0/MIT-0/Zlib/BSD-2-Clause OR Apache-2.0 OR MIT; `unicode-general-category` is Apache-2.0-only; **`r-efi` (MIT OR Apache-2.0 OR LGPL-2.1-or-later) — we choose MIT** (UEFI-target-only, not built on Windows/Linux); `aho-corasick`/`memchr` Unlicense OR MIT (MIT chosen); `bytecount`/`version_check` Apache-2.0/MIT dual.
- **Package format crates for `.gtmod` (C15)**: **zip 9.9.0** (zip-rs/zip2, MIT; features `deflate-flate2-zlib-rs`, default features off) and **zstd 0.14.5** (gyscos/zstd-rs, BSD-3-Clause), pinned with `=` in `rust/gtcore/Cargo.toml`/`rust/Cargo.lock`. Transitive runtime trees: flate2 (MIT OR Apache-2.0), zlib-rs (Zlib), crc32fast (MIT OR Apache-2.0), simd-adler32 (MIT), constant_time_eq (CC0-1.0 OR MIT-0 OR Apache-2.0), getrandom/libc/cfg-if/log (MIT OR Apache-2.0), indexmap/hashbrown/equivalent (Apache-2.0 OR MIT), memchr (Unlicense OR MIT; MIT chosen), typed-path (MIT OR Apache-2.0), zeroize (Apache-2.0 OR MIT), zstd-safe 8.4.0 (BSD-3-Clause), zstd-sys (below).
- **Launcher downloads**: `rust/launcher` uses **ureq 3.6.0** (MIT OR Apache-2.0) with `rustls-no-provider,rustls-webpki-roots` and **rustls 0.23.49** with `ring`, the versions and licences of the repository service below; **zstd 0.14.5** (share codes) and **semver 1.0.28** as above; **zip 9.9.0** also in its tests. No crate new to `rust/Cargo.lock`.
- **Owner's signatures** (`rust/gtcore/src/approval.rs`): **ring 0.17.14** (Apache-2.0 AND ISC), Ed25519, pinned with `=` in `rust/gtcore/Cargo.toml`. Already in `rust/Cargo.lock` through rustls.
- **Builder process control** (`rust/launcher/src/build.rs`): **libc 0.2.191** (rust-lang/libc, MIT OR Apache-2.0; process group and priority on Unix) and **windows-sys 0.61.2** (microsoft/windows-rs, MIT OR Apache-2.0; Job Object on Windows), pinned with `=` in `rust/launcher/Cargo.toml`. Both were already transitive entries of `rust/Cargo.lock`.
- **Launcher window**: **Tauri 2.13.1** and **tauri-build 2.8.1** (tauri-apps/tauri, Apache-2.0 OR MIT), pinned with `=` in `rust/launcher/Cargo.toml`; WebView2 on Windows and the system WebKitGTK 4.1 (LGPL-2.1, dynamically linked) on Linux. The transitive tree is permissive (MIT, Apache-2.0, BSD-3-Clause, Zlib, Unicode-3.0, Unlicense, CC0) except MPL-2.0 (file-level copyleft, unmodified): `option-ext` (through `dirs`, linked into `gt-beyond`) and `cssparser`, `cssparser-macros`, `selectors`, `dtoa-short` (build time only, through `tauri-codegen`). `r-efi` (UEFI targets only): MIT chosen.
- **fs4 1.1.1** (al8n/fs4, MIT OR Apache-2.0), pinned with `=` in `rust/launcher/Cargo.toml`: free disk space before the setup copy. Pulls rustix (Apache-2.0 WITH LLVM-exception OR Apache-2.0 OR MIT) and windows-sys (MIT OR Apache-2.0).
- **Executable unpacking** (`rust/gtcore/src/psp_module.rs`): **aes 0.9.4** (RustCrypto/block-ciphers), **cbc 0.2.1** (RustCrypto/block-modes), **cmac 0.8.0** (RustCrypto/MACs) and **sha1 0.11.0** (RustCrypto/hashes), all MIT OR Apache-2.0, pinned with `=` in `rust/gtcore/Cargo.toml`. Transitive: cipher, inout, block-padding, dbl, cmov, ctutils, cpubits (MIT OR Apache-2.0). Licences as in the crate manifests.
- **pspbuild** (ItsNoHax/pspbuild, commit 7ccc987, MIT, Copyright (c) 2026 Alberto): read as a description of the encrypted module header (`docs/FORMAT.md`, `src/psp/tag.rs`); not a dependency, no code copied. Format facts and console key values also from the PSP Developer wiki (psdevwiki.com/psp, GFDL 1.2). No code from pspdecrypt or PPSSPP.
- **GT Beyond Wide**: M PLUS 1p (google/fonts, Regular and Medium), cut down to Latin and made 13 % wider, Copyright 2016 The M+ Project Authors: SIL Open Font License 1.1, in `rust/launcher/ui/fonts/` with its `OFL.txt`; embedded in the launcher.
- **TypeScript 6.0.3** also compiles the launcher's screens (`rust/launcher/ui`, build time only). Its UI tests use **happy-dom 21.0.4** and **@types/node 22.20.8** (tests only, not shipped) with what they pull in: `@types/whatwg-mimetype`, `@types/ws`, `buffer-image-size`, `undici-types`, `whatwg-mimetype`, `ws` (all MIT) and `entities` (BSD-2-Clause).
- **resvg 0.45.1** and **usvg 0.45.1** (linebender/resvg, Apache-2.0 OR MIT) draw the game's SVG pictures (`rust/hdart`, linked statically into the game's host; without text and raster images). resvg is a copy in `third_party/resvg` with a faster blur (its `Cargo.toml` says what changed); its IIR blur follows Pascal Getreuer's (Simplified BSD License). Transitive: tiny-skia 0.11.4 (BSD-3-Clause), kurbo, svgtypes, roxmltree, simplecss, strict-num, data-url, base64, flate2, log, siphasher, pico-args (MIT and/or Apache-2.0), rgb, xmlwriter, float-cmp (MIT), imagesize (MIT), arrayref (BSD-2-Clause), bytemuck (Zlib OR Apache-2.0 OR MIT).
- **Noto Sans SC** (notofonts/noto-cjk, `Sans/SubsetOTF/SC/NotoSansSC-Regular.otf`), Copyright Adobe: SIL Open Font License 1.1, in `rust/launcher/ui/fonts/` with its licence; embedded in the launcher for Chinese.
- **Launcher controllers and sound**: SDL 3.4.22 (zlib, above) through **sdl3-sys 0.7.4** and **sdl3-src 3.4.22** (Zlib), built from source and linked statically into the launcher (no video subsystem). Links PulseAudio/ALSA headers at build time; the libraries are the system's, loaded at run time.
- **tauri-plugin-opener 2.7.3** (Apache-2.0 OR MIT) opens the pre-filled GitHub issue; with it `open` (MIT), `is-wsl`/`is-docker` (MIT) and on Linux the `zbus`/`zvariant` family (MIT) and async-* crates (MIT OR Apache-2.0), all permissive.
- **tauri-plugin-updater 2.14.1** (tauri-apps/plugins-workspace, Apache-2.0 OR MIT), pinned with `=` in `rust/launcher/Cargo.toml`, features `rustls-tls` only: GT Beyond's own update. Its signatures are checked by **minisign-verify 0.3.2** (jedisct1/rust-minisign-verify, MIT). New with it: reqwest, http-body, hyper, hyper-util, tokio-util, tower, tower-http, try-lock, want, mio, socket2, tempfile, ipnet, futures-* (MIT and/or Apache-2.0), hyper-rustls, tokio-rustls, rustls-native-certs, rustls-platform-verifier (MIT, Apache-2.0 or ISC), openssl-probe (MIT OR Apache-2.0; finds the system's certificates, is not OpenSSL) and sync_wrapper (Apache-2.0). rustls stays with `ring`; aws-lc is not in the tree.
- **Additional `.gtmod` transitive crates:** zstd-sys 2.2.0+zstd.1.6.0 (BSD-3-Clause AND BSD-2-Clause; bundles the zstd C library and xxhash under the BSD side), and build-only proc-macro2/quote/syn/unicode-ident (MIT/Apache-2.0 AND Unicode-3.0), cc/pkg-config/shlex/find-msvc-tools/jobserver (MIT OR Apache-2.0); target-specific nix (MIT), windows-sys (MIT OR Apache-2.0), r-efi (MIT chosen from MIT OR Apache-2.0 OR LGPL-2.1-or-later). All permissive. Zip 2.4.2/2.6.x and zstd 0.13.3 were rejected (RustSec advisories).
- **Repository service crates (C19-C21)**: pinned in `rust/repo-server/Cargo.toml` / `rust/Cargo.lock` — **axum 0.8.9** (MIT; `default-features = false`, features `http1,json,tokio,query`; no tracing/tower-log), **tokio 1.54.2** (MIT; `rt-multi-thread,macros,net,signal`), **rusqlite 0.44.0** (MIT; `bundled` -> vendored SQLite 3.55.0, public domain; `libsqlite3-sys` MIT), **ureq 3.6.0** (MIT; `rustls-no-provider,rustls-webpki-roots,json`), **rustls 0.23.49** (Apache-2.0 OR ISC OR MIT; `ring,std,tls12`), **getrandom 0.4.4** (MIT OR Apache-2.0), **subtle 2.6.1** (BSD-3-Clause), **argon2 0.6.0** (MIT OR Apache-2.0; `alloc,password-hash`; brings blake2, password-hash, phc and base64ct, all MIT OR Apache-2.0), **base64 0.22.1** (MIT OR Apache-2.0; already in the tree through `ureq`), **image 0.25.10** (MIT OR Apache-2.0; `png,jpeg` only; decodes players' pictures; brings zune-jpeg and zune-core, MIT OR Apache-2.0 OR Zlib, moxcms and pxfm, BSD-3-Clause OR Apache-2.0, and byteorder-lite, Unlicense OR MIT, MIT chosen). Normal tree licences: **ring 0.17.14** (Apache-2.0 AND ISC), **rustls-webpki 0.103.17** and **untrusted 0.9.0** (ISC), **webpki-roots 1.0.12** (CDLA-Permissive-2.0; Mozilla CA root list as data), **matchit 0.8.4** (MIT AND BSD-3-Clause), **ryu** (Apache-2.0 OR BSL-1.0), **memchr** (Unlicense OR MIT; MIT chosen), **dunce** (CC0-1.0 OR MIT-0 OR Apache-2.0), ICU4X `icu_*` crates via `url`/`idna` (Unicode-3.0), **unicode-ident** ((MIT OR Apache-2.0) AND Unicode-3.0), **sync_wrapper** (Apache-2.0); the remaining transitive crates are MIT OR Apache-2.0 (base64, bitflags, cc, cfg-if, cookie, bytes, http-body(-util), hyper, hyper-util, futures-util, tokio-*, tower, tower-layer, tower-service, mio, socket2, serde_urlencoded, vcpkg, version_check, etc.). No GPL/AGPL/LGPL in the normal tree; RustSec checked all 126 lockfile packages (no open vulnerability advisory). AI-use policies: axum CONTRIBUTING and rustls AI policy are contribution-only (no use restriction); tokio/rusqlite/ureq have none. The server sends the OAuth token request as a form body; no request/response logging features are enabled.
- **ptr32 libclang rewriter crates (`rust/ptr32/Cargo.toml`)**: **clang-sys 1.9.1** (KyleMayes/clang-sys, Apache-2.0; features `clang_18_0`, `runtime` = libclang loaded dynamically at run time, not linked or bundled), pinned with `=` in `rust/ptr32/Cargo.toml`/`rust/Cargo.lock`. **rayon 1.12.0** (rayon-rs/rayon, MIT OR Apache-2.0) was also cleared but is not used: `ptr32` worker pools use `std::thread` directly. `sha2 = "=0.11.3"` reuses the existing pinned entry above. Normal transitive trees: clang-sys → glob 0.3.4, libc 0.2.191 (locked; 0.2.192 was cleared), libloading 0.8.9 (ISC) → cfg-if 1.0.5 (unix) / windows-link 0.2.1 (windows), all MIT OR Apache-2.0 except libloading; `libc`'s AGENTS.md is contribution-only (we submit no AI PRs). If rayon is added later: rayon → rayon-core 1.13.0, either 1.19.0, crossbeam-deque 0.8.8, crossbeam-epoch 0.9.21, crossbeam-utils 0.8.23, all MIT OR Apache-2.0; RustSec advisories RUSTSEC-2021-0093 / -2026-0204 / -2022-0041 are patched below those pinned versions.

## System libraries in the downloads

**Linux (AppImage).** The launcher window needs WebKitGTK 4.1 and GTK 3; the AppImage carries them and what they
need, unmodified, from Ubuntu 22.04. Each release attaches `LIBRARIES-x86_64-unknown-linux-gnu.txt`, which names
every such file with its Ubuntu source package and exact version. They are loaded dynamically: unpack the AppImage
(`--appimage-extract`) and put your own build of a library in `squashfs-root/usr/lib` to replace it.

- **LGPL** (2.0, 2.1 or 3.0; some with another licence to choose): WebKitGTK and JavaScriptCore, GTK 3, GLib, Pango,
  Cairo, ATK and AT-SPI, GDK-Pixbuf, librsvg, GStreamer and its base plugins, libsoup 3, glib-networking, GnuTLS,
  Nettle, libgcrypt, libidn2, libunistring, libtasn1, Avahi, colord, dconf, Enchant, libgudev, libmanette, libsecret,
  libsystemd and libudev, libseccomp, util-linux (libmount, libblkid), keyutils, libthai, libdatrie, hyphen,
  Graphite2, libjpeg-turbo (also the IJG and BSD licences), libcap (BSD).
- **GCC runtime** (libstdc++, libgcc): GPL-3.0 with the GCC Runtime Library Exception.
- **Apache-2.0**: OpenSSL 3 (libcrypto, used by the game for saves), libcups (with its GPL-2/LGPL-2 exception).
- **Permissive** (MIT, BSD, zlib, ISC, public domain and the like): the X11, XCB and Wayland client libraries,
  libxkbcommon, HarfBuzz, ICU, Little CMS, libxml2, libxslt, SQLite, zlib, zstd, lz4, XZ, Brotli, bzip2, libpng,
  libwebp, WOFF2, pixman, PCRE, Expat, libffi, D-Bus (AFL-2.1 or GPL-2), p11-kit, krb5, nghttp2, libpsl, libproxy,
  libevdev, libepoxy, Orc, elfutils (LGPL or GPL), libunwind, libbsd, libmd.

**Windows (installer).** The FFmpeg DLLs (LGPL, above) and, from Microsoft, the WebView2 loader.

## Source of the LGPL and GPL parts

- **FFmpeg**: every release attaches the source archive it was built from, unmodified; `third_party/build_ffmpeg.sh`
  is the complete build.
- **Ubuntu libraries**: the source of each is at
  `https://launchpad.net/ubuntu/+source/<source package>/<version>`, with the names and versions of the release's
  `LIBRARIES` file.
- **Written offer**: for three years after a release we will send anyone the complete corresponding source of any
  LGPL or GPL library in that release, at no more than the cost of sending it. Open an issue in this repository.

## Release downloads

- **Zig** (ziglang/zig, MIT, carrying LLVM, libc++, mingw-w64 and libc files under their own terms): bundled as the compiler that builds the game; its `LICENSE` files travel inside it. Pinned in `tools/release/pins.env`.

## Licence texts of adapted code

The files concerned say so in their header comments.

### amt911/gran-turismo-decomp (parts of `rewrite/`)

Used under MIT terms by written permission of its author to this project (see above); that repository has no licence file of its own.

Copyright (c) amt911 (https://github.com/amt911/gran-turismo-decomp)

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

### PSPRecomp / lcs-recomp (`runtime/ge/vertex.cpp`, `vertex.hpp`, `tools/recomp/patches/`)

MIT License

Copyright (c) 2026 PSPRecomp contributors

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
