# Source and dependency provenance

Project C++ and tooling are distributed under GPL-3.0-or-later; see LICENSE.
No proprietary assets, executable instructions, disassembly, or original source
code belong in the source distribution. Original routines are loaded from the
user's fingerprinted executable only by the optional local research harness.

## Public references inspected

- **OpenRA**, commit `e7e9e4ad270221d7fb9725b348c75504d48c1ebd`:
  https://github.com/OpenRA/OpenRA/tree/e7e9e4ad270221d7fb9725b348c75504d48c1ebd
  GPL-3.0-or-later, Copyright The OpenRA Developers and Contributors.
  `MixFile.cs`, `PackageEntry.cs`, `BlowfishKeyProvider.cs`, `VxlReader.cs`,
  `HvaReader.cs`, `TmpTSLoader.cs`, `LCWCompression.cs`, `ImportGen2MapCommand.cs`
  informed the new bounded C++ readers and format interpretation. `Voxel.cs`
  informed HVA translation scaling and axis interpretation. Treat these portions
  as GPL-covered adaptations; preserve this attribution and LICENSE. No OpenRA
  simulation or mod is linked. Its rendering/movement behavior is not an oracle.
  The public MIX RSA modulus is format metadata, not a private cryptographic key.
- **Phobos-developers/YRpp**, commit
  `b22f1860dd7b100cad57123d4ca5d459b9020d88`:
  https://github.com/Phobos-developers/YRpp/tree/b22f1860dd7b100cad57123d4ca5d459b9020d88
  No license file was found in this snapshot. No headers or code were incorporated.
  `Facing.h`/`Dir.h`, locomotion declarations and Unit/Foot/Techno declarations
  supplied search vocabulary and structure hypotheses only.
  Milestone 5 additionally inspected Drawing/Convert/ColorScheme/IsometricTile
  declarations for naming and type hypotheses. Their headers/implementations were
  not incorporated; lighting, palette and depth primitives were located and
  verified independently in the fingerprinted base binary.
  Milestone 6 used VXL.h only as a runtime-layout lead; the base VXL loader and
  raster routines verified that layout. No YR headers or implementation were copied.
  Milestone 7 additionally inspected Tactical/Surface/BlitterFlags names and
  declarations as leads. Projection, depth, clipping and alpha behavior came from
  the pinned base routines; no reference implementation was incorporated.
  All implemented facing behavior was re-established from the base RA2 executable;
  a material division-order difference was found. No YR addresses are used.
- **Outpost 2 native**, user's sibling checkout: read-only design reference, not a
  code/library dependency. No source from it was copied into this project.

## Native linked libraries (tested development versions)

| Library | Version | License | Use |
| --- | --- | --- | --- |
| SDL3 | 3.4.2 | zlib | Window, input, texture upload, debug text |
| OpenSSL | 3.6.1 | Apache-2.0 | MIX RSA/Blowfish decoding and original-data SHA-256 |
| LZO | 2.10 | GPL-2.0-or-later | Safe LZO1X map decompression; compatible GPLv3 distribution |
| zlib | SDK 1.2.12 interface | zlib | MIX CRC-32 filename IDs |

Licenses were inspected from the installed Homebrew packages (SDL3 LICENSE.txt,
OpenSSL LICENSE.txt, LZO share/doc/lzo/COPYING) and public OpenRA COPYING. These
libraries are discovered by CMake, not copied into Git. The Blowfish API is the
legacy OpenSSL block API because MIX requires that historical cipher; this is
archive interoperability, not a choice of cipher for new security functionality.

## Local tooling only

CMake 4.4.4 (BSD-3-Clause), Unicorn 2.1.4 (GPL-2.0, plus dependency notices),
Capstone 5.0.9 (BSD), pefile 2024.8.26 (MIT) and macOS bsdtar/libarchive (BSD)
are build/import/research tools, not linked into the application. Python and its
virtual environment remain local. The temporary research probe used PyCryptodome
3.24.0; it is not required by the checked-in workflow or native reader.

No game content was downloaded. Public reference repositories and Python build/test
packages were the only network downloads. Nothing has been published externally.
