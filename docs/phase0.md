# Phase 0: extraction and static recompilation

Need for Speed: Most Wanted (Xbox 360). All values were read from the owner's own dump on 2026-12-23.

## Dump

Games on Demand package `454107D9/00007000/9A6AD90E482ADB06A5AF` (LIVE header, 42 data files). Sizes and
SHA-256 of every file: [dump-sha256.txt](dump-sha256.txt). The sector-offset flag is clear.

```
python -I tools/god2iso.py "<package header file>" <image.iso>
python -I tools/gdf_extract.py <image.iso> source/nfsmw/game
python -I tools/xex_unpack.py source/nfsmw/game/default.xex source/nfsmw/default_unpacked.xex
```

The disc holds 49 files ([disc-sha256.txt](disc-sha256.txt)): `default.xex`, 33 `.wmv` movies and 15 `.BIN`
archives. `NFS/PADA1`, `PADA2` = `ZZDATA2` and `NFS/PADB1`, `PADB2` = `ZZDATA7` by hash (padding copies).
There is no Title Update, so the port targets the base `default.xex`.

## Executable

| | |
| :--- | :--- |
| `default.xex` | 3,936,256 bytes, SHA-256 `aebdf3c14d1e4e4ed2c130d94bc1a0e97bd6d5bf39bdfdef33c3909c9cc4ba4c` |
| `default_unpacked.xex` | 13,447,168 bytes, SHA-256 `2cfffe836adcb089c4cccd9f29aac606d2c7f457c2da264da91ecfe59072b24d` |
| Title ID / Media ID / version | `454107D9` / `00000000` / 0.0.0.1 |
| Build time | 2005-11-03 10:42:16 UTC (XEX and PE headers) |
| Load address / entry point | `0x82000000` / `0x8262E768` |
| Image size / default stack | `0xCD0000` / `0x40000` |
| TLS | 64 slots; 8 bytes of data at `0x82C8D000` |
| Protection | AES (normal), LZX (normal); every compressed block's SHA-1 matched |
| Imports | `xam.xex` 346 records, `xboxkrnl.exe` 373 records, both version 2.0.2135.0 |
| Static libraries | XAPILIB, D3DX9, XGRAPHC, LIBCMT, XBOXKRNL, XMP, XMEDIA, XONLINE, XAUD, XHV, D3D9LTCG, all 2.0.2135 |

The header has 0x30 zero bytes between its table and the security info (at 0xC0), which `xex_unpack.py` did
not accept before; it now takes any all-zero gap. XexTool's own output has not been compared.

## Early checks

* **XDK:** 2.0.2135, a launch-era XDK. Audio is XAudio (`XAUD`), not XAudio2.
* **Movies:** WMV9 (`WMV3`) 1280x720 with WMA (tag 0x161) 48 kHz stereo, read from `ealogo_english_ntsc.wmv`.
* **UI:** the game's own `.fng` screens (names in the executable). No XUI or Scaleform strings were found.
* **Animation / tools:** EAGL4 strings. **Images:** libpng 1.0.5 and libjpeg, which use setjmp / longjmp.
* **Archives:** `NFS/ZDIR.BIN` is 1,390 little-endian 24-byte entries, sorted by the first field: name hash,
  `ZZDATA<n>` index, sector in that file, sector counted over all files, size, checksum (kind unknown; not
  CRC-32). Every entry lies inside its file. Member signatures include `JDLZ`; other compression is not
  identified yet.
* **Achievements:** the embedded XDBF lists 15, 1000 gamerscore in total.
* **Exceptions:** 69 exception-flagged functions; 66 share the C++ handler `0x828AA0DC`.
