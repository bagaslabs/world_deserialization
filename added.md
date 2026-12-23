# Layout `TileExtra` dari `libgrowtopia.so`

Sumber: decompile langsung `FUN_013d5884` pada program `libgrowtopia.so` di Ghidra. Format di sini mengikuti gaya `contoh.go`: satu bentuk struct per ID extra. Ini adalah **layout byte yang dikonsumsi dispatcher**, bukan deklarasi C++ internal GrowLauncher.

Byte `extraType` sendiri dibaca oleh pemanggil sebelum fungsi ini, jadi tidak termasuk field struct di bawah. String memakai format `u16 length` lalu `length` byte string.

## Primitive yang dikonfirmasi di Ghidra

| Helper | Byte yang dikonsumsi |
|---|---:|
| `FUN_013d863c`, `FUN_013d874c` | 1 (`uint8`) |
| `FUN_013d866c`, `FUN_013d86d4` | 4 (`uint32`) |
| `FUN_013d8710` | 8 (`uint64`) |
| `FUN_018894c4` | `uint16 length` + string bytes |
| `FUN_01889714` | jumlah byte sesuai argumen; pada pemanggilan array di bawah adalah `count * 4` |

## Tipe per `extraType`

Field bernama `UnknownN` mempertahankan urutan Ghidra, bukan menebak nama game. Komentar kondisi merupakan bagian dari layout: beberapa type tidak memiliki ukuran payload tetap. `param_6` ditulis apa adanya karena artinya belum diberi nama pada caller.

```go
// type 1 (switch 0x01)
// Ghidra memproses tiga string dan satu byte; string yang dipakai dapat berganti
// menurut foreground item/state.
type Extra01 struct {
    Text1  string // u16 length + bytes
    Text2  string // u16 length + bytes
    Text3  string // u16 length + bytes
    Flags  uint8
}

// type 2 (switch 0x02); pilihan string bergantung item/state.
type Extra02 struct {
    Text       string // dari slot string yang dipilih dispatcher
    Unknown1   uint32
}

// type 3 (switch 0x03)
type Extra03 struct {
    Settings       uint8
    OwnerUID       uint32
    AccessCount    uint32
    AccessUIDs     []uint32 // AccessCount elemen
    VersionValue1  *uint32  // tile version > 11
    VersionValue2  *uint32  // tile version > 12
}

// type 4 (switch 0x04)
type Extra04 struct {
    TimePassed  uint32
    Unknown1    uint8
}

// types 6, 7, 12, 13 memakai layout sama.
type ExtraTextTriplet struct {
    Message1 string
    Message2 string
    Message3 string
    Unknown1 uint8
}
// Extra06, Extra07, Extra12, Extra13: ExtraTextTriplet

// types 8 dan 16
type Extra08 struct { Value uint8 }
type Extra16 struct { Value uint8 }

// type 9: field kedua hanya untuk foreground item tertentu.
type Extra09 struct {
    TimeOrValue uint32
    ItemValue   *uint32 // fg == 0x14c6, atau fg == 0x29a0 && worldVersion > 16
}

// type 10
type Extra10 struct { Value uint32; Flag uint8 }

// type 11
type Extra11 struct { Unknown1 uint32; Text string }

// type 14: ada payload tambahan yang bergantung item/version.
type Extra14 struct {
    Text             string
    Unknown1         uint8
    Unknown2         uint32
    ItemData         [18]byte
    SpecialValue1    *uint32 // jika salah satu slot berisi item 0x1650/0x273c dan tile version > 3
    SpecialValue2    *uint32 // kondisi yang sama
}

// type 15
type Extra15 struct { Value uint32 }

// types 18, 26
type Extra18 struct { Unknown1 uint8; Unknown2 uint32 }
type Extra26 struct { Unknown1 uint8; Unknown2 uint32 }

// type 19
type Extra19 struct { ItemData [18]byte }

// type 20; count + array hanya pada cabang param_6 == 0.
type Extra20 struct {
    Text   string
    Count  *uint32
    Values []uint32 // Count elemen jika cabang tersebut aktif
}

// type 21
type Extra21 struct {
    Text     string
    Unknown1 uint32
    Unknown2 uint8
}

// type 22: switch tidak mengonsumsi field; hanya reset state internal.
Extra22TYPEstruct{}

// type 23
type Extra23 struct { Value uint32 }

// type 24
type Extra24 struct {
    Value1       uint32
    Value2       uint32
    Optional1    *uint32 // param_6 bit 0 clear
    Optional2    *uint32 // param_6 bit 0 clear
}

// type 25
type Extra25 struct {
    Text           string
    Count          uint32
    Value          uint32
    Values         []uint32 // Count elemen
    OptionalText   *string  // worldVersion > 23 dan param_6 bit 0 clear
}

// type 27
type Extra27 struct { Value uint32 }

// type 28
type Extra28 struct {
    Unknown1 uint8
    Unknown2 uint32
    Unknown3 uint8
}

// type 29: tidak ada byte payload pada arm switch yang terlihat.
Extra29TYPEstruct{}

// type 30
type Extra30 struct {
    Unknown1 uint8
    Value1   uint32
    Value2   uint32
}

// type 31
type Extra31 struct {
    Unknown1       uint8
    Text           string
    Value1         uint32
    Value2         uint32
    Value3         uint32
    Unknown2       uint8
    NestedValues   *[4]uint32
}

// type 32
type Extra32 struct {
    Count  uint32
    Values []uint32 // Count elemen
}

// type 33: payload bergantung foreground item dan param_6.
type Extra33 struct {
    // Bila dispatcher masuk jalur payload: Value uint32 diikuti Text string.
    Value *uint32
    Text  *string
}

// type 34
type Extra34 struct {
    Value1 uint32 // param_6 bit 0 clear
    Value2 uint32 // param_6 bit 0 clear
}

// type 35
type Extra35 struct { Value uint32; Text string }

// type 36
type Extra36 struct { Text string; Value1 uint32; Value2 uint32; Value3 uint32 }

// type 37
type Extra37 struct {
    Text          string
    Count         uint32
    Value         uint32
    Values        []uint32 // Count elemen
    OptionalValue *uint64 // tile version > 13 dan cabang param_6 bit 0 set
}

// types 38, 39, 50, 57
type Extra38 struct { Value uint32 }
type Extra39 struct { Value uint32 }
type Extra50 struct { Value uint32 }
type Extra57 struct { Value uint32 }

// types 40, 41, 73, 78, 79
type Extra40 struct { Value uint32 }
type Extra41 struct { Value uint32 }
type Extra73 struct { Value uint32 }
type Extra78 struct { Value uint32 }
type Extra79 struct { Value uint32 }

// type 42: fields versioned langsung mengikuti branch di Ghidra.
type Extra42 struct {
    InitialFlag          uint8
    TileFlag             *uint8    // param_6 bit 0 clear
    TileVersionValues    []uint32  // 3 nilai bila tile version > 18
    TileVersionValue4    *uint32   // tambahan bila tile version > 17
    WorldVersionValues   []uint32  // 3 nilai bila world version > 18
    WorldVersionTail1    *uint32   // world version > 18 dan != 19
    WorldVersionTail2    *uint32   // world version > 18 dan != 19
}

// type 43
type Extra43 struct {
    Value1 uint32
    Value2 uint32
    Value3 uint32
    Value4 uint32
}

// type 44
type Extra44 struct {
    Unknown1 uint8
    Value    uint32
    Count    uint32
    Values   []uint32 // Count elemen
}

// type 45; seluruh payload case ini hanya pada param_6 bit 0 clear.
type Extra45 struct {
    Text     string
    Value1   uint32
    Value2   uint32
    Value3   uint32
    Value4   uint32
    Unknown1 uint8
}

// type 47
type Extra47 struct { Text string; Value uint32; Unknown1 uint8 }

// type 48
type Extra48 struct {
    Text             string
    Value1           uint32
    Value2           uint32
    Value3           uint32
    ItemValue        uint32
    ItemValues16     [3]uint16
    SpecialValues    *[2]uint32 // tile version > 3 dan syarat foreground item terpenuhi
    LaterValue       *uint32  // tile version > 8
    LaterText        *string  // world version > 22 dan salah satu item internal == 0x329e
}

// type 49
type Extra49 struct {
    Value1 uint32
    Value2 uint32
    Flag   uint8
}

// type 51: masuk cabang count/array hanya bila param_6 bit 0 clear.
type Extra51 struct {
    Count  *uint32
    Values []uint32
}

// type 52
type Extra52 struct {
    Flag1   uint8
    Flag2   uint8
    Value   uint32
}

// type 53: payload hanya pada param_6 bit 0 set.
type Extra53 struct { Value1 uint32; Value2 uint32 }

// type 54
type Extra54 struct { Text string }

// type 55
type Extra55 struct {
    Value1         uint32
    Count          uint32
    Values         []uint32 // Count elemen
    Value2         uint32
    OptionalValue  *uint64 // tile version > 13
}

// type 56
type Extra56 struct { Text string; Value uint32 }

// type 58: field ini hanya bila param_6 bit 0 clear.
type Extra58 struct {
    Flag  uint8
    Value uint32
    Text  string
}

// type 59: fields hanya bila param_6 bit 0 clear.
type Extra59 struct {
    Text1 string
    Text2 string
    Flag  uint8
}

// type 60
type Extra60 struct { Value uint32; Flag uint8 }

// type 61: tiga record nested; setiap record punya count pasangan uint32.
type Extra61 struct {
    Records [3]Extra61Record
}

type Extra61Record struct {
    Values  [24]uint32 // slot tetap sebelum Count; beberapa ditafsirkan sebagai boolean internal
    Count   uint32
    Pairs   [][2]uint32
}

// type 62: record nested bila object internal tersedia.
type Extra62 struct {
    Value1 uint32
    Value2 uint32
    Flag1  uint8
    Flag2  uint8
    Tail   *uint32 // bila param_6 bit 0 set
}

// type 63
type Extra63 struct {
    Count   uint32
    Commands []Extra63Command
    Value1  uint32
    Value2  uint32
}

type Extra63Command struct {
    Value1  uint32
    Flag    uint8
    Value2  uint32
    Value3  uint32
    Unknown [4]byte
    Text    string
}

// type 64 (switch case 0x40): hanya satu string.
type Extra64 struct { Text string }

// type 65: tidak ada arm switch eksplisit. Go saat ini skip 17 byte, belum cocok.
Extra65TYPEstruct{} // hanya berdasarkan switch; common tail masih mungkin

// type 66 (switch case 0x42)
type Extra66 struct { Flag uint8 }

// type 67
type Extra67 struct {
    Value1 uint32
    Value2 uint32
    Count  uint32
    Values []uint32 // Count elemen
}

// type 68
type Extra68 struct {
    Value1 uint32
    Text1  string
    Text2  string
    Count  uint32
    Values []uint32 // Count elemen
}

// types 69, 70
type Extra69 struct {
    Value1       uint32
    Value2       uint32
    Value3       uint32
    VersionValue *uint32 // tile version > 7
}
type Extra70 struct { Value1 uint32; Value2 uint32; Value3 uint32; VersionValue *uint32 }

// type 71
type Extra71 struct {
    Value1        uint32
    Value2        uint32
    Value3        uint32
    VersionValue  *uint32 // tile version > 7
    NestedValues  *[2]uint32
    NestedFlags   *[2]uint8
    TailValue1    uint32
    TailValue2    uint32
}

// type 72
type Extra72 struct { Value1 uint32; Value2 uint32; Value3 uint32 }

// type 74: strings hanya ketika param_6 bit 0 clear.
type Extra74 struct { Text1 string; Text2 string; Text3 string }

// type 75
type Extra75 struct { Value uint32; Text string }

// type 76: hanya bila nested object tersedia; tiga record, lalu pasangan u32 dinamis.
type Extra76 struct {
    Records [3]Extra76Record
}

type Extra76Record struct {
    FixedValues [24]uint32 // sebagian slot dikonversi menjadi bool oleh object internal
    PairCount   uint32
    Pairs       [][2]uint32
}

// type 77
type Extra77 struct {
    Value  uint32
    Count  uint32
    Values []uint32 // Count elemen
}

// type 80
type Extra80 struct { Value1 uint32; Value2 uint32; Value3 uint32 }

// type 81
type Extra81 struct { Value1 uint32; Value2 uint32 }
```

### Type tanpa arm khusus

Tidak ada arm switch eksplisit untuk extra type `5`, `17`, `46`, `65`, dan `82` (`0x52`). Ini berarti dispatcher tidak mengonsumsi payload per-type di switch; tetap ada kemungkinan data dibaca oleh common post-processing berdasarkan foreground item.

## Pemrosesan common setelah switch

Setelah arm per-type, fungsi masih dapat mengonsumsi field tambahan menurut foreground item dan world version. Yang terlihat jelas di Ghidra:

- Foreground item `0x1992`, world version > 4: serangkaian nilai 32-bit; jumlah/field bertambah pada versi > 10 dan > 14.
- Foreground item `'*'`, world version > 10: jalur tertentu menambah 8 byte.
- Jalur item lain: satu byte diikuti empat nilai 32-bit.

Karena itu struct per-type di atas hanya mencakup switch case; decoder utuh perlu menjalankan common tail setelah struct tersebut.

## Perbandingan dengan `contoh.go` dan `struct.go`

Sekarang definisi `Tile*` tersedia di `struct.go`, jadi lebar field yang dibaca `binary.Read` dapat dibandingkan langsung. Status “cocok” di bawah berarti urutan dan lebar byte payload cocok pada jalur normal; itu tidak menjamin nama/arti field benar atau semua kondisi versi telah diimplementasikan.

### Payload dasar yang cocok

| Extra type | Hasil cocok | Go type |
|---:|---|---|
| 2 | string + `uint32` | `TileDoor` |
| 4 | `uint32 + uint8` | `TileSeed` |
| 6, 7, 12 | tiga string + `uint8` | `TileMailbox`, `TileBulletin`, `TileDonationBox` |
| 8, 16 | satu `uint8` | `TileDice`, `TileGamePack` |
| 10 | `uint32 + uint8` | `TileAchievementBlock` |
| 11 | `uint32 + string` | `TileHearthMonitor` |
| 15 | satu `uint32` | `TileBunnyEgg` |
| 18 | `uint8 + uint32` | `TileXenoniteCrystal` |
| 21 | string + `uint32 + uint8` | `TileCrimeInProgress` |
| 23, 27 | satu `uint32` | `TileDisplayBlock`, `TileForge` |
| 35 | `uint32 + string` | `TilePaintingEasel` |
| 38–41 | satu `uint32` | `TileSteamEngine`, `TileLockBot`, `TileWeatherMachine`, `TileSpiritStorageUnit` |
| 43 | empat `uint32` | `TileShelf` |
| 44 | `uint8 + uint32 + count:uint32 + []uint32` | `TileVipEntrance` |
| 47 | string + `uint32 + uint8` | `TileFishWallMount` |
| 49 | `uint32 + uint32 + uint8` | `TileGuildWeatherMachine` |
| 50 | satu `uint32` | `TileFossilPrepStation` |
| 56 | string + `uint32` | `TileAudioRack` |
| 57 | satu `uint32` | `TileGeigerCharger` (nilai lain dihitung setelah decode) |
| 60 | `uint32 + uint8` | `TileBalloonOMatic` |
| 66 | satu `uint8` | `TileGrowscan` |
| 67 | `uint32 + count:uint32 + []uint32` | `TileContainmentFieldPowerNode` |
| 72, 73 | tiga `uint32`; satu `uint32` | `TileStormyCloud`, `TileTemporaryPlatform` |
| 77 | `uint32 + count:uint32 + []uint32` | `TileInfinityWeatherMachine` |

### Sama jumlah byte, tetapi pembagian field berbeda

| Extra type | Perbedaan |
|---:|---|
| 14 | Payload dasar cocok byte demi byte: string, `uint8`, `uint32`, lalu 18 byte clothing. Ghidra dapat menambah dua `uint32` jika tile version > 3 dan slot item tertentu cocok; Go belum membaca tambahan ini. |
| 19 | Ghidra mengonsumsi 18 byte; Go membaca sembilan `uint16`. Ukuran cocok. |
| 26 | Ghidra membaca `uint8 + uint32`; Go menyimpan lima byte opaque. Ukuran cocok, semantik/pembagian field belum sama. |
| 28 | Go `uint16 + uint32`; Ghidra `uint8 + uint32 + uint8`. Total sama-sama 6 byte, batas field berbeda. |
| 69 | Go selalu membaca empat `uint32`; Ghidra membaca tiga `uint32` dan field keempat hanya bila tile version > 7. |
| 81 | Go membaca `uint32 + uint16 + uint16`; Ghidra membaca `uint32 + uint32`. Sama-sama 8 byte, tetapi nilai kedua dipecah berbeda. |

### Layout berbeda atau kondisi belum ditangani

| Extra type | Ghidra dibanding Go |
|---:|---|
| 1 | Ghidra membaca tiga string + byte; `TileSign` hanya satu string + byte. |
| 3 | Go membaca settings, owner, count, UID array, `MinimumLevel:uint8`, lalu skip 7 byte dan kadang 16 byte. Ghidra membaca `uint8`, dua field awal `uint32`, count/array, lalu field `uint32` versioned (`tileVersion > 11` dan `> 12`). Cursor/layout berbeda. |
| 9 | Go hanya satu `uint32`; Ghidra menambah `uint32` untuk fg `0x14c6`, atau fg `0x29a0` pada world version > 16. |
| 13 | Ghidra memakai tiga string + byte; case belum ada di Go. |
| 20 | Go hanya string; Ghidra dapat membaca count `uint32` dan array `uint32` pada cabang `param_6` tertentu. |
| 24 | Go selalu dua `uint32`; Ghidra punya dua nilai dasar dan dapat menambah dua `uint32` saat `param_6` bit 0 clear. |
| 25 | Go membaca byte flags, count dan pasangan fish ID/weight. Ghidra membaca string, count `uint32`, satu `uint32`, array `uint32`, dan optional string pada world version > 23. |
| 30 | Go membaca `uint8 + uint32` (5 byte); Ghidra membaca `uint8 + 2*uint32` (9 byte). |
| 31 | Field Go (type/name, nilai umur/saturasi, warna, durasi) tidak mengikuti sequence Ghidra: Ghidra memakai string, beberapa nilai 32-bit/byte, dan empat nilai 32-bit tambahan pada jalur nested object. |
| 32 | Go memakai count `uint16`; Ghidra memakai count `uint32`, lalu array `uint32`. |
| 33 | Go hanya string. Ghidra, pada kondisi item/`param_6` tertentu, membaca `uint32 + string`; pada kondisi lain melewati payload case. |
| 34 | Go kosong; Ghidra dapat membaca dua `uint32` ketika `param_6` bit 0 clear. |
| 36 | Go string + 12 byte + ukuran CBOR dan blob; Ghidra string + tiga nilai `uint32`. |
| 37 | Go urutannya string, count, satu `uint32`, array. Ghidra string, count, array, satu `uint32`, dan optional `uint64` untuk tile version > 13. |
| 42 | Go selalu skip 21 byte. Ghidra membaca flag/field dengan jumlah berbeda menurut tile version dan world version. |
| 45 | Go kosong; Ghidra punya string, empat nilai `uint32` dan byte pada cabang `param_6` tertentu. |
| 48 | Go membaca string, tujuh `uint32`, dan dua `uint16`. Ghidra membaca string, nilai awal, tiga `uint16`, lalu field tambahan kondisional menurut item/tile/world version. |
| 51 | Go kosong; Ghidra punya count + array `uint32` ketika `param_6` bit 0 clear. |
| 52 | Go kosong; Ghidra membaca `uint8 + uint8 + uint32`. |
| 53 | Go selalu dua `uint32`; Ghidra membaca keduanya hanya pada cabang `param_6` bit 0 set. |
| 54 | Go membaca panjang `uint16` lalu record StorageBlock 13 byte; Ghidra membaca satu string (`uint16 length + bytes`). |
| 55 | Go melakukan `Seek(4)`, membaca count dan pasangan ingredient; Ghidra membaca nilai 32-bit, count dan array 32-bit, satu 32-bit lagi, serta optional 64-bit pada tile version > 13. |
| 58 | Go kosong; Ghidra dapat membaca byte + `uint32` + string. |
| 59 | Go kosong; Ghidra dapat membaca dua string + byte. |
| 61 | Go enam nilai TrainingPort; Ghidra punya tiga record nested, masing-masing 24 slot 32-bit, count, lalu pasangan nilai 32-bit dinamis. |
| 62 | Go `uint32 + uint32 + uint16 + uint32`; Ghidra memakai nested `uint32 + uint32 + uint8 + uint8` dan optional `uint32`. |
| 63 | Go command terdiri dari dua nilai lalu skip 7 byte. Ghidra membaca tiap command sebagai `uint32 + uint8 + uint32 + uint32 + 4 byte + string`, lalu dua nilai tail. |
| 64 | Ghidra membaca satu string; type tidak ada di Go. |
| 65 | Go skip 17 byte; switch Ghidra tidak menunjukkan skip/payload tetap untuk type ini. Sumber 17 byte belum terjelaskan. |
| 68 | Go tiga `uint32`; Ghidra `uint32 + dua string + count + array uint32`. |
| 70, 71 | Ghidra punya field versioned/nested; case tidak ada di Go. |
| 74 | Go kosong; Ghidra dapat membaca tiga string saat `param_6` bit 0 clear. |
| 75 | Go `uint32 + uint16 + uint8`; Ghidra `uint32 + string`. |
| 76 | Ghidra punya tiga record nested dengan count dan pasangan nilai dinamis; case tidak ada di Go. |
| 78 | Ghidra membaca satu `uint32`; case tidak ada di Go. |
| 79 | Go kosong; Ghidra membaca satu `uint32`. |
| 80 | Go `uint8 + uint32 + tiga uint8`; Ghidra tiga `uint32`. |

### Tidak ada payload case-specific yang dikonsumsi

Type 17 dan 29 kosong di Go dan tidak mengonsumsi byte pada switch Ghidra. Type 22 tidak punya case di Go; Ghidra hanya mereset state internal, tanpa membaca byte. Type 46 tidak punya arm di kedua sisi. Type 5 dan 82 (`0x52`) juga tidak punya arm eksplisit di Ghidra.

Definisi `Tile*` di `struct.go` sekarang sudah dipakai untuk perbandingan ini. Untuk case dengan branch `param_6`, item ID, atau version, kesamaan payload dasar tidak berarti implementasi Go sudah menangani semua jalur. Common item-specific tail setelah switch juga tetap harus dipertimbangkan terpisah.

