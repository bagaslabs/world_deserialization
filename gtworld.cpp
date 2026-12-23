#include "gtworld.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>

namespace gtworld {
namespace {

const Item* find_item(const std::vector<Item>& item_database, uint32_t id) {
    if (id < item_database.size() && item_database[id].id == id) {
        return &item_database[id];
    }
    return nullptr;
}

const Item& require_item(const std::vector<Item>& item_database, uint32_t id) {
    const Item* item = find_item(item_database, id);
    if (item == nullptr) {
        throw ParseError("Failed to get item with ID " + std::to_string(id));
    }
    return *item;
}

bool is_cbor_tile(uint32_t item_id) {
    static constexpr uint32_t TILES_WITH_CBOR_DATA[] = {
        15376, // Party Projector
        15546, // Auction Block
        3548,  // Battle Pet Cage
        12598, // Offering Table
        14662, // Operating Table
        14666, // Auto Surgeon Station
        8624,  // Bountiful Flowering Lattice Roots
        8630,  // Bountiful Climbing Hydrangea Lattice Roots
        8636,  // Bountiful Flowering Garland Roots
        8642,  // Bountiful Lattice Fence Roots
        8648,  // Bountiful Jungle Temple Roots
        8654,  // Bountiful Jungle Temple Background Roots
        8660,  // Bountiful Jungle Temple Door Roots
        8666,  // Bountiful Jungle Temple Pillar Roots
        8672,  // Bountiful Bamboo Background Roots
        8678,  // Bountiful Bamboo Platform Roots
        8684,  // Bountiful Bamboo Ladder Roots
        8690,  // Bountiful Bamboo Spikes Roots
        8696,  // Bountiful White Doll's Eyes Roots
        8702,  // Bountiful Monkshood Roots
        8708,  // Bountiful Corpse Flower Roots
        8714,  // Bountiful Growtopian-Eating Looming Plant Roots
    };
    return std::find(std::begin(TILES_WITH_CBOR_DATA),
                     std::end(TILES_WITH_CBOR_DATA),
                     item_id) != std::end(TILES_WITH_CBOR_DATA);
}

// libgrowtopia FUN_013c117c calls FUN_013c17ac only when world_version > 20.
// FUN_013c17ac creates the item-specific trailing-data object via
// FUN_0133e368, rejects it when its vtable+0x20 reports 1 while param6_bit0
// is set, and reads the u32 length + CBOR payload only when world_version is
// at least vtable+0x28 (the item's minimum version).
bool is_ghidra_cbor_tile(uint32_t item_id,
                         uint16_t world_version,
                         bool param6_bit0) {
    if (world_version <= 20) {
        return false;
    }
    switch (item_id) {
    case 15376: // Party Projector
    case 15546: // Auction Block
    case 14662: // Operating Table
    case 14666: // Auto Surgeon Station
    case 16094: // Weather Machine - Concert Lights
        return true;
    case 3548: // Battle Pet Cage (vtable+0x28 returns 0x18)
        return world_version >= 24;
    case 12598: // Offering Table (vtable+0x20 returns 1)
    case 14668: // Reception Desk (vtable+0x20 returns 1)
        return !param6_bit0;
    default:
        // Bountiful root items: 0x21b0..0x220a step 6, vtable+0x28 returns 0x19.
        return world_version >= 25 &&
               item_id >= 8624 && item_id <= 8714 &&
               ((item_id - 8624) % 6) == 0;
    }
}

std::string json_escape(const std::string& value) {
    std::string escaped;
    escaped.reserve(value.size() + 2);
    for (unsigned char ch : value) {
        switch (ch) {
        case '"': escaped += "\\\""; break;
        case '\\': escaped += "\\\\"; break;
        case '\b': escaped += "\\b"; break;
        case '\f': escaped += "\\f"; break;
        case '\n': escaped += "\\n"; break;
        case '\r': escaped += "\\r"; break;
        case '\t': escaped += "\\t"; break;
        default:
            if (ch < 0x20) {
                static constexpr char HEX[] = "0123456789abcdef";
                escaped += "\\u00";
                escaped += HEX[ch >> 4];
                escaped += HEX[ch & 0x0F];
            } else {
                escaped += static_cast<char>(ch);
            }
            break;
        }
    }
    return escaped;
}

std::string format_json_float(double value) {
    if (!std::isfinite(value)) {
        return "null";
    }
    if (value == 0.0) {
        return std::signbit(value) ? "-0.0" : "0.0";
    }
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::setprecision(std::numeric_limits<double>::max_digits10) << value;
    return stream.str();
}

float half_to_float(uint16_t half) {
    const uint32_t sign = static_cast<uint32_t>(half & 0x8000) << 16;
    uint32_t exponent = (half >> 10) & 0x1F;
    uint32_t mantissa = half & 0x3FF;
    uint32_t bits = 0;

    if (exponent == 0) {
        if (mantissa == 0) {
            bits = sign;
        } else {
            exponent = 127 - 14;
            while ((mantissa & 0x400) == 0) {
                mantissa <<= 1;
                --exponent;
            }
            mantissa &= 0x3FF;
            bits = sign | (exponent << 23) | (mantissa << 13);
        }
    } else if (exponent == 31) {
        bits = sign | 0x7F800000 | (mantissa << 13);
    } else {
        bits = sign | ((exponent + (127 - 15)) << 23) | (mantissa << 13);
    }

    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// Minimal CBOR decoder that produces typed CborValue objects.
class CborDecoder {
public:
    CborDecoder(const uint8_t* data, size_t size) : data_(data), size_(size) {}

    CborValue decode() {
        CborValue value = read_value(0);
        if (position_ != size_) {
            throw ParseError("CBOR: trailing data at offset " +
                             std::to_string(position_));
        }
        return value;
    }

private:
    static constexpr int MAX_DEPTH = 128;

    void require(size_t count) const {
        if (count > size_ - position_) {
            throw ParseError("CBOR: unexpected end of data at offset " +
                             std::to_string(position_));
        }
    }

    uint8_t read_u8() {
        require(1);
        return data_[position_++];
    }

    uint16_t read_be16() {
        require(2);
        const uint16_t value = static_cast<uint16_t>(
            (static_cast<uint16_t>(data_[position_]) << 8) |
            static_cast<uint16_t>(data_[position_ + 1]));
        position_ += 2;
        return value;
    }

    uint32_t read_be32() {
        require(4);
        const uint32_t value =
            (static_cast<uint32_t>(data_[position_]) << 24) |
            (static_cast<uint32_t>(data_[position_ + 1]) << 16) |
            (static_cast<uint32_t>(data_[position_ + 2]) << 8) |
            static_cast<uint32_t>(data_[position_ + 3]);
        position_ += 4;
        return value;
    }

    uint64_t read_be64() {
        const uint64_t high = read_be32();
        const uint64_t low = read_be32();
        return (high << 32) | low;
    }

    bool consume_break() {
        require(1);
        if (data_[position_] == 0xFF) {
            ++position_;
            return true;
        }
        return false;
    }

    uint64_t read_argument(uint8_t additional) {
        if (additional < 24) {
            return additional;
        }
        switch (additional) {
        case 24: return read_u8();
        case 25: return read_be16();
        case 26: return read_be32();
        case 27: return read_be64();
        default:
            throw ParseError("CBOR: invalid additional information " +
                             std::to_string(additional));
        }
    }

    std::vector<uint8_t> read_byte_string(size_t length) {
        require(length);
        std::vector<uint8_t> result(data_ + position_, data_ + position_ + length);
        position_ += length;
        return result;
    }

    std::string read_text_string(size_t length) {
        require(length);
        std::string result(reinterpret_cast<const char*>(data_ + position_), length);
        position_ += length;
        return result;
    }

    CborValue read_indefinite_bytes() {
        std::vector<uint8_t> result;
        while (!consume_break()) {
            const uint8_t initial = read_u8();
            const uint8_t major = initial >> 5;
            const uint8_t additional = initial & 0x1F;
            if (major != 2 || additional == 31) {
                throw ParseError("CBOR: invalid chunk in indefinite byte string");
            }
            const uint64_t length = read_argument(additional);
            require(static_cast<size_t>(length));
            result.insert(result.end(),
                          data_ + position_,
                          data_ + position_ + static_cast<size_t>(length));
            position_ += static_cast<size_t>(length);
        }
        return CborValue::from_bytes(std::move(result));
    }

    CborValue read_indefinite_text() {
        std::string result;
        while (!consume_break()) {
            const uint8_t initial = read_u8();
            const uint8_t major = initial >> 5;
            const uint8_t additional = initial & 0x1F;
            if (major != 3 || additional == 31) {
                throw ParseError("CBOR: invalid chunk in indefinite text string");
            }
            const uint64_t length = read_argument(additional);
            result += read_text_string(static_cast<size_t>(length));
        }
        return CborValue::from_string(std::move(result));
    }

    CborValue read_value(int depth) {
        if (depth > MAX_DEPTH) {
            throw ParseError("CBOR: maximum nesting depth exceeded");
        }

        require(1);
        const uint8_t initial = data_[position_++];
        const uint8_t major = initial >> 5;
        const uint8_t additional = initial & 0x1F;

        if (major == 7) {
            return read_simple_or_float(additional);
        }

        if (additional == 31) {
            switch (major) {
            case 2:
                return read_indefinite_bytes();
            case 3:
                return read_indefinite_text();
            case 4: {
                CborValue::Array items;
                while (!consume_break()) {
                    items.push_back(read_value(depth + 1));
                }
                return CborValue::from_array(std::move(items));
            }
            case 5: {
                CborValue::Map entries;
                while (!consume_break()) {
                    CborValue key = read_value(depth + 1);
                    CborValue value = read_value(depth + 1);
                    entries.emplace_back(std::move(key), std::move(value));
                }
                return CborValue::from_map(std::move(entries));
            }
            default:
                throw ParseError("CBOR: indefinite length not allowed for major type " +
                                 std::to_string(major));
            }
        }

        const uint64_t argument = read_argument(additional);
        switch (major) {
        case 0: // unsigned integer
            if (argument <= static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
                return CborValue::from_integer(static_cast<int64_t>(argument));
            }
            return CborValue::from_unsigned(argument);
        case 1: // negative integer
            if (argument > static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
                throw ParseError("CBOR: negative integer is out of int64 range");
            }
            return CborValue::from_integer(-1 - static_cast<int64_t>(argument));
        case 2: // byte string
            return CborValue::from_bytes(
                read_byte_string(static_cast<size_t>(argument)));
        case 3: // text string
            return CborValue::from_string(
                read_text_string(static_cast<size_t>(argument)));
        case 4: { // array
            CborValue::Array items;
            for (uint64_t i = 0; i < argument; ++i) {
                items.push_back(read_value(depth + 1));
            }
            return CborValue::from_array(std::move(items));
        }
        case 5: { // map
            CborValue::Map entries;
            for (uint64_t i = 0; i < argument; ++i) {
                CborValue key = read_value(depth + 1);
                CborValue value = read_value(depth + 1);
                entries.emplace_back(std::move(key), std::move(value));
            }
            return CborValue::from_map(std::move(entries));
        }
        case 6: // tag: unwrap and decode the tagged value
            return read_value(depth + 1);
        default:
            throw ParseError("CBOR: invalid major type");
        }
    }

    CborValue read_simple_or_float(uint8_t additional) {
        switch (additional) {
        case 20: return CborValue::from_bool(false);
        case 21: return CborValue::from_bool(true);
        case 22: return CborValue::null();
        case 23: return CborValue::null(); // undefined
        case 24: {
            const uint8_t simple = read_u8();
            if (simple == 20) return CborValue::from_bool(false);
            if (simple == 21) return CborValue::from_bool(true);
            if (simple == 22 || simple == 23) return CborValue::null();
            return CborValue::from_integer(simple);
        }
        case 25: // float16
            return CborValue::from_float(
                static_cast<double>(half_to_float(read_be16())));
        case 26: { // float32
            const uint32_t raw = read_be32();
            float value = 0.0f;
            std::memcpy(&value, &raw, sizeof(value));
            return CborValue::from_float(static_cast<double>(value));
        }
        case 27: { // float64
            const uint64_t raw = read_be64();
            double value = 0.0;
            std::memcpy(&value, &raw, sizeof(value));
            return CborValue::from_float(value);
        }
        case 31:
            throw ParseError("CBOR: unexpected break code");
        default:
            if (additional < 20) {
                return CborValue::from_integer(additional);
            }
            throw ParseError("CBOR: invalid simple value " +
                             std::to_string(additional));
        }
    }

    const uint8_t* data_ = nullptr;
    size_t size_ = 0;
    size_t position_ = 0;
};

void write_cbor_json(const CborValue& value, std::string& out, int depth) {
    if (depth > 128) {
        throw ParseError("CBOR: maximum JSON nesting depth exceeded");
    }

    switch (value.kind) {
    case CborValue::Kind::Null:
        out += "null";
        break;
    case CborValue::Kind::Bool:
        out += value.boolean ? "true" : "false";
        break;
    case CborValue::Kind::Integer:
        out += std::to_string(value.integer);
        break;
    case CborValue::Kind::Unsigned:
        out += std::to_string(value.unsigned_integer);
        break;
    case CborValue::Kind::Float:
        out += format_json_float(value.floating);
        break;
    case CborValue::Kind::String:
        out += '"';
        out += json_escape(value.string);
        out += '"';
        break;
    case CborValue::Kind::Bytes:
        out += '[';
        for (size_t i = 0; i < value.bytes.size(); ++i) {
            if (i != 0) {
                out += ',';
            }
            out += std::to_string(value.bytes[i]);
        }
        out += ']';
        break;
    case CborValue::Kind::Array:
        out += '[';
        for (size_t i = 0; i < value.array.size(); ++i) {
            if (i != 0) {
                out += ',';
            }
            write_cbor_json(value.array[i], out, depth + 1);
        }
        out += ']';
        break;
    case CborValue::Kind::Map:
        out += '{';
        for (size_t i = 0; i < value.map.size(); ++i) {
            if (i != 0) {
                out += ',';
            }
            const CborValue& key = value.map[i].first;
            if (key.kind == CborValue::Kind::String) {
                out += '"';
                out += json_escape(key.string);
                out += '"';
            } else {
                std::string key_json;
                write_cbor_json(key, key_json, depth + 1);
                out += '"';
                out += json_escape(key_json);
                out += '"';
            }
            out += ':';
            write_cbor_json(value.map[i].second, out, depth + 1);
        }
        out += '}';
        break;
    }
}

} // namespace

// ---------------------------------------------------------------------------
// CBOR
// ---------------------------------------------------------------------------

CborValue CborValue::null() {
    return CborValue{};
}

CborValue CborValue::from_bool(bool value) {
    CborValue result;
    result.kind = Kind::Bool;
    result.boolean = value;
    return result;
}

CborValue CborValue::from_integer(int64_t value) {
    CborValue result;
    result.kind = Kind::Integer;
    result.integer = value;
    return result;
}

CborValue CborValue::from_unsigned(uint64_t value) {
    CborValue result;
    result.kind = Kind::Unsigned;
    result.unsigned_integer = value;
    return result;
}

CborValue CborValue::from_float(double value) {
    CborValue result;
    result.kind = Kind::Float;
    result.floating = value;
    return result;
}

CborValue CborValue::from_string(std::string value) {
    CborValue result;
    result.kind = Kind::String;
    result.string = std::move(value);
    return result;
}

CborValue CborValue::from_bytes(std::vector<uint8_t> value) {
    CborValue result;
    result.kind = Kind::Bytes;
    result.bytes = std::move(value);
    return result;
}

CborValue CborValue::from_array(Array value) {
    CborValue result;
    result.kind = Kind::Array;
    result.array = std::move(value);
    return result;
}

CborValue CborValue::from_map(Map value) {
    CborValue result;
    result.kind = Kind::Map;
    result.map = std::move(value);
    return result;
}

const CborValue* CborValue::find(const std::string& key) const {
    if (kind != Kind::Map) {
        return nullptr;
    }
    for (const auto& entry : map) {
        if (entry.first.kind == Kind::String && entry.first.string == key) {
            return &entry.second;
        }
    }
    return nullptr;
}

std::string CborValue::to_json() const {
    std::string output;
    write_cbor_json(*this, output, 0);
    return output;
}

CborValue cbor_decode(const std::vector<uint8_t>& bytes) {
    return CborDecoder(bytes.data(), bytes.size()).decode();
}

std::string cbor_to_json(const std::vector<uint8_t>& bytes) {
    return cbor_decode(bytes).to_json();
}

// ---------------------------------------------------------------------------
// WeatherType
// ---------------------------------------------------------------------------

WeatherType weather_type_from_u16(uint16_t value) {
    switch (value) {
    case 0: return WeatherType::Default;
    case 1: return WeatherType::Sunset;
    case 2: return WeatherType::Night;
    case 3: return WeatherType::Desert;
    case 4: return WeatherType::Sunny;
    case 5: return WeatherType::RainyCity;
    case 6: return WeatherType::Harvest;
    case 7: return WeatherType::Mars;
    case 8: return WeatherType::Spooky;
    case 9: return WeatherType::Maw;
    case 10: return WeatherType::Blank;
    case 11: return WeatherType::Snowy;
    case 12: return WeatherType::Growch;
    case 13: return WeatherType::GrowchHappy;
    case 14: return WeatherType::Undersea;
    case 15: return WeatherType::Warp;
    case 16: return WeatherType::Comet;
    case 17: return WeatherType::Comet2;
    case 18: return WeatherType::Party;
    case 19: return WeatherType::Pineapple;
    case 20: return WeatherType::SnowyNight;
    case 21: return WeatherType::Spring;
    case 22: return WeatherType::Wolf;
    case 23: return WeatherType::NotInitialized;
    case 24: return WeatherType::PurpleHaze;
    case 25: return WeatherType::FireHaze;
    case 26: return WeatherType::GreenHaze;
    case 27: return WeatherType::AquaHaze;
    case 28: return WeatherType::CustomHaze;
    case 29: return WeatherType::CustomItems;
    case 30: return WeatherType::Pagoda;
    case 31: return WeatherType::Apocalypse;
    case 32: return WeatherType::Jungle;
    case 33: return WeatherType::BalloonWarz;
    case 34: return WeatherType::Background;
    case 35: return WeatherType::Autumn;
    case 36: return WeatherType::Hearth;
    case 37: return WeatherType::StPatricks;
    case 38: return WeatherType::IceAge;
    case 39: return WeatherType::Volcano;
    case 40: return WeatherType::FloatingIslands;
    case 41: return WeatherType::Mascot;
    case 42: return WeatherType::DigitalRain;
    case 43: return WeatherType::MonoChrome;
    case 44: return WeatherType::Treasure;
    case 45: return WeatherType::Surgery;
    case 46: return WeatherType::Bountiful;
    case 47: return WeatherType::Meteor;
    case 48: return WeatherType::Stars;
    case 49: return WeatherType::Ascended;
    case 50: return WeatherType::Destroyed;
    case 51: return WeatherType::GrowtopiaSign;
    case 52: return WeatherType::Dungeon;
    case 53: return WeatherType::LegendaryCity;
    case 54: return WeatherType::BloodDragon;
    case 55: return WeatherType::PopCity;
    case 56: return WeatherType::Anzu;
    case 57: return WeatherType::TmntCity;
    case 58: return WeatherType::RadCity;
    case 59: return WeatherType::Plaze;
    case 60: return WeatherType::Nebula;
    case 61: return WeatherType::ProtoStar;
    case 62: return WeatherType::DarkMountains;
    case 63: return WeatherType::Ac15;
    case 64: return WeatherType::MountGrowMore;
    case 65: return WeatherType::CrackInReality;
    case 66: return WeatherType::LnyNian;
    case 67: return WeatherType::RaymanLock;
    case 68: return WeatherType::Steampunk;
    case 69: return WeatherType::RealmOfSpirits;
    case 70: return WeatherType::Blackhole;
    case 71: return WeatherType::Gems;
    case 72: return WeatherType::HolidayHaven;
    case 73: return WeatherType::FenyxLock;
    case 74: return WeatherType::EnchantedLock;
    case 75: return WeatherType::RoyalEnchantedLock;
    case 76: return WeatherType::NeptunesAtlantis;
    case 77: return WeatherType::PinuskiPetalPerfectHaven;
    case 78: return WeatherType::Candyland;
    default: return WeatherType::Default;
    }
}

// ---------------------------------------------------------------------------
// ByteReader
// ---------------------------------------------------------------------------

ByteReader::ByteReader(const uint8_t* data, size_t size) : data_(data), size_(size) {}

ByteReader::ByteReader(const std::vector<uint8_t>& data)
    : data_(data.data()), size_(data.size()) {}

void ByteReader::require(size_t count) const {
    if (count > size_ - position_) {
        throw ParseError("Unexpected end of world data at offset " +
                         std::to_string(position_) + " (needed " +
                         std::to_string(count) + " more bytes, " +
                         std::to_string(size_ - position_) + " remaining)");
    }
}

void ByteReader::require_count(uint32_t count, size_t stride) const {
    if (stride != 0 &&
        static_cast<uint64_t>(count) >
            static_cast<uint64_t>(size_ - position_) / stride) {
        throw ParseError(
            "world.dat array count exceeds remaining payload at offset " +
            std::to_string(position_) + " (count=" + std::to_string(count) +
            ", stride=" + std::to_string(stride) + ", size=" +
            std::to_string(size_) + ")");
    }
    require(static_cast<size_t>(count) * stride);
}

uint8_t ByteReader::read_u8() {
    require(1);
    return data_[position_++];
}

uint16_t ByteReader::read_u16() {
    require(2);
    const uint16_t value = static_cast<uint16_t>(
        static_cast<uint16_t>(data_[position_]) |
        (static_cast<uint16_t>(data_[position_ + 1]) << 8));
    position_ += 2;
    return value;
}

uint32_t ByteReader::read_u32() {
    require(4);
    const uint32_t value =
        static_cast<uint32_t>(data_[position_]) |
        (static_cast<uint32_t>(data_[position_ + 1]) << 8) |
        (static_cast<uint32_t>(data_[position_ + 2]) << 16) |
        (static_cast<uint32_t>(data_[position_ + 3]) << 24);
    position_ += 4;
    return value;
}

uint64_t ByteReader::read_u64() {
    const uint64_t low = read_u32();
    const uint64_t high = read_u32();
    return low | (high << 32);
}

int32_t ByteReader::read_i32() {
    const uint32_t raw = read_u32();
    int32_t value = 0;
    std::memcpy(&value, &raw, sizeof(value));
    return value;
}

float ByteReader::read_f32() {
    const uint32_t raw = read_u32();
    float value = 0.0f;
    std::memcpy(&value, &raw, sizeof(value));
    return value;
}

void ByteReader::read_exact(uint8_t* output, size_t count) {
    require(count);
    if (count != 0) {
        std::memcpy(output, data_ + position_, count);
        position_ += count;
    }
}

std::vector<uint8_t> ByteReader::read_bytes(size_t count) {
    require(count);
    std::vector<uint8_t> result(count);
    if (count != 0) {
        std::memcpy(result.data(), data_ + position_, count);
        position_ += count;
    }
    return result;
}

std::string ByteReader::read_string(size_t count) {
    const std::vector<uint8_t> bytes = read_bytes(count);
    return std::string(bytes.begin(), bytes.end());
}

std::string ByteReader::read_u16_string() {
    const uint16_t length = read_u16();
    return read_string(static_cast<size_t>(length));
}

void ByteReader::skip(size_t count) {
    require(count);
    position_ += count;
}

// ---------------------------------------------------------------------------
// Tile / Dropped
// ---------------------------------------------------------------------------

Tile::Tile(uint16_t foreground_item_id,
           uint16_t background_item_id,
           uint16_t parent_block_index,
           TileFlags flags,
           uint16_t flags_number,
           uint32_t x,
           uint32_t y)
    : foreground_item_id(foreground_item_id),
      background_item_id(background_item_id),
      parent_block_index(parent_block_index),
      flags_number(flags_number),
      flags(flags),
      x(x),
      y(y),
      tile_type(Basic{}),
      cbor(std::nullopt) {}

bool Tile::harvestable(const std::vector<Item>& item_database) const {
    if (const Seed* seed = std::get_if<Seed>(&tile_type)) {
        if (seed->ready_to_harvest) {
            return true;
        }
        if (seed->has_grow_time) {
            return static_cast<uint64_t>(seed->time_passed) >=
                   static_cast<uint64_t>(seed->grow_time);
        }
        const Item& item = require_item(item_database, foreground_item_id);
        return static_cast<uint64_t>(seed->time_passed) >=
               static_cast<uint64_t>(item.grow_time);
    }

    if (const ChemicalSource* source = std::get_if<ChemicalSource>(&tile_type)) {
        if (source->ready_to_harvest) {
            return true;
        }
        const Item& item = require_item(item_database, foreground_item_id);
        return static_cast<uint64_t>(source->time_passed) >=
               static_cast<uint64_t>(item.grow_time);
    }

    return false;
}

Dropped Dropped::with_capacity(size_t capacity) {
    Dropped dropped;
    dropped.items_count = 0;
    dropped.last_dropped_item_uid = 0;
    dropped.items.reserve(capacity);
    return dropped;
}

void Dropped::clear() {
    items_count = 0;
    last_dropped_item_uid = 0;
    items.clear();
}

// ---------------------------------------------------------------------------
// World
// ---------------------------------------------------------------------------

void World::reset() {
    name = "EXIT";
    width = 0;
    height = 0;
    tile_count = 0;
    tiles.clear();
    dropped.clear();
    base_weather = WeatherType::Default;
    current_weather = WeatherType::Default;
    is_error = false;
    version = 0;
    flags = 0;
    active_data_size = 0;
    parseStatus = "none";
    parseError.clear();
}

Tile* World::get_tile_mut(uint32_t x, uint32_t y) {
    if (x >= width || y >= height) {
        return nullptr;
    }
    const size_t index = static_cast<size_t>(y) * width + x;
    if (index >= tiles.size()) {
        return nullptr;
    }
    return &tiles[index];
}

const Tile* World::get_tile(uint32_t x, uint32_t y) const {
    if (x >= width || y >= height) {
        return nullptr;
    }
    const size_t index = static_cast<size_t>(y) * width + x;
    if (index >= tiles.size()) {
        return nullptr;
    }
    return &tiles[index];
}

std::optional<size_t> World::tile_index(uint32_t x, uint32_t y) const {
    if (x >= width || y >= height) {
        return std::nullopt;
    }
    return static_cast<size_t>(y) * width + x;
}

bool World::is_tile_harvestable(const Tile& tile,
                                const std::vector<Item>& item_database) const {
    return tile.harvestable(item_database);
}

bool World::is_harvestable(uint32_t x,
                           uint32_t y,
                           const std::vector<Item>& item_database) const {
    if (const Tile* tile = get_tile(x, y)) {
        return is_tile_harvestable(*tile, item_database);
    }
    return false;
}

std::vector<bool> World::are_harvestable(
    const std::vector<std::pair<uint32_t, uint32_t>>& positions,
    const std::vector<Item>& item_database) const {
    std::vector<bool> results;
    results.reserve(positions.size());
    for (const auto& position : positions) {
        results.push_back(is_harvestable(position.first, position.second, item_database));
    }
    return results;
}

std::vector<std::pair<uint32_t, uint32_t>> World::get_harvestable_positions(
    const std::vector<Item>& item_database) const {
    std::vector<std::pair<uint32_t, uint32_t>> positions;
    for (uint32_t y = 0; y < height; ++y) {
        for (uint32_t x = 0; x < width; ++x) {
            if (is_harvestable(x, y, item_database)) {
                positions.emplace_back(x, y);
            }
        }
    }
    return positions;
}

bool World::is_valid() const {
    return width > 0 && height > 0 && !is_error &&
           tiles.size() == static_cast<size_t>(width) * static_cast<size_t>(height);
}

uint32_t World::total_tiles() const {
    return width * height;
}

void World::update_tile(Tile tile,
                        ByteReader& data,
                        bool replace,
                        const std::vector<Item>& item_database) {
    update_tile_impl(std::move(tile), data, replace, &item_database);
}

void World::update_tile_impl(Tile tile,
                             ByteReader& data,
                             bool replace,
                             const std::vector<Item>* item_database) {
    tile.foreground_item_id = data.read_u16();
    tile.background_item_id = data.read_u16();
    tile.parent_block_index = data.read_u16();
    const uint16_t flags = data.read_u16();
    tile.flags = TileFlags::from_u16(flags);
    tile.flags_number = flags;

    if (item_database != nullptr) {
        const uint16_t max_item_count = static_cast<uint16_t>(item_database->size());
        if (tile.foreground_item_id > max_item_count ||
            tile.background_item_id > max_item_count) {
            is_error = true;
            Tile new_tile(0, 0, 0, tile.flags, tile.flags_number, tile.x, tile.y);
            tiles.push_back(std::move(new_tile));
            throw ParseError(
                "Item ID out of range at cursor position " +
                std::to_string(data.position()) +
                ": foreground_id=" + std::to_string(tile.foreground_item_id) +
                ", background_id=" + std::to_string(tile.background_item_id) +
                ", max_item_count=" + std::to_string(max_item_count) +
                ", tile position=(" + std::to_string(tile.x) + ", " +
                std::to_string(tile.y) + ")");
        }
    }

    if (tile.flags.has_parent) {
        (void)data.read_u16();
    }

    if (tile.flags.has_extra_data) {
        const uint8_t extra_tile_type = data.read_u8();
        tile.extra_type = extra_tile_type;
        const size_t payload_start = data.position();
        get_extra_tile_data(tile, data, extra_tile_type, item_database);
        const size_t payload_end = data.position();
        tile.extra_data_raw.assign(data.data() + payload_start,
                                   data.data() + payload_end);
        get_ghidra_common_tail(tile, data);
    }

    const bool decode_cbor =
        current_options.use_ghidra_extensions
            ? is_ghidra_cbor_tile(tile.foreground_item_id,
                                  version,
                                  current_options.param6_bit0)
            : is_cbor_tile(tile.foreground_item_id);
    if (decode_cbor) {
        const uint32_t cbor_size = data.read_u32();
        tile.cbor_data = data.read_bytes(static_cast<size_t>(cbor_size));
        // FUN_013c17ac skips the CBOR decoder when the length is zero.
        if (cbor_size != 0) {
            tile.cbor = cbor_decode(tile.cbor_data);
        }
    }

    if (replace) {
        const size_t index = static_cast<size_t>(tile.y) * width + tile.x;
        if (index < tiles.size()) {
            tiles[index] = std::move(tile);
        } else {
            throw ParseError("Tile index " + std::to_string(index) + " out of bounds");
        }
    } else {
        tiles.push_back(std::move(tile));
    }
}

void World::get_ghidra_common_tail(Tile& tile, ByteReader& data) {
    if (!current_options.use_ghidra_extensions ||
        !current_options.decode_ghidra_common_tail) {
        return;
    }
    if (!current_options.item_flags_lookup) {
        throw ParseError(
            "Ghidra common tail requires item_flags_lookup for foreground items");
    }
    const uint16_t world_version = version;
    const uint8_t item_flags =
        current_options.item_flags_lookup(tile.foreground_item_id);
    auto take = [&](size_t count) {
        const std::vector<uint8_t> bytes = data.read_bytes(count);
        tile.ghidra_common_tail.insert(tile.ghidra_common_tail.end(),
                                       bytes.begin(), bytes.end());
    };
    if ((item_flags & 0x02) == 0) {
        if (tile.foreground_item_id == 0x1992 && world_version > 4) {
            // FUN_013d5884: six u32 values (24 bytes).
            take(24);
            if (world_version >= 11 && !current_options.param6_bit0) {
                // Conditional u64 at the extra object's +0x130.
                take(8);
            }
            if (world_version >= 15) {
                // Conditional u32 at the extra object's +0x110.
                take(4);
            }
        } else {
            // FUN_013d5884 tests extra_object+8 == '*' (extra_type 0x2a)
            // by default. A lookup overrides that native default; the legacy
            // boolean can force the selector on when no lookup is supplied.
            const bool star_selector =
                current_options.common_tail_star_selector_lookup
                    ? current_options.common_tail_star_selector_lookup(tile)
                    : (current_options.common_tail_star_selector ||
                       tile.extra_type == 0x2a);
            if (star_selector && world_version >= 11 &&
                !current_options.param6_bit0) {
                take(8);
            }
        }
    } else {
        if (tile.foreground_item_id != 0x16b6) {
            take(1);
        }
        take(16);
    }
}

void World::parse_impl(const uint8_t* raw_data,
                       size_t size,
                       const ParseOptions& options,
                       const std::vector<Item>* item_database) {
    reset();
    active_data_size = size;
    current_options = options;

    try {
        if (raw_data == nullptr || size < 8) {
            throw ParseError("world.dat is shorter than its fixed header");
        }
        ByteReader reader(raw_data, size);

        const uint16_t parsed_version = reader.read_u16();
        if (!options.use_ghidra_extensions && parsed_version < 0x19) {
            is_error = true;
            throw ParseError("Unsupported version: " +
                             std::to_string(parsed_version));
        }
        version = parsed_version;

        flags = reader.read_u32();

        const uint16_t str_len = reader.read_u16();
        name = reader.read_string(static_cast<size_t>(str_len));

        width = reader.read_u32();
        height = reader.read_u32();
        tile_count = reader.read_u32();

        // Skip debug flag.
        reader.skip(5);

        if (tile_count > 0xFE01) {
            is_error = true;
            throw ParseError("Tile count too large: " +
                             std::to_string(tile_count));
        }
        if (tile_count > 0 && (width == 0 || height == 0)) {
            is_error = true;
            throw ParseError("Cannot compute tile coordinates: world dimensions are zero");
        }
        reader.require_count(tile_count, 8);

        tiles.reserve(static_cast<size_t>(tile_count));

        for (uint32_t count = 0; count < tile_count; ++count) {
            const uint32_t x = count % width;
            const uint32_t y = count / width;
            Tile tile(0, 0, 0, TileFlags::empty(), 0, x, y);
            try {
                update_tile_impl(std::move(tile), reader, false, item_database);
            } catch (const std::exception& error) {
                is_error = true;
                throw ParseError("Failed to parse tile " + std::to_string(count) +
                                 " at (" + std::to_string(x) + ", " +
                                 std::to_string(y) + "): " + error.what());
            }
        }

        reader.skip(12);

        dropped.items_count = reader.read_u32();
        dropped.last_dropped_item_uid = reader.read_u32();
        reader.require_count(dropped.items_count, 16);
        dropped.items.reserve(static_cast<size_t>(dropped.items_count));

        for (uint32_t i = 0; i < dropped.items_count; ++i) {
            DroppedItem item;
            item.id = reader.read_u16();
            item.x = reader.read_f32();
            item.y = reader.read_f32();
            item.count = reader.read_u8();
            item.flags = reader.read_u8();
            item.uid = reader.read_u32();
            dropped.items.push_back(item);
        }

        const uint16_t base_weather_value = reader.read_u16();
        (void)reader.read_u16(); // Unknown weather field.
        const uint16_t current_weather_value = reader.read_u16();

        base_weather = weather_type_from_u16(base_weather_value);
        current_weather = weather_type_from_u16(current_weather_value);
        parseStatus = "success";
    } catch (const std::exception& error) {
        is_error = true;
        parseStatus = "failed";
        parseError = error.what();
        throw;
    } catch (...) {
        is_error = true;
        parseStatus = "failed";
        parseError = "unknown exception";
        throw ParseError("Unknown exception while parsing world");
    }
}

void World::parse(const uint8_t* data, size_t size) {
    parse_impl(data, size, ParseOptions{}, nullptr);
}

void World::parse(const uint8_t* data,
                  size_t size,
                  const ParseOptions& options) {
    parse_impl(data, size, options, nullptr);
}

void World::parse(const uint8_t* data,
                  size_t size,
                  const std::vector<Item>& item_database) {
    parse_impl(data, size, ParseOptions{}, &item_database);
}

void World::parse(const uint8_t* data,
                  size_t size,
                  const std::vector<Item>& item_database,
                  const ParseOptions& options) {
    parse_impl(data, size, options, &item_database);
}

void World::parse(const std::vector<uint8_t>& data) {
    parse_impl(data.data(), data.size(), ParseOptions{}, nullptr);
}

void World::parse(const std::vector<uint8_t>& data,
                  const ParseOptions& options) {
    parse_impl(data.data(), data.size(), options, nullptr);
}

void World::parse(const std::vector<uint8_t>& data,
                  const std::vector<Item>& item_database) {
    parse_impl(data.data(), data.size(), ParseOptions{}, &item_database);
}

void World::parse(const std::vector<uint8_t>& data,
                  const std::vector<Item>& item_database,
                  const ParseOptions& options) {
    parse_impl(data.data(), data.size(), options, &item_database);
}

void World::get_extra_tile_data(Tile& tile,
                                ByteReader& data,
                                uint8_t item_type,
                                const std::vector<Item>* item_database) {
    auto resolve_grow_time = [&](uint32_t& grow_time, bool& has_grow_time) {
        if (current_options.grow_time_lookup) {
            grow_time = current_options.grow_time_lookup(tile.foreground_item_id);
            has_grow_time = true;
            return;
        }
        if (item_database != nullptr) {
            const Item& item = require_item(*item_database, tile.foreground_item_id);
            grow_time = item.grow_time;
            has_grow_time = true;
            return;
        }
        has_grow_time = false;
    };

    auto read_training_record = [&](TrainingPort::Record& record) {
        for (auto& field : record.values) {
            field = data.read_u32();
        }
        record.count = data.read_u32();
        data.require_count(record.count, 8);
        record.pairs.clear();
        record.pairs.reserve(static_cast<size_t>(record.count));
        for (uint32_t i = 0; i < record.count; ++i) {
            std::array<uint32_t, 2> pair{};
            pair[0] = data.read_u32();
            pair[1] = data.read_u32();
            record.pairs.push_back(pair);
        }
    };

    auto read_ghidra_cybot_commands = [&](CyBot& value, uint32_t count) {
        data.require_count(count, 19);
        for (uint32_t i = 0; i < count; ++i) {
            CyBotCommandData command{};
            command.command_id = data.read_u32();
            command.ghidra_flag = data.read_u8();
            command.ghidra_value2 = data.read_u32();
            command.ghidra_value3 = data.read_u32();
            for (auto& byte : command.ghidra_unknown) {
                byte = data.read_u8();
            }
            command.ghidra_text = data.read_u16_string();
            command.has_ghidra_layout = true;
            value.ghidra_commands.push_back(std::move(command));
        }
    };

    auto put_le32 = [](std::array<uint8_t, 12>& target,
                       size_t offset,
                       uint32_t value) {
        target[offset + 0] = static_cast<uint8_t>(value & 0xFF);
        target[offset + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
        target[offset + 2] = static_cast<uint8_t>((value >> 16) & 0xFF);
        target[offset + 3] = static_cast<uint8_t>((value >> 24) & 0xFF);
    };

    tile.extra_type = item_type;

    switch (item_type) {
    case 1: { // Sign
        Sign value;
        value.text = data.read_u16_string();
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.text2 = data.read_u16_string();
            value.text3 = data.read_u16_string();
        }
        value.flags = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 2: { // Door
        Door value;
        value.text = data.read_u16_string();
        value.owner_uid = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 3: { // Lock
        Lock value;
        value.settings = data.read_u8();
        value.owner_uid = data.read_u32();
        value.access_count = data.read_u32();
        data.require_count(value.access_count, sizeof(uint32_t));
        value.access_uids.reserve(static_cast<size_t>(value.access_count));
        for (uint32_t i = 0; i < value.access_count; ++i) {
            value.access_uids.push_back(data.read_u32());
        }
        if (current_options.use_ghidra_extensions) {
            if (version > 11) {
                value.unknown_version_value1 = data.read_u32();
                value.has_unknown_version_value1 = true;
            }
            if (version > 12) {
                value.unknown_version_value2 = data.read_u32();
                value.has_unknown_version_value2 = true;
            }
            tile.tile_type = std::move(value);
            break;
        }
        value.minimum_level = data.read_u8();
        data.skip(7);
        if (tile.foreground_item_id == 5814) {
            data.skip(16);
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 4: { // Seed
        Seed value;
        value.time_passed = data.read_u32();
        value.item_on_tree = data.read_u8();
        value.seedID = tile.foreground_item_id;
        value.elapsed = std::chrono::seconds(value.time_passed);
        resolve_grow_time(value.grow_time, value.has_grow_time);
        value.ready_to_harvest =
            value.has_grow_time &&
            static_cast<uint64_t>(value.time_passed) >=
                static_cast<uint64_t>(value.grow_time);
        tile.tile_type = std::move(value);
        break;
    }
    case 6: { // Mailbox
        Mailbox value;
        value.unknown_1 = data.read_u16_string();
        value.unknown_2 = data.read_u16_string();
        value.unknown_3 = data.read_u16_string();
        value.unknown_4 = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 7: { // Bulletin
        Bulletin value;
        value.unknown_1 = data.read_u16_string();
        value.unknown_2 = data.read_u16_string();
        value.unknown_3 = data.read_u16_string();
        value.unknown_4 = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 8: { // Dice
        Dice value;
        value.symbol = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 9: { // ChemicalSource
        ChemicalSource value;
        value.time_passed = data.read_u32();
        uint32_t grow_time = 0;
        bool has_grow_time = false;
        resolve_grow_time(grow_time, has_grow_time);
        value.ready_to_harvest =
            has_grow_time &&
            static_cast<uint64_t>(value.time_passed) >=
                static_cast<uint64_t>(grow_time);
        value.elapsed = std::chrono::seconds(value.time_passed);
        if (current_options.use_ghidra_extensions &&
            (tile.foreground_item_id == 0x14c6 ||
             (tile.foreground_item_id == 0x29a0 && version > 16))) {
            value.ghidra_item_value = data.read_u32();
            value.has_ghidra_item_value = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 10: { // AchievementBlock
        AchievementBlock value;
        value.unknown_1 = data.read_u32();
        value.tile_type = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 11: { // HearthMonitor
        HearthMonitor value;
        value.unknown_1 = data.read_u32();
        value.player_name = data.read_u16_string();
        tile.tile_type = std::move(value);
        break;
    }
    case 12: { // DonationBox
        DonationBox value;
        value.unknown_1 = data.read_u16_string();
        value.unknown_2 = data.read_u16_string();
        value.unknown_3 = data.read_u16_string();
        value.unknown_4 = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 13: { // UnknownType13 (same string-triplet payload as 6/7/12)
        UnknownType13 value;
        value.text1 = data.read_u16_string();
        value.text2 = data.read_u16_string();
        value.text3 = data.read_u16_string();
        value.value = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 14: { // Mannequin
        Mannequin value;
        value.text = data.read_u16_string();
        value.unknown_1 = data.read_u8();
        value.clothing_1 = data.read_u32();
        value.clothing_2 = data.read_u16();
        value.clothing_3 = data.read_u16();
        value.clothing_4 = data.read_u16();
        value.clothing_5 = data.read_u16();
        value.clothing_6 = data.read_u16();
        value.clothing_7 = data.read_u16();
        value.clothing_8 = data.read_u16();
        value.clothing_9 = data.read_u16();
        value.clothing_10 = data.read_u16();
        const bool special_item =
            value.clothing_1 == 0x1650 || value.clothing_1 == 0x273c ||
            value.clothing_2 == 0x1650 || value.clothing_2 == 0x273c ||
            value.clothing_3 == 0x1650 || value.clothing_3 == 0x273c ||
            value.clothing_4 == 0x1650 || value.clothing_4 == 0x273c ||
            value.clothing_5 == 0x1650 || value.clothing_5 == 0x273c ||
            value.clothing_6 == 0x1650 || value.clothing_6 == 0x273c ||
            value.clothing_7 == 0x1650 || value.clothing_7 == 0x273c ||
            value.clothing_8 == 0x1650 || value.clothing_8 == 0x273c ||
            value.clothing_9 == 0x1650 || value.clothing_9 == 0x273c ||
            value.clothing_10 == 0x1650 || value.clothing_10 == 0x273c;
        if (current_options.use_ghidra_extensions && version > 3 &&
            special_item) {
            value.special_value1 = data.read_u32();
            value.special_value2 = data.read_u32();
            value.has_special_values = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 15: { // BunnyEgg
        BunnyEgg value;
        value.egg_placed = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 16: { // GamePack
        GamePack value;
        value.team = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 17: { // GameGenerator
        tile.tile_type = GameGenerator{};
        break;
    }
    case 18: { // XenoniteCrystal
        XenoniteCrystal value;
        value.unknown_1 = data.read_u8();
        value.unknown_2 = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 19: { // PhoneBooth
        PhoneBooth value;
        for (auto& clothing : value.clothing) {
            clothing = data.read_u16();
        }
        value.clothing_1 = value.clothing[0];
        value.clothing_2 = value.clothing[1];
        value.clothing_3 = value.clothing[2];
        value.clothing_4 = value.clothing[3];
        value.clothing_5 = value.clothing[4];
        value.clothing_6 = value.clothing[5];
        value.clothing_7 = value.clothing[6];
        value.clothing_8 = value.clothing[7];
        value.clothing_9 = value.clothing[8];
        tile.tile_type = std::move(value);
        break;
    }
    case 20: { // Crystal
        Crystal value;
        value.unknown_1 = data.read_u16_string();
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_count = data.read_u32();
            data.require_count(value.ghidra_count, sizeof(uint32_t));
            value.ghidra_values.reserve(static_cast<size_t>(value.ghidra_count));
            for (uint32_t i = 0; i < value.ghidra_count; ++i) {
                value.ghidra_values.push_back(data.read_u32());
            }
            value.has_ghidra_values = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 21: { // CrimeInProgress
        CrimeInProgress value;
        value.unknown_1 = data.read_u16_string();
        value.unknown_2 = data.read_u32();
        value.unknown_3 = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 22: { // Ghidra arm consumes no payload.
        tile.tile_type = UnknownType22{};
        break;
    }
    case 23: { // DisplayBlock
        DisplayBlock value;
        value.item_id = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 24: { // VendingMachine
        VendingMachine value;
        value.item_id = data.read_u32();
        value.price = data.read_i32();
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_value1 = data.read_u32();
            value.ghidra_value2 = data.read_u32();
            value.has_ghidra_values = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 25: { // FishTankPort
        FishTankPort value;
        if (current_options.use_ghidra_extensions) {
            value.ghidra_text = data.read_u16_string();
            value.ghidra_count = data.read_u32();
            value.ghidra_value = data.read_u32();
            data.require_count(value.ghidra_count, sizeof(uint32_t));
            value.ghidra_values.reserve(static_cast<size_t>(value.ghidra_count));
            for (uint32_t i = 0; i < value.ghidra_count; ++i) {
                value.ghidra_values.push_back(data.read_u32());
            }
            if (version > 23 && !current_options.param6_bit0) {
                value.ghidra_optional_text = data.read_u16_string();
                value.has_ghidra_optional_text = true;
            }
            value.has_ghidra_layout = true;
        } else {
            value.flags = data.read_u8();
            const uint32_t fish_count = data.read_u32();
            const uint32_t pair_count = fish_count / 2;
            data.require_count(pair_count, sizeof(FishInfo));
            value.fishes.reserve(static_cast<size_t>(pair_count));
            for (uint32_t i = 0; i < pair_count; ++i) {
                FishInfo fish;
                fish.fish_item_id = data.read_u32();
                fish.lbs = data.read_u32();
                value.fishes.push_back(fish);
            }
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 26: { // SolarCollector
        SolarCollector value;
        if (current_options.use_ghidra_extensions) {
            value.ghidra_value1 = data.read_u8();
            value.ghidra_value2 = data.read_u32();
            value.has_ghidra_values = true;
        } else {
            data.read_exact(value.unknown_1.data(), value.unknown_1.size());
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 27: { // Forge
        Forge value;
        value.temperature = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 28: { // GivingTree
        GivingTree value;
        value.unknown_1 = data.read_u8();
        value.unknown_2 = data.read_u32();
        value.unknown_3 = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 29: { // Ghidra arm has no per-type payload.
        tile.tile_type = UnknownType29{};
        break;
    }
    case 30: { // SteamOrgan
        SteamOrgan value;
        value.instrument_type = data.read_u8();
        value.note = data.read_u32();
        if (current_options.use_ghidra_extensions) {
            value.ghidra_value2 = data.read_u32();
            value.has_ghidra_value2 = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 31: { // SilkWorm
        SilkWorm value;
        value.type_ = data.read_u8();
        value.name = data.read_u16_string();
        value.age = data.read_u32();
        value.unknown_1 = data.read_u32();
        value.unknown_2 = data.read_u32();
        value.can_be_fed = data.read_u8();
        std::array<uint32_t, 4> nested{};
        uint32_t food_saturation = 0;
        uint32_t water_saturation = 0;
        uint32_t color = 0;
        uint32_t sick_duration = 0;
        bool ghidra_nested_available = false;
        if (current_options.use_ghidra_extensions) {
            ghidra_nested_available =
                current_options.type31_nested_available_lookup
                    ? current_options.type31_nested_available_lookup(tile)
                    : current_options.type31_nested_available;
            if (ghidra_nested_available) {
                for (auto& field : nested) {
                    field = data.read_u32();
                }
            }
        } else {
            food_saturation = data.read_u32();
            water_saturation = data.read_u32();
            color = data.read_u32();
            sick_duration = data.read_u32();
        }
        value.food_saturation = food_saturation;
        value.water_saturation = water_saturation;
        value.color.a = static_cast<uint8_t>(color >> 24);
        value.color.r = static_cast<uint8_t>((color >> 16) & 0xFF);
        value.color.g = static_cast<uint8_t>((color >> 8) & 0xFF);
        value.color.b = static_cast<uint8_t>(color & 0xFF);
        value.sick_duration = sick_duration;
        value.ghidra_nested_values = nested;
        value.has_ghidra_nested_values =
            current_options.use_ghidra_extensions && ghidra_nested_available;
        value.has_ghidra_layout = current_options.use_ghidra_extensions;
        tile.tile_type = std::move(value);
        break;
    }
    case 32: { // SewingMachine
        SewingMachine value;
        const uint32_t bolt_len = data.read_u32();
        data.require_count(bolt_len, sizeof(uint32_t));
        value.bolt_id_list.reserve(static_cast<size_t>(bolt_len));
        for (uint32_t i = 0; i < bolt_len; ++i) {
            value.bolt_id_list.push_back(data.read_u32());
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 33: { // CountryFlag
        CountryFlag value;
        if (current_options.use_ghidra_extensions) {
            if (!current_options.param6_bit0 ||
                tile.foreground_item_id == 0x0d42) {
                value.ghidra_value = data.read_u32();
                value.country = data.read_u16_string();
                value.has_ghidra_payload = true;
            }
        } else {
            value.country = data.read_u16_string();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 34: { // LobsterTrap
        LobsterTrap value;
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_value1 = data.read_u32();
            value.ghidra_value2 = data.read_u32();
            value.has_ghidra_values = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 35: { // PaintingEasel
        PaintingEasel value;
        value.item_id = data.read_u32();
        value.label = data.read_u16_string();
        tile.tile_type = std::move(value);
        break;
    }
    case 36: { // PetBattleCage
        PetBattleCage value;
        value.label = data.read_u16_string();
        value.base_pet = data.read_u32();
        value.combined_pet_1 = data.read_u32();
        value.combined_pet_2 = data.read_u32();
        put_le32(value.unknown_1, 0, value.base_pet);
        put_le32(value.unknown_1, 4, value.combined_pet_1);
        put_le32(value.unknown_1, 8, value.combined_pet_2);
        tile.tile_type = std::move(value);
        break;
    }
    case 37: { // PetTrainer
        PetTrainer value;
        value.name = data.read_u16_string();
        value.pet_total_count = data.read_u32();
        value.unknown_1 = data.read_u32();
        data.require_count(value.pet_total_count, sizeof(uint32_t));
        value.pets_id.reserve(static_cast<size_t>(value.pet_total_count));
        for (uint32_t i = 0; i < value.pet_total_count; ++i) {
            value.pets_id.push_back(data.read_u32());
        }
        if (current_options.use_ghidra_extensions && version > 23 &&
            !current_options.param6_bit0) {
            value.ghidra_optional_text = data.read_u16_string();
            value.has_ghidra_optional_text = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 38: { // SteamEngine
        SteamEngine value;
        value.temperature = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 39: { // LockBot
        LockBot value;
        value.time_passed = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 40: { // WeatherMachine
        WeatherMachine value;
        value.settings = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 41: { // SpiritStorageUnit
        SpiritStorageUnit value;
        value.ghost_jar_count = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 42: { // DataBedrock
        if (!current_options.use_ghidra_extensions) {
            data.skip(21);
            tile.tile_type = DataBedrock{};
            break;
        }
        DataBedrock value;
        value.initial_flag = data.read_u8();
        if (!current_options.param6_bit0) {
            value.tile_flags.push_back(data.read_u8());
        }
        if (current_options.tile_version > 18) {
            for (int i = 0; i < 3; ++i) {
                value.tile_values.push_back(data.read_u32());
            }
        }
        if (current_options.tile_version > 17) {
            value.tile_value4 = data.read_u32();
            value.has_tile_value4 = true;
        }
        if (version > 18) {
            for (int i = 0; i < 3; ++i) {
                value.world_values.push_back(data.read_u32());
            }
        }
        if (version > 18 && version != 19) {
            for (int i = 0; i < 2; ++i) {
                value.world_tail.push_back(data.read_u32());
            }
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 43: { // Shelf
        Shelf value;
        value.top_left_item_id = data.read_u32();
        value.top_right_item_id = data.read_u32();
        value.bottom_left_item_id = data.read_u32();
        value.bottom_right_item_id = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 44: { // VipEntrance
        VipEntrance value;
        value.unknown_1 = data.read_u8();
        value.owner_uid = data.read_u32();
        const uint32_t access_count = data.read_u32();
        data.require_count(access_count, sizeof(uint32_t));
        value.access_uids.reserve(static_cast<size_t>(access_count));
        for (uint32_t i = 0; i < access_count; ++i) {
            value.access_uids.push_back(data.read_u32());
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 45: { // ChallangeTimer
        ChallangeTimer value;
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_text = data.read_u16_string();
            value.ghidra_value1 = data.read_u32();
            value.ghidra_value2 = data.read_u32();
            value.ghidra_value3 = data.read_u32();
            value.ghidra_value4 = data.read_u32();
            value.ghidra_flag = data.read_u8();
            value.has_ghidra_data = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 46: { // Spotlight (Ghidra has no switch arm)
        tile.tile_type = Spotlight{};
        break;
    }
    case 47: { // FishWallMount
        FishWallMount value;
        value.label = data.read_u16_string();
        value.item_id = data.read_u32();
        value.lb = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 48: { // Portrait
        Portrait value;
        value.label = data.read_u16_string();
        value.unknown_1 = data.read_u32();
        value.unknown_2 = data.read_u32();
        value.unknown_3 = data.read_u32();
        value.unknown_4 = data.read_u32();
        if (current_options.use_ghidra_extensions) {
            for (auto& field : value.ghidra_item_values) {
                field = data.read_u16();
            }
            const bool special_values =
                current_options.type48_special_values_lookup
                    ? current_options.type48_special_values_lookup(tile)
                    : current_options.type48_special_values;
            const bool later_text =
                current_options.type48_later_text_lookup
                    ? current_options.type48_later_text_lookup(tile)
                    : current_options.type48_later_text;
            if (version > 3 && special_values) {
                for (auto& field : value.ghidra_special_values) {
                    field = data.read_u32();
                }
                value.has_ghidra_special_values = true;
            }
            if (version > 8) {
                value.ghidra_later_value = data.read_u32();
                value.has_ghidra_later_value = true;
            }
            if (current_options.tile_version > 22 && later_text) {
                value.ghidra_later_text = data.read_u16_string();
                value.has_ghidra_later_text = true;
            }
        } else {
            value.face = data.read_u32();
            value.hat = data.read_u32();
            value.hair = data.read_u32();
            value.unknown_5 = data.read_u16();
            value.unknown_6 = data.read_u16();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 49: { // GuildWeatherMachine
        GuildWeatherMachine value;
        value.unknown_1 = data.read_u32();
        value.gravity = data.read_u32();
        value.flags = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 50: { // FossilPrepStation
        FossilPrepStation value;
        value.unknown_1 = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 51: { // DnaExtractor
        DnaExtractor value;
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            const uint32_t count = data.read_u32();
            data.require_count(count, sizeof(uint32_t));
            value.ghidra_values.reserve(static_cast<size_t>(count));
            for (uint32_t i = 0; i < count; ++i) {
                value.ghidra_values.push_back(data.read_u32());
            }
            value.has_ghidra_data = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 52: { // Howler
        Howler value;
        if (current_options.use_ghidra_extensions) {
            value.ghidra_value1 = data.read_u8();
            value.ghidra_value2 = data.read_u8();
            value.ghidra_value3 = data.read_u32();
            value.has_ghidra_data = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 53: { // ChemsynthTank
        ChemsynthTank value;
        if (!current_options.use_ghidra_extensions ||
            current_options.param6_bit0) {
            value.current_chem = data.read_u32();
            value.target_chem = data.read_u32();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 54: { // StorageBlock
        StorageBlock value;
        if (current_options.use_ghidra_extensions) {
            value.ghidra_text = data.read_u16_string();
            value.has_ghidra_layout = true;
        } else {
            const uint16_t data_len = data.read_u16();
            if (data_len > data.remaining()) {
                throw ParseError("truncated world.dat payload");
            }
            const uint32_t item_count = data_len / 13;
            value.items.reserve(item_count);
            for (uint32_t i = 0; i < item_count; ++i) {
                data.skip(3);
                StorageBlockItemInfo info;
                info.id = data.read_u32();
                data.skip(2);
                info.amount = data.read_u32();
                value.items.push_back(info);
            }
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 55: { // CookingOven
        CookingOven value;
        value.temperature_level = data.read_u32();
        const uint32_t ingredient_count = data.read_u32();
        if (current_options.use_ghidra_extensions) {
            data.require_count(ingredient_count, sizeof(uint32_t));
            value.ghidra_values.reserve(static_cast<size_t>(ingredient_count));
            for (uint32_t i = 0; i < ingredient_count; ++i) {
                value.ghidra_values.push_back(data.read_u32());
            }
            value.unknown_1 = data.read_u32();
            if (version > 13) {
                value.ghidra_optional_value = data.read_u64();
                value.has_ghidra_optional_value = true;
            }
            value.has_ghidra_layout = true;
        } else {
            data.require_count(ingredient_count, 8);
            value.ingredients.reserve(static_cast<size_t>(ingredient_count));
            for (uint32_t i = 0; i < ingredient_count; ++i) {
                CookingOvenIngredientInfo ingredient;
                ingredient.item_id = data.read_u32();
                ingredient.time_added = data.read_u32();
                value.ingredients.push_back(ingredient);
            }
            value.unknown_1 = data.read_u32();
            value.unknown_2 = data.read_u32();
            value.unknown_3 = data.read_u32();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 56: { // AudioRack
        AudioRack value;
        value.note = data.read_u16_string();
        value.volume = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 57: { // GeigerCharger
        GeigerCharger value;
        value.unknown_1 = data.read_u32();
        value.seconds_from_start = std::min<uint32_t>(value.unknown_1, 3600);
        value.seconds_to_complete = 3600 - value.seconds_from_start;
        value.charging_percent = value.seconds_from_start / 36;
        value.minutes_from_start = value.seconds_from_start / 60;
        value.minutes_to_complete =
            value.minutes_from_start >= 60 ? 0 : 60 - value.minutes_from_start;
        tile.tile_type = std::move(value);
        break;
    }
    case 58: { // AdventureBegins
        AdventureBegins value;
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_flag = data.read_u8();
            value.ghidra_value = data.read_u32();
            value.ghidra_text = data.read_u16_string();
            value.has_ghidra_data = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 59: { // TombRobber
        TombRobber value;
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_text1 = data.read_u16_string();
            value.ghidra_text2 = data.read_u16_string();
            value.ghidra_flag = data.read_u8();
            value.has_ghidra_data = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 60: { // BalloonOMatic
        BalloonOMatic value;
        value.total_rarity = data.read_u32();
        value.team_type = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 61: { // TrainingPort
        TrainingPort value;
        if (current_options.use_ghidra_extensions) {
            for (auto& record : value.ghidra_records) {
                read_training_record(record);
            }
            value.has_ghidra_records = true;
        } else {
            value.fish_lb = data.read_u32();
            value.fish_status = data.read_u16();
            value.fish_id = data.read_u32();
            value.fish_total_exp = data.read_u32();
            value.fish_level = data.read_u32();
            value.unknown_2 = data.read_u32();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 62: { // ItemSucker
        ItemSucker value;
        value.item_id_to_suck = data.read_u32();
        value.item_amount = data.read_u32();
        if (current_options.use_ghidra_extensions) {
            value.ghidra_flag1 = data.read_u8();
            value.ghidra_flag2 = data.read_u8();
            value.has_ghidra_layout = true;
            if (current_options.param6_bit0) {
                value.ghidra_tail = data.read_u32();
            }
        } else {
            value.flags = data.read_u16();
            value.limit = data.read_u32();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 63: { // CyBot
        CyBot value;
        if (current_options.use_ghidra_extensions) {
            const uint32_t count = data.read_u32();
            read_ghidra_cybot_commands(value, count);
            value.ghidra_value1 = data.read_u32();
            value.ghidra_value2 = data.read_u32();
            value.has_ghidra_layout = true;
        } else {
            value.sync_timer = data.read_u32();
            value.activated = data.read_u32();
            const uint32_t command_data_count = data.read_u32();
            data.require_count(command_data_count, 15);
            value.command_datas.reserve(static_cast<size_t>(command_data_count));
            for (uint32_t i = 0; i < command_data_count; ++i) {
                CyBotCommandData command;
                command.command_id = data.read_u32();
                command.is_command_used = data.read_u32();
                data.skip(7);
                value.command_datas.push_back(std::move(command));
            }
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 64: { // UnknownType64
        if (current_options.use_ghidra_extensions) {
            UnknownType64 value;
            value.text = data.read_u16_string();
            tile.tile_type = std::move(value);
        } else {
            tile.tile_type = Basic{};
        }
        break;
    }
    case 65: { // GuildItem
        if (!current_options.use_ghidra_extensions) {
            data.skip(17);
        }
        tile.tile_type = GuildItem{};
        break;
    }
    case 66: { // Growscan
        Growscan value;
        value.unknown_1 = data.read_u8();
        tile.tile_type = std::move(value);
        break;
    }
    case 67: { // ContainmentFieldPowerNode
        ContainmentFieldPowerNode value;
        if (current_options.use_ghidra_extensions) {
            value.ghost_jar_count = data.read_u32();
            value.ghidra_value2 = data.read_u32();
            const uint32_t count = data.read_u32();
            data.require_count(count, sizeof(uint32_t));
            value.ghidra_values.reserve(static_cast<size_t>(count));
            for (uint32_t i = 0; i < count; ++i) {
                value.ghidra_values.push_back(data.read_u32());
            }
            value.has_ghidra_value2 = true;
            value.has_ghidra_layout = true;
        } else {
            value.ghost_jar_count = data.read_u32();
            const uint32_t count = data.read_u32();
            data.require_count(count, sizeof(uint32_t));
            value.unknown_1.reserve(static_cast<size_t>(count));
            for (uint32_t i = 0; i < count; ++i) {
                value.unknown_1.push_back(data.read_u32());
            }
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 68: { // SpiritBoard
        SpiritBoard value;
        if (current_options.use_ghidra_extensions) {
            value.unknown_1 = data.read_u32();
            value.ghidra_text1 = data.read_u16_string();
            value.ghidra_text2 = data.read_u16_string();
            const uint32_t count = data.read_u32();
            data.require_count(count, sizeof(uint32_t));
            value.ghidra_values.reserve(static_cast<size_t>(count));
            for (uint32_t i = 0; i < count; ++i) {
                value.ghidra_values.push_back(data.read_u32());
            }
            value.has_ghidra_layout = true;
        } else {
            value.unknown_1 = data.read_u32();
            value.unknown_2 = data.read_u32();
            value.unknown_3 = data.read_u32();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 69: { // TesseractManipulator
        TesseractManipulator value;
        value.gems = data.read_u32();
        value.unknown_2 = data.read_u32();
        value.item_id = data.read_u32();
        if (current_options.use_ghidra_extensions) {
            if (current_options.tile_version > 7) {
                value.unknown_4 = data.read_u32();
                value.has_fourth_value = true;
            }
        } else {
            value.unknown_4 = data.read_u32();
            value.has_fourth_value = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 70: { // UnknownType70
        if (current_options.use_ghidra_extensions) {
            UnknownType70 value;
            value.value1 = data.read_u32();
            value.value2 = data.read_u32();
            value.value3 = data.read_u32();
            if (current_options.tile_version > 7) {
                value.value4 = data.read_u32();
                value.has_value4 = true;
            }
            tile.tile_type = std::move(value);
        } else {
            tile.tile_type = Basic{};
        }
        break;
    }
    case 71: { // UnknownType71
        if (current_options.use_ghidra_extensions) {
            UnknownType71 value;
            value.value1 = data.read_u32();
            value.value2 = data.read_u32();
            value.value3 = data.read_u32();
            if (current_options.tile_version > 7) {
                value.version_value = data.read_u32();
                value.has_version = true;
            }
            const bool nested_object =
                current_options.type71_nested_object_lookup
                    ? current_options.type71_nested_object_lookup(tile)
                    : current_options.type71_nested_object;
            if (nested_object) {
                for (auto& field : value.nested_values) {
                    field = data.read_u32();
                }
                for (auto& field : value.nested_flags) {
                    field = data.read_u8();
                }
                value.has_nested = true;
            }
            value.tail1 = data.read_u32();
            value.tail2 = data.read_u32();
            tile.tile_type = std::move(value);
        } else {
            tile.tile_type = Basic{};
        }
        break;
    }
    case 72: { // StormyCloud
        StormyCloud value;
        value.sting_duration = data.read_u32();
        value.is_solid = data.read_u32();
        value.non_solid_duration = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 73: { // TemporaryPlatform
        TemporaryPlatform value;
        value.unknown_1 = data.read_u32();
        tile.tile_type = std::move(value);
        break;
    }
    case 74: { // SafeVault
        SafeVault value;
        if (current_options.use_ghidra_extensions &&
            !current_options.param6_bit0) {
            value.ghidra_text1 = data.read_u16_string();
            value.ghidra_text2 = data.read_u16_string();
            value.ghidra_text3 = data.read_u16_string();
            value.has_ghidra_data = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 75: { // AngelicCountingCloud
        AngelicCountingCloud value;
        value.is_raffling = data.read_u32();
        if (current_options.use_ghidra_extensions) {
            value.ghidra_text = data.read_u16_string();
            value.has_ghidra_layout = true;
        } else {
            value.unknown_1 = data.read_u16();
            value.ascii_code = data.read_u8();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 76: { // UnknownType76
        if (current_options.use_ghidra_extensions) {
            UnknownType76 value;
            for (auto& record : value.records) {
                read_training_record(record);
            }
            tile.tile_type = std::move(value);
        } else {
            tile.tile_type = Basic{};
        }
        break;
    }
    case 77: { // InfinityWeatherMachine
        InfinityWeatherMachine value;
        value.interval_minutes = data.read_u32();
        const uint32_t list_size = data.read_u32();
        data.require_count(list_size, sizeof(uint32_t));
        value.weather_machine_list.reserve(static_cast<size_t>(list_size));
        for (uint32_t i = 0; i < list_size; ++i) {
            value.weather_machine_list.push_back(data.read_u32());
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 78: { // UnknownType78
        if (current_options.use_ghidra_extensions) {
            UnknownType78 value;
            value.value = data.read_u32();
            tile.tile_type = std::move(value);
        } else {
            tile.tile_type = Basic{};
        }
        break;
    }
    case 79: { // PineappleGuzzler
        PineappleGuzzler value;
        if (current_options.use_ghidra_extensions) {
            value.ghidra_value = data.read_u32();
            value.has_ghidra_value = true;
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 80: { // KrakenGalaticBlock
        KrakenGalaticBlock value;
        if (current_options.use_ghidra_extensions) {
            for (auto& field : value.ghidra_values) {
                field = data.read_u32();
            }
            value.has_ghidra_layout = true;
        } else {
            value.pattern_index = data.read_u8();
            value.unknown_1 = data.read_u32();
            value.r = data.read_u8();
            value.g = data.read_u8();
            value.b = data.read_u8();
        }
        tile.tile_type = std::move(value);
        break;
    }
    case 81: { // FriendsEntrance
        FriendsEntrance value;
        value.owner_user_id = data.read_u32();
        const uint32_t packed = data.read_u32();
        value.unknown_1 = static_cast<uint16_t>(packed);
        value.unknown_2 = static_cast<uint16_t>(packed >> 16);
        value.ghidra_value2 = packed;
        value.has_ghidra_layout = current_options.use_ghidra_extensions;
        tile.tile_type = std::move(value);
        break;
    }
    default: {
        tile.tile_type = Basic{};
        break;
    }
    }
}

// ---------------------------------------------------------------------------
// TileTypeToString
// ---------------------------------------------------------------------------

std::string TileTypeToString(const TileType& tile_type) {
    static constexpr const char* names[] = {
        "Basic", "Door", "Sign", "Lock", "Seed", "Mailbox", "Bulletin", "Dice",
        "ChemicalSource", "AchievementBlock", "HearthMonitor", "DonationBox",
        "Mannequin", "BunnyEgg", "GamePack", "GameGenerator", "XenoniteCrystal",
        "PhoneBooth", "Crystal", "CrimeInProgress", "DisplayBlock",
        "VendingMachine", "GivingTree", "CountryFlag", "WeatherMachine",
        "DataBedrock", "Spotlight", "FishTankPort", "SolarCollector", "Forge",
        "SteamOrgan", "SilkWorm", "SewingMachine", "LobsterTrap",
        "PaintingEasel", "PetBattleCage", "PetTrainer", "SteamEngine", "LockBot",
        "SpiritStorageUnit", "Shelf", "VipEntrance", "ChallangeTimer",
        "FishWallMount", "Portrait", "GuildWeatherMachine", "FossilPrepStation",
        "DnaExtractor", "Howler", "ChemsynthTank", "StorageBlock",
        "CyBotCommandData", "CookingOven", "AudioRack", "GeigerCharger",
        "AdventureBegins", "TombRobber", "BalloonOMatic", "TrainingPort",
        "ItemSucker", "CyBot", "GuildItem", "Growscan",
        "ContainmentFieldPowerNode", "SpiritBoard", "StormyCloud",
        "TemporaryPlatform", "SafeVault", "AngelicCountingCloud",
        "InfinityWeatherMachine", "PineappleGuzzler", "KrakenGalaticBlock",
        "FriendsEntrance", "CookingOvenIngredientInfo", "TesseractManipulator",
        "UnknownType13", "UnknownType22", "UnknownType29", "UnknownType64",
        "UnknownType70", "UnknownType71", "UnknownType76", "UnknownType78"
    };
    const size_t index = tile_type.index();
    return index < sizeof(names) / sizeof(names[0]) ? names[index] : "Unknown";
}

std::string tile_type_to_string(const TileType& tile_type) {
    return TileTypeToString(tile_type);
}

// ---------------------------------------------------------------------------
// WorldBuilder
// ---------------------------------------------------------------------------

WorldBuilder::WorldBuilder() = default;

WorldBuilder& WorldBuilder::name(std::string value) {
    name_ = std::move(value);
    return *this;
}

WorldBuilder& WorldBuilder::dimensions(uint32_t width, uint32_t height) {
    width_ = width;
    height_ = height;
    return *this;
}

WorldBuilder& WorldBuilder::weather(WeatherType base, WeatherType current) {
    base_weather_ = base;
    current_weather_ = current;
    return *this;
}

World WorldBuilder::build() const {
    World world;
    world.name = name_;
    world.width = width_;
    world.height = height_;
    world.tile_count = width_ * height_;
    world.tiles.reserve(static_cast<size_t>(world.tile_count));
    world.dropped = Dropped::with_capacity(0);
    world.base_weather = base_weather_;
    world.current_weather = current_weather_;
    world.is_error = false;
    world.version = 0;
    world.flags = 0;
    return world;
}

} // namespace gtworld
