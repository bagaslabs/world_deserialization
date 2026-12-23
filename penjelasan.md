# Penjelasan parser `world.h`

## Cakupan

`world.h` membaca satu buffer `world.dat` menjadi `World`, daftar `Tile`, dropped items, dan weather. Layout utama mengikuti parser Rust `CLOEI/gtworld-r`. Payload extra tile mengikuti hasil decompile Ghidra `libgrowtopia.so`, khususnya `FUN_013d5884`. Pemanggil `FUN_013c117c` juga diperiksa untuk memahami kapan dispatcher dijalankan dan parameter apa yang diteruskannya.

Parser memilih layout Ghidra secara default (`ParseOptions::use_ghidra_extensions = true`). Type yang mempunyai nama di Rust memakai struct Rust yang sama. Case tanpa nama Rust memakai `UnknownTypeNN`. Data yang belum punya nama semantik tetap disimpan dengan nama `unknown`/`ghidra_*`, tanpa mengarang artinya. `use_ghidra_extensions = false` menjalankan layout Rust lama pada case yang memiliki cabang Rust eksplisit; opsi itu bukan pemilih universal yang menjamin seluruh type berubah ke format Rust.

## Alur frame world

Urutan pembacaan di `World::parse`:

1. `version` (`u16`) dan `flags` (`u32`).
2. Panjang nama (`u16`) dan byte nama.
3. `width`, `height`, dan `tile_count` (`u32` masing-masing).
4. Lima byte header yang belum diberi nama.
5. Untuk setiap tile: foreground, background, parent block index, flags; parent tambahan bila bit `has_parent` aktif; lalu `extra_type` dan payload bila `has_extra_data` aktif.
6. Common tail Ghidra hanya dibaca bila `decode_ghidra_common_tail` aktif; CBOR khusus item dibaca sesudahnya.
7. Dua belas byte yang belum diberi nama, dropped-item count (`u32`), last dropped UID (`u32`), lalu tiap record dropped item: ID (`u16`), X/Y (`float32`), count (`u8`), flags (`u8`), UID (`u32`). Setelah itu base/current weather dengan satu `u16` di antaranya yang di-skip. Layout ini sama dengan `DroppedItem` di Go.

Koordinat tile dihitung row-major: `x = index % width`, `y = index / width`. Ukuran integer dibaca little-endian secara eksplisit. Batas buffer dan count array diperiksa sebelum payload dibaca.

## Extra data dan sumber Ghidra

Setiap `case` di `get_extra_tile_data` menyimpan nilai pada struct terkait. Contoh: type 34 memakai `LobsterTrap`, type 61 memakai `TrainingPort`, sedangkan type 70 memakai `UnknownType70`. Payload bersyarat hanya dikonsumsi ketika syarat Ghidra yang diketahui terpenuhi.

Beberapa case yang mudah terlewat:

- Type 1 memuat tiga string dan satu byte saat `param6` bit 0 clear; saat bit itu set, hanya satu string dan satu byte dibaca.
- Type 3 memakai access count dan UID, kemudian field tambahan berdasarkan versi.
- Type 25 memuat string, count, nilai, dan array; ada string opsional untuk versi/kondisi tertentu.
- Type 33 payload diputuskan dari `param6` dan foreground item `0x0d42`, sesuai branch dispatcher.
- Type 42, 48, 55, 69–71 memiliki field tambahan yang bergantung versi atau state object.
- Type 37 (`PetTrainer`) mengikuti urutan Ghidra: nama, jumlah pet, `unknown_1`, lalu daftar ID pet. Ghidra juga membaca string tambahan ketika world version lebih dari 23 dan `param6` bit 0 clear.
- Type 46 dipetakan ke marker kosong `Spotlight` dari enum Rust. Ghidra tidak punya arm `0x2e`, jadi tidak ada byte payload yang dibaca.
- Type 65 tidak punya payload di switch Ghidra. Skip 17 byte hanya dipakai pada mode Rust lama (`use_ghidra_extensions = false`).
- Type 5 dan 82 tidak punya arm payload eksplisit. Type 17, 22, dan 29 juga tidak mengonsumsi payload per-type; arm 22/29 hanya mengatur state internal.

`added.md` berisi daftar layout byte Ghidra per type. Kode di header memuat implementasinya, sementara file ini menjelaskan syarat dan pemakaian.

## Informasi dari caller yang tidak ada di `world.dat`

Decompiler menunjukkan beberapa keputusan bergantung pada nilai yang disediakan caller atau item database. Header tidak bisa menyimpulkan semuanya hanya dari byte world. `ParseOptions` menyediakan input untuk konteks tersebut:

- `param6_bit0`: bit dari argumen dispatcher. Beberapa type memakai bit ini untuk memilih apakah field tambahan ada.
- `decode_ghidra_common_tail`: opt-in karena standalone `world.dat` bisa tidak membawa common tail tersebut. Saat aktif, wajib menyediakan `item_flags_lookup`.
- `item_flags_lookup`: Ghidra menguji bit `0x02` pada byte `ItemInfo + 0x65`. Kode item decoder yang tersedia belum membuktikan field native itu sama dengan `ItemFlag::editable`. Contoh menyediakan pemetaan sementara hanya untuk eksperimen; jangan aktifkan common tail untuk hasil otoritatif sampai mapping native tersebut diverifikasi. Mode Ghidra yang dipakai pada contoh di bawah menonaktifkan common tail dan tetap membaca seluruh tile serta dropped items pada `world.dat` ini.
- `tile_version`: merepresentasikan argumen `param_8` Ghidra dan berbeda dari world version di header. Default `0`; isi dari caller bila tersedia.
- `grow_time_lookup`: data item eksternal untuk menghitung waktu tumbuh/siap panen.
- `type31_nested_available_lookup`, `type48_special_values_lookup`, `type48_later_text_lookup`, `type71_nested_object_lookup`, `common_tail_star_selector_lookup`: keputusan per-tile untuk branch yang membaca object internal atau selector dari caller. Isi callback memakai kondisi yang telah diverifikasi dari caller/item metadata. Callback tetap disediakan karena state object native tidak tersimpan utuh di `world.dat`.

Jangan mengisi callback selector dengan nilai tetap untuk data produksi jika keadaan per tile bisa berubah. `example.cpp` memakai `false` sebagai placeholder demonstrasi; ganti dengan hasil lookup dari konteks aktual sebelum mengandalkan hasil parse. Jika branch sebenarnya aktif tetapi callback mengembalikan `false`, parser akan kehilangan field dan offset tile selanjutnya menjadi salah.

## Hasil parse dan error

`parseStatus` bernilai `success` atau `failed`. Saat gagal, pesan ada di `parseError` dan hasil tile parsial dibersihkan. Contoh penggunaan mengecek status sebelum membaca hasil, lalu menulis satu object JSON untuk setiap tile ke file output.

Setiap object tile di JSON menyimpan koordinat, foreground/background ID, flags, nama type hasil variant, payload extra mentah sebagai hex, common tail sebagai hex, dan CBOR sebagai hex. Byte mentah dipertahankan agar field tambahan tetap bisa diperiksa tanpa membuang data. `tile.cbor_data` belum didekode menjadi object CBOR karena header tidak mewajibkan library CBOR.

## Build dan jalankan contoh

Header memakai C++17. Contoh:

```powershell
g++ -std=c++17 -O2 item_decoder/item_decoder.cpp example.cpp -o example.exe
.\example.exe .\world.dat - ghidra 1 0 0 .\world.json
```

Argumen keempat adalah `param6 & 1`, argumen kelima adalah `param_8`, argumen keenam memilih common tail. Pada `world.dat` workspace, Ghidra mode yang cocok adalah `param6=1`, `param_8=0`, common tail nonaktif. Hasil verifikasi: 6000 tile dan 4538 dropped items terbaca, dengan `last_dropped_item_uid = 4538`. Jika common tail diaktifkan, isi argumen kedua dengan path item database; pemetaan field `ItemInfo + 0x65` masih perlu diverifikasi dahulu.

Mode `rust` tetap tersedia dengan perintah `example.exe .\world.dat - rust 0 0 0 .\world-rust.json`. Folder `item_decoder/` adalah salinan file dari `E:\Code\item_decoder`; folder sumber tidak diubah. JSON mencatat `parser_mode`.

## Verifikasi file tambahan

Dengan parameter Ghidra yang sama (`param6=1`, `param_8=0`, common tail nonaktif), ketiga file berikut berhasil dibaca masing-masing sebanyak 6000 tile:

| File | Dropped items | Last dropped UID | Output JSON |
|---|---:|---:|---|
| `SURG.dat` | 85 | 461 | `SURG-ghidra.json` |
| `PETQ.dat` | 26 | 26 | `PETQ-ghidra.json` |
| `BUYROOT.dat` | 25 | 25 | `BUYROOT-ghidra.json` |

Saya juga membangun parser Rust `gtworld-r` dan membandingkannya dengan output Ghidra. Ketiga hasil punya metadata world yang sama, 6000 tile, nama type yang sama pada semua tile, serta dropped items yang identik (semua field). Nilai weather di JSON Rust berupa nama enum, sedangkan JSON C++ berupa angka; nilainya cocok menurut pemetaan `WeatherType` di Rust. Output Rust pembanding: `SURG-rust-native.json`, `PETQ-rust-native.json`, dan `BUYROOT-rust-native.json`. Build Rust memakai `gtworld-r/items.dat`, karena file `item_decoder/items.dat` tidak lolos validasi ID pada parser item Rust.

Audit setelah koreksi type 37 menemukan 14 type berbeda pada SURG, 16 pada PETQ, dan 11 pada BUYROOT. Tidak ada nama type yang berbeda. Pada seluruh 18.000 tile, foreground, background, parent index, flags, dan posisi row-major cocok dengan hasil Rust; semua dropped item juga cocok. Jadi tidak ditemukan offset drift pada tiga file ini. Type 31, 48, dan 71 yang bergantung pada state object caller tidak muncul pada file-file ini. Common tail sengaja tidak diaktifkan dalam perbandingan ini, sehingga hasil tersebut memverifikasi layout file pada parameter yang diuji, bukan jalur common tail yang memerlukan lookup `ItemInfo` native.
