# Dokumentasi Penggunaan `gtworld`

Dokumentasi ini menjelaskan cara memakai parser world di `gtworld.h` dan `gtworld.cpp`.

## Rekomendasi penggunaan optimal (paling sesuai `libgrowtopia.so`)

Konfigurasi yang paling sesuai dengan jalur load `libgrowtopia.so`:

| Opsi | Nilai | Alasan |
|---|---:|---|
| `use_ghidra_extensions` | `true` | Memakai layout `TileExtra` hasil decompile `FUN_013d5884` |
| `param6_bit0` | `true` | Jalur load native meneruskan `param_3 = 1` dari `FUN_0173667c` → `FUN_013dcbbc` → `FUN_01411360` → `FUN_013c117c` → `FUN_013d5884`/`FUN_013c17ac` |
| `tile_version` | `0` | Default `param_8`; isi sesuai nilai caller jika tersedia |
| `decode_ghidra_common_tail` | `false` atau `true`* | Native memproses common tail di `FUN_013d5884`; parser membuatnya opt-in karena butuh mapping flag item native |
| Selector khusus (`type31_*`, `type48_*`, `type71_*`) | `false`/lookup caller | Keputusan bergantung state internal caller, bukan hanya isi `world.dat` |

\* Aktifkan `decode_ghidra_common_tail = true` disertai `item_flags_lookup`
dengan mapping native `ItemInfo+0x65` bila metadata flag item tersedia. Untuk
parsing file `world.dat` mandiri tanpa tabel flag native, biarkan `false`
(nilai default) agar tidak terjadi desync. Pada keempat file test, kedua
konfigurasi menghasilkan output yang sama karena `tails = 0`.

Contoh pemakaian optimal:

```cpp
#include "gtworld.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::ifstream file("test/world.dat", std::ios::binary);
    std::vector<uint8_t> bytes(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());

    gtworld::World::ParseOptions options;
    options.use_ghidra_extensions = true;       // default
    options.param6_bit0 = true;                 // default, sesuai jalur load native
    options.tile_version = 0;                   // default param_8
    options.decode_ghidra_common_tail = false;  // default aman untuk file mandiri

    gtworld::World world;
    try {
        world.parse(bytes, options);
    } catch (const std::exception& error) {
        std::cerr << "Parse gagal: " << error.what() << "\n";
        return 1;
    }

    std::cout << world.name << ": " << world.tiles.size() << " tile\n";
}
```

Bila ingin validasi item dan pengecekan harvestable sekaligus:

```cpp
auto items = load_from_file("item_decoder/items.dat");
world.parse(bytes, items, options);
```

Untuk fidelity common tail penuh (native `FUN_013d5884`) bila tabel flag item
native sudah tersedia:

```cpp
options.decode_ghidra_common_tail = true;
options.item_flags_lookup = [&](uint16_t item_id) -> uint8_t {
    // word2 = u32 pada blok 80 byte item di items.dat offset +8
    // return gtworld::ghidra_item_flags_from_extra_block_word2(word2);
    (void)item_id;
    return 0x00; // placeholder; jangan dipakai untuk produksi
};
```

Default `ParseOptions` (`use_ghidra_extensions = true`, `param6_bit0 = true`,
`tile_version = 0`, common tail nonaktif) sudah sama dengan rekomendasi di atas.

## Ringkasan API

```cpp
namespace gtworld {

class World {
public:
    struct ParseOptions {
        bool use_ghidra_extensions = true;
        bool decode_ghidra_common_tail = false;
        bool param6_bit0 = true;
        uint32_t tile_version = 0;
        bool type48_special_values = false;
        bool type48_later_text = false;
        bool type71_nested_object = false;
        bool type31_nested_available = false;
        bool common_tail_star_selector = false;

        std::function<bool(const Tile&)> type48_special_values_lookup;
        std::function<bool(const Tile&)> type48_later_text_lookup;
        std::function<bool(const Tile&)> type71_nested_object_lookup;
        std::function<bool(const Tile&)> type31_nested_available_lookup;
        std::function<bool(const Tile&)> common_tail_star_selector_lookup;
        std::function<uint32_t(uint16_t)> grow_time_lookup;
        std::function<uint8_t(uint16_t)> item_flags_lookup;
    };

    void parse(const uint8_t* data, size_t size);
    void parse(const uint8_t* data, size_t size, const ParseOptions& options);
    void parse(const std::vector<uint8_t>& data);
    void parse(const std::vector<uint8_t>& data, const ParseOptions& options);

    void parse(const uint8_t* data, size_t size,
               const std::vector<Item>& item_database);
    void parse(const uint8_t* data, size_t size,
               const std::vector<Item>& item_database,
               const ParseOptions& options);
    void parse(const std::vector<uint8_t>& data,
               const std::vector<Item>& item_database);
    void parse(const std::vector<uint8_t>& data,
               const std::vector<Item>& item_database,
               const ParseOptions& options);
};

}
```

Default `ParseOptions`:

| Opsi | Default | Keterangan |
|---|---:|---|
| `use_ghidra_extensions` | `true` | Memakai layout `TileExtra` sesuai Ghidra/libgrowtopia |
| `param6_bit0` | `true` | Nilai `param_6 & 1` dari caller `FUN_013dcbbc` |
| `tile_version` | `0` | Nilai `param_8` dari caller |
| `decode_ghidra_common_tail` | `false` | Decode common tail; butuh `item_flags_lookup` |
| `type48_special_values` | `false` | Fallback branch khusus Portrait |
| `type48_later_text` | `false` | Fallback branch khusus Portrait |
| `type71_nested_object` | `false` | Fallback branch UnknownType71 |
| `type31_nested_available` | `false` | Fallback branch SilkWorm |
| `common_tail_star_selector` | `false` | Paksa selector common tail `'*'`; `false` memakai default native `extra_type == 0x2a` bila lookup tidak diisi |

Jika callback `*_lookup` diisi, nilainya mengalahkan fallback boolean. Khusus
`common_tail_star_selector`, urutannya: lookup (jika ada) → boolean `true`
memaksa aktif → bila lookup tidak ada dan boolean `false`, dipakai kondisi
native `tile.extra_type == 0x2a`. Untuk memaksa nonaktif, isi lookup yang
mengembalikan `false`.

---

## 1. Parse dasar

Default sekarang memakai layout Ghidra dan `param6_bit0 = true`.

```cpp
#include "gtworld.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::ifstream file("test/world.dat", std::ios::binary);
    std::vector<uint8_t> bytes(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());

    gtworld::World world;

    try {
        world.parse(bytes.data(), bytes.size());

        std::cout << "Name   : " << world.name << "\n";
        std::cout << "Size   : " << world.width << " x " << world.height << "\n";
        std::cout << "Tiles  : " << world.tiles.size() << "\n";
        std::cout << "Status : " << world.parseStatus << "\n";
    } catch (const std::exception& error) {
        std::cerr << "Parse gagal: " << error.what() << "\n";
        std::cerr << "parseError: " << world.parseError << "\n";
        return 1;
    }
}
```

Catatan:

- `parse()` melempar exception saat gagal.
- `parseStatus` berisi `"success"` atau `"failed"`.
- `parseError` berisi pesan error terakhir.
- `is_error` juga diset saat parsing gagal.

---

## 2. Mengatur `ParseOptions`

### `param6 = 0`

Digunakan hanya jika caller memang meneruskan `param_6 & 1 == 0`. Pada empat
file di folder `test/`, mode Ghidra dengan `param6_bit0 = false` gagal/misalign.

```cpp
gtworld::World world;
gtworld::World::ParseOptions options;

options.use_ghidra_extensions = true;
options.param6_bit0 = false;

world.parse(bytes, options);
```

### Layout Rust lama (kompatibilitas)

Untuk penggunaan yang paling sesuai dengan `libgrowtopia.so`, tetap gunakan
mode Ghidra. Mode Rust hanya untuk kompatibilitas dengan layout `gtworld-r` lama.

```cpp
gtworld::World::ParseOptions options;
options.use_ghidra_extensions = false;
options.param6_bit0 = true;

world.parse(bytes, options);
```

### Mengatur `tile_version` / `param_8`

```cpp
gtworld::World::ParseOptions options;
options.tile_version = 19;

world.parse(bytes, options);
```

`tile_version` memengaruhi beberapa cabang, misalnya:

- `DataBedrock`
- `Portrait`
- `UnknownType70`
- `UnknownType71`
- `UnknownType76`
- `TesseractManipulator`

---

## 3. Parse dengan `item_database`

Gunakan overload yang menerima `std::vector<Item>` untuk validasi item dan perhitungan harvestable.

```cpp
#include "gtworld.h"
#include "item_decoder/item_decoder.h"

#include <iostream>
#include <vector>

int main() {
    auto items = load_from_file("item_decoder/items.dat");

    std::vector<uint8_t> bytes = /* isi file world.dat */;

    gtworld::World world;

    try {
        world.parse(bytes, items);

        for (uint32_t y = 0; y < world.height; ++y) {
            for (uint32_t x = 0; x < world.width; ++x) {
                if (world.is_harvestable(x, y, items)) {
                    std::cout << "Harvestable: (" << x << ", " << y << ")\n";
                }
            }
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        return 1;
    }
}
```

Dengan `ParseOptions`:

```cpp
gtworld::World::ParseOptions options;
options.param6_bit0 = true;

world.parse(bytes, items, options);
```

### Harvestable helpers

```cpp
bool a = world.is_tile_harvestable(tile, items);
bool b = world.is_harvestable(x, y, items);

std::vector<std::pair<uint32_t, uint32_t>> positions =
    world.get_harvestable_positions(items);

std::vector<std::pair<uint32_t, uint32_t>> sample = {{0, 0}, {1, 0}};
std::vector<bool> results = world.are_harvestable(sample, items);
```

`Tile::harvestable(items)` juga bisa dipanggil langsung:

```cpp
bool ready = tile.harvestable(items);
```

---

## 4. Mengakses tile

Setiap tile memiliki field:

```cpp
tile.foreground_item_id;
tile.background_item_id;
tile.parent_block_index;
tile.flags;
tile.flags_number;
tile.x;
tile.y;
tile.tile_type;
tile.extra_type;
tile.extra_data_raw;
tile.ghidra_common_tail;
tile.cbor_data;
tile.cbor;
```

### Cek flag tile

`TileFlags` menyediakan field publik sesuai Ghidra:

```cpp
if (tile.flags.has_extra_data) {
    // ...
}

if (tile.flags.has_parent) {
    // ...
}

if (tile.flags.is_on) {
    // ...
}
```

API lama tetap tersedia:

```cpp
if (tile.flags.contains(gtworld::TileFlags::HAS_EXTRA_DATA)) {
    // ...
}

uint16_t raw = tile.flags.to_u16();
```

### Nama tipe extra

```cpp
std::cout << gtworld::TileTypeToString(tile.tile_type) << "\n";
```

Atau alias:

```cpp
std::cout << gtworld::tile_type_to_string(tile.tile_type) << "\n";
```

### Ambil struct tipe tertentu

Gunakan `std::get_if<T>`:

```cpp
if (const auto* sign = std::get_if<gtworld::Sign>(&tile.tile_type)) {
    std::cout << "Sign: " << sign->text
              << " flags=" << static_cast<int>(sign->flags) << "\n";
}

if (const auto* door = std::get_if<gtworld::Door>(&tile.tile_type)) {
    std::cout << "Door: " << door->text
              << " owner=" << door->owner_uid << "\n";
}

if (const auto* lock = std::get_if<gtworld::Lock>(&tile.tile_type)) {
    std::cout << "Lock settings=" << static_cast<int>(lock->settings)
              << " owner=" << lock->owner_uid
              << " access_count=" << lock->access_count << "\n";
}

if (const auto* seed = std::get_if<gtworld::Seed>(&tile.tile_type)) {
    std::cout << "Seed time=" << seed->time_passed
              << " grow_time=" << seed->grow_time
              << " has_grow_time=" << seed->has_grow_time
              << " ready=" << seed->ready_to_harvest << "\n";
}

if (const auto* portrait = std::get_if<gtworld::Portrait>(&tile.tile_type)) {
    std::cout << "Portrait: " << portrait->label << "\n";
}

if (const auto* signal = std::get_if<gtworld::FishWallMount>(&tile.tile_type)) {
    std::cout << "FishWallMount: " << signal->label << "\n";
}
```

---

## 5. Mengakses raw payload

```cpp
for (const auto& tile : world.tiles) {
    std::cout << "extra_type=" << static_cast<int>(tile.extra_type)
              << " payload_size=" << tile.extra_data_raw.size()
              << " common_tail_size=" << tile.ghidra_common_tail.size()
              << " cbor_size=" << tile.cbor_data.size()
              << "\n";
}
```

`extra_data_raw` berisi byte payload khusus tipe extra, tanpa byte `extra_type`, common tail, dan CBOR.

---

## 6. Mengakses CBOR

`tile.cbor` berisi `std::optional<CborValue>`.

```cpp
for (const auto& tile : world.tiles) {
    if (!tile.cbor.has_value()) {
        continue;
    }

    std::cout << "CBOR tile fg=" << tile.foreground_item_id << "\n";
    std::cout << tile.cbor->to_json() << "\n";
}
```

### Mengakses isi `CborValue`

```cpp
const gtworld::CborValue& value = *tile.cbor;

if (value.is_map()) {
    if (const gtworld::CborValue* name = value.find("name")) {
        if (name->is_string()) {
            std::cout << "name = " << name->string << "\n";
        }
    }
}

if (value.is_array()) {
    for (const auto& item : value.array) {
        std::cout << item.to_json() << "\n";
    }
}

if (value.is_unsigned()) {
    std::cout << "unsigned = " << value.unsigned_integer << "\n";
}
```

Helper manual:

```cpp
gtworld::CborValue decoded = gtworld::cbor_decode(tile.cbor_data);

std::string json = gtworld::cbor_to_json(tile.cbor_data);

std::string json2 = decoded.to_json();
```

Tipe `CborValue::Kind`:

- `Null`
- `Bool`
- `Integer`
- `Unsigned`
- `Float`
- `String`
- `Bytes`
- `Array`
- `Map`

### Aturan pembacaan CBOR mode Ghidra

Di `libgrowtopia.so`, CBOR dibaca lewat `FUN_013c117c` → `FUN_013c17ac` hanya
saat `world.version > 20`. Di dalam `FUN_013c17ac`:

- Object trailing-data dibuat per item oleh `FUN_0133e368`.
- Jika `vtable+0x20` melaporkan `1` dan `param6_bit0 = true`, object ditolak
  dan CBOR tidak dibaca. Item yang terverifikasi: `12598` (Offering Table) dan
  `14668` (Reception Desk); keduanya hanya dibaca saat `param6_bit0 = false`.
- Batas versi minimum (`vtable+0x28`):
  - `3548` (Battle Pet Cage): `world.version >= 24`
  - root bountiful `8624..8714` dengan langkah `6`: `world.version >= 25`
  - item lain: `0` (tidak ada batas tambahan)
- Jika `world.version <` versi minimum, tidak ada CBOR yang dibaca; saat
  `param6_bit0 = false` native hanya memanggil `vtable+0x30`.
- Format payload: `u32 length` diikuti `length` byte. Jika `length == 0`,
  decoder CBOR native dilewati dan `tile.cbor` tetap `std::nullopt` (sementara
  `tile.cbor_data` kosong).

Daftar item yang dibuatkan object CBOR dan dipakai parser Ghidra:
`15376`, `15546`, `14662`, `14666`, `16094`, `3548`, `12598`, `14668`, serta
root `8624, 8630, 8636, ..., 8714` (16 item, langkah 6). Item `16094`
(Weather Machine - Concert Lights) ikut termasuk.

Mode Rust (`use_ghidra_extensions = false`) tetap memakai daftar lama tanpa
gating versi/`param6_bit0`.

---

## 7. Mengaktifkan common tail

Common tail membutuhkan lookup flag item. Nilai yang dikembalikan
`item_flags_lookup` adalah byte native `ItemInfo+0x65`; parser memakai bit
`0x02`:

- `FUN_013d5884` menguji `(ItemInfo[0x65] >> 1) & 1` (mask `0x02`).
- `ItemInfo+0x64` adalah field `u32` yang dimuat dari blok 80 byte item di
  `items.dat` pada offset `+8` (u32 index 2, byte 8..11).
- Bit 1 dari `ItemInfo+0x65` adalah bit 9 (`0x200`) dari word tersebut, jadi:

```text
return (word2 & 0x200) ? 0x02 : 0x00;
```

Helper `gtworld::ghidra_item_flags_from_extra_block_word2(word2)` disediakan
untuk mapping ini. `item_decoder::Item` saat ini belum menyimpan word tersebut,
jadi lookup perlu dibangun dari `items.dat` mentah atau tabel precomputed.

```cpp
gtworld::World::ParseOptions options;
options.use_ghidra_extensions = true;
options.decode_ghidra_common_tail = true;

options.item_flags_lookup = [](uint16_t item_id) -> uint8_t {
    // word2 = u32 dari blok 80 byte items.dat untuk item_id pada offset +8.
    // return gtworld::ghidra_item_flags_from_extra_block_word2(word2);
    (void)item_id;
    return 0x00;
};

gtworld::World world;
world.parse(bytes, options);
```

Jika `decode_ghidra_common_tail = true` tetapi `item_flags_lookup` kosong,
parser akan melempar error.

Byte hasil decode common tail disimpan di:

```cpp
tile.ghidra_common_tail;
```

### Layout byte common tail (terverifikasi dari `FUN_013d5884`)

Urutan byte mengikuti flag dan kondisi dari object extra:

- Jika `(item_flags & 0x02) == 0`:
  - Jika `foreground_item_id == 0x1992` dan `world.version > 4`:
    - `24` byte (enam `u32`)
    - `+8` byte jika `world.version >= 11 && !param6_bit0`
      (`u64` di extra object `+0x130`)
    - `+4` byte jika `world.version >= 15` (`u32` di extra object `+0x110`)
    - Total bisa `24`, `28`, `32`, atau `36` byte.
  - Selain itu, jika selector `'*'` aktif dan `world.version >= 11` serta
    `!param6_bit0`: `8` byte (`u64` di extra object `+0x130`).
    Default native selector: `tile.extra_type == 0x2a` (`'*'`), sesuai
    pengecekan `*(char*)(extra_object + 8) == '*'`.
- Jika `(item_flags & 0x02) != 0`:
  - `+1` byte jika `foreground_item_id != 0x16b6`
  - `+16` byte (empat `u32` di extra object `+0xe0..+0xec`)
  - Total `16` atau `17` byte.

Catatan verifikasi: pada empat sampel `test/`, tabel flag native yang
diinferensi (`(word2 & 0x200) ? 0x02 : 0`) membuat seluruh sample selesai dengan
`status=success`, `tiles=6000`, jumlah dropped/CBOR tetap, dan `tails=0`.

---

## 8. Callback kondisi khusus

Beberapa branch di Ghidra bergantung pada state caller, bukan hanya isi file world.

```cpp
gtworld::World::ParseOptions options;

options.type31_nested_available_lookup = [](const gtworld::Tile& tile) {
    (void)tile;
    return false;
};

options.type48_special_values_lookup = [](const gtworld::Tile& tile) {
    (void)tile;
    return false;
};

options.type48_later_text_lookup = [](const gtworld::Tile& tile) {
    (void)tile;
    return false;
};

options.type71_nested_object_lookup = [](const gtworld::Tile& tile) {
    (void)tile;
    return false;
};

options.common_tail_star_selector_lookup = [](const gtworld::Tile& tile) {
    (void)tile;
    return false;
};

options.grow_time_lookup = [](uint16_t item_id) -> uint32_t {
    (void)item_id;
    return 0;
};

gtworld::World world;
world.parse(bytes, options);
```

Jika callback tidak diisi, parser memakai nilai boolean pada `ParseOptions`;
khusus `common_tail_star_selector`, bila lookup tidak ada dan boolean `false`,
parser memakai default native `tile.extra_type == 0x2a`.

Untuk produksi, isi callback selector dengan kondisi aktual caller/state object
native; jangan mengandalkan nilai tetap jika state per tile dapat berubah.
Pada keempat file test, type 31, 48, dan 71 tidak muncul sehingga callback
tersebut tidak memengaruhi hasil parsing.

---

## 9. Konfigurasi `param6`

`param6` di decompile bukan dibaca dari `world.dat`, melainkan berasal dari argumen pemanggil:

```text
FUN_013dcbbc.param_3 & 1
  -> FUN_01411360.param_5
  -> FUN_013c117c.param_6
  -> FUN_013d5884.param_6
```

Karena itu nilainya dikontrol lewat opsi:

```cpp
gtworld::World::ParseOptions options;
options.param6_bit0 = true;   // atau false
```

Untuk empat sampel di folder `test/` pada mode Ghidra (`use_ghidra_extensions = true`):

- `param6_bit0 = true` berhasil mem-parse 6000 tile.
- `param6_bit0 = false` gagal / misalign.

Mode Rust tidak menjalankan cabang-cabang khusus Ghidra, sehingga `param6_bit0`
tidak memengaruhi hasilnya.

Jangan hardcode nilai ini di parser; jika suatu saat menemukan jalur caller dengan nilai berbeda, cukup ubah `options.param6_bit0`.

---

## 10. Error handling

Contoh lengkap:

```cpp
gtworld::World world;

try {
    world.parse(bytes, options);
} catch (const gtworld::ParseError& error) {
    std::cerr << "ParseError: " << error.what() << "\n";
    std::cerr << "parseStatus: " << world.parseStatus << "\n";
    std::cerr << "parseError: " << world.parseError << "\n";
    return 1;
} catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
}

if (world.parseStatus != "success") {
    std::cerr << "Parse tidak berhasil: " << world.parseError << "\n";
    return 1;
}
```

---

## 11. Contoh build

```bash
g++ -std=c++17 -O2 -I. \
    gtworld.cpp \
    item_decoder/item_decoder.cpp \
    main.cpp \
    -o world_parser
```

Untuk compile header/library saja tanpa menjalankan:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -c gtworld.cpp
```

---

## 12. Hasil pengecekan terhadap 4 file test

Pengujian dilakukan pada empat file di folder `test/` dengan konfigurasi yang
paling sesuai `libgrowtopia.so`: `use_ghidra_extensions = true`,
`param6_bit0 = true`, `tile_version = 0`, dan
`decode_ghidra_common_tail = false` (kecuali pengujian common tail).

Semua file memiliki header `version = 25`, ukuran `100 x 60`, dan
`tile_count = 6000`. Keempatnya berhasil diparse dengan
`parseStatus = "success"` dan `is_valid() == true`.

| File | Nama | Flags | Dropped (count / parsed / last UID) | Base / current weather | CBOR tile | Extra types | Common tail |
|---|---:|---:|---:|---|---:|---:|---:|
| `test/world.dat` | AYHCO | 64 | 4538 / 4538 / 4538 | 0 / 0 (Default / Default) | 2574 | 4 | 0 |
| `test/SURG.dat` | SURG | 96 | 85 / 85 / 461 | 45 / 20 (Surgery / SnowyNight) | 10 | 13 | 0 |
| `test/BUYROOT.dat` | BUYROOT | 64 | 25 / 25 / 25 | 0 / 17 (Default / Comet2) | 18 | 10 | 0 |
| `test/PETQ.dat` | PETQ | 96 | 26 / 26 / 26 | 0 / 35 (Default / Autumn) | 42 | 15 | 0 |

Rincian tile CBOR yang berhasil didekode:

- `world.dat`: 2574 tile, semuanya foreground ID `8642`.
- `SURG.dat`: 10 tile = `14662` ×1 dan `14666` ×9.
- `BUYROOT.dat`: 18 tile = `3548` ×1, `8630` ×2, `8636` ×1, `8660` ×1,
  `8678` ×1, `8684` ×1, `8690` ×1, `8702` ×2, `8708` ×7, `8714` ×1.
- `PETQ.dat`: 42 tile = `3548` ×40, `14662` ×1, dan `14666` ×1.

Hasil pengecekan matriks:

- **Mode Ghidra, `param6_bit0 = true`**
  - `tile_version = 0`: 4/4 berhasil, 6000 tile.
  - `tile_version = 8`: 4/4 berhasil dan output JSON identik dengan
    `tile_version = 0`.
  - `tile_version = 19` dan `23`: 4/4 gagal (format file test tidak cocok
    dengan layout `param_8` tersebut).
- **Mode Ghidra, `param6_bit0 = false`**: 4/4 gagal/misalign untuk semua
  `tile_version` yang diuji.
- **Mode Rust (`use_ghidra_extensions = false`)**: 4/4 berhasil untuk
  `param6_bit0` 0/1 dan `tile_version` 0/8/19/23.
- **Perbandingan dengan referensi `ghidra-final/example.exe`**: seluruh
  kombinasi yang sukses (40 kombinasi) menghasilkan JSON byte-identik; 24
  kombinasi sisanya gagal di keduanya.
- **Output referensi**: JSON mode Ghidra keempat file byte-identik dengan
  `example/*-ghidra.json`; mode Rust `world.dat` byte-identik dengan
  `example/world-rust.json`.

Hasil pengecekan common tail dengan mapping flag native
`(extra_block_word2 & 0x200) ? 0x02 : 0x00`:

- `decode_ghidra_common_tail = true` berhasil untuk keempat file: `success`,
  6000 tile, jumlah dropped/CBOR tetap, dan `ghidra_common_tail` kosong
  (`tails = 0`).
- Tidak ada tile pada keempat file yang memicu pembacaan common tail: tidak ada
  foreground `0x1992`/`0x16b6` dan tidak ada item dengan bit native `0x02`.
  Setiap file memang memiliki 1 tile `extra_type = 42` (`'*'`), tetapi cabang
  star common tail hanya aktif saat `param6_bit0 = false`.
- Pada `items.dat` versi 27, bit native tersebut dimiliki oleh 67 item (contoh:
  `5814` Guild Lock); tidak ada item yang muncul di keempat file test yang
  memilikinya.

Overload `world.parse(bytes, items, options)` dengan
`item_decoder/items.dat` juga berhasil untuk keempat file (`is_valid() == true`)
dengan jumlah harvestable: `world.dat` 60, `SURG.dat` 0, `BUYROOT.dat` 21,
`PETQ.dat` 0.

---

## 13. Alur pemakaian yang disarankan

1. Baca file world ke `std::vector<uint8_t>`.
2. Siapkan `World::ParseOptions` dengan konfigurasi optimal:
   - `use_ghidra_extensions = true`
   - `param6_bit0 = true`
   - `tile_version = 0`
   - `decode_ghidra_common_tail = false` (atau `true` bila menyediakan
     `item_flags_lookup` native)
3. Panggil `world.parse(bytes, options)` atau `world.parse(bytes, items, options)`.
4. Periksa `world.parseStatus == "success"` sebelum membaca hasil.
5. Iterasi `world.tiles`.
6. Gunakan `std::get_if<T>` atau `TileTypeToString` untuk membaca tipe extra.
7. Gunakan `world.is_harvestable(...)` jika membutuhkan pengecekan harvestable.
8. Baca `tile.cbor->to_json()` untuk tile yang memiliki payload CBOR.
