# `gtworld-r` review

Repository: [CLOEI/gtworld-r](https://github.com/CLOEI/gtworld-r)

The repository is cloned at [`gtworld-r/`](gtworld-r/). I fetched `origin` and confirmed the checked-out `main` is at commit `b03fe69` (2026-02-11, “Merge pull request #3 from ToyFarms/main”); no newer remote commit was available during this check.

## Findings

- `src/lib.rs` parses the same broad world.dat structure as `contoh.go`: version and flags, world name, dimensions and tile count, five skipped bytes, tile records, twelve skipped bytes, dropped items, and weather fields.
- The Rust extra tile type switch is substantially the same as `contoh.go`. Its covered type IDs are 1–4, 6–12, 14–28 (with gaps), 30–45 (with gaps), 47–63, 65–69, 72–75, 77, 79–81. The field shapes generally agree with the Go parser and `struct.go`.
- Rust includes an extra tile-level CBOR step after the regular extra payload for foreground IDs 15376, 15546, 3548, 12598, 14662, 14666, and the Bountiful root IDs 8624 through 8714 in steps of 6. It reads a `u32` byte length followed by that many CBOR bytes. This behavior is absent from `contoh.go` and is important to avoid shifting subsequent tiles for those foreground items.
- Rust parses all tile IDs in sequence and derives coordinates as `x = index % width`, `y = index / width`. It also validates the tile count and item IDs. The Go code already does the coordinate derivation; the Rust input checks are useful when porting to C++.
- The Rust code has the same questionable `CookingOven` layout as Go: it reads temperature, ingredient count, ingredient pairs, then three `u32`s. The Go file contains a stale `Seek(4)` followed by a comment that says it does not skip; that seek would move the cursor incorrectly. Rust does not have that extra seek.

## Relevance to `world.h`

Use Rust as the newest available reference for the world framing, ordinary extra tile payloads, and the CBOR foreground-item tail. Keep the Ghidra findings in `added.md` visible as a separate source of evidence: there are known conflicts (including type 1 and several version/item-dependent cases), so the Rust implementation should not be described as proof of GrowLauncher’s exact native behavior. The parser should retain strict bounds checks and report unsupported or ambiguous payloads rather than silently reading beyond the packet.

No Rust build or tests were run as part of this source review.
