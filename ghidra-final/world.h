#pragma once
#include "world_struct.h"

#include <limits>
#include <stdexcept>
#include <iostream>

template <typename T>
static T world_read_le(const uint8_t* data, size_t position, size_t size) {
    if (position > size || sizeof(T) > size - position) {
        throw std::runtime_error("truncated world.dat field");
    }
    if constexpr (std::is_integral_v<T> && !std::is_same_v<T, bool>) {
        using U = std::make_unsigned_t<T>;
        U bits = 0;
        for (size_t i = 0; i < sizeof(T); ++i) {
            bits |= static_cast<U>(data[position + i]) << (i * 8);
        }
        T value{};
        std::memcpy(&value, &bits, sizeof(T));
        return value;
    } else if constexpr (std::is_same_v<T, float>) {
        const uint32_t bits = world_read_le<uint32_t>(data, position, size);
        float value{};
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    } else if constexpr (std::is_same_v<T, double>) {
        const uint64_t bits = world_read_le<uint64_t>(data, position, size);
        double value{};
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    } else {
        static_assert(std::is_arithmetic_v<T>, "world_read_le supports arithmetic fields only");
    }
}

static uint8_t world_read_u8(const uint8_t* data, size_t position, size_t size) {
    if (position >= size) {
        throw std::runtime_error("truncated world.dat byte");
    }
    return data[position];
}

static std::string world_read_string(const uint8_t* data, size_t position, size_t length, size_t size) {
    if (position > size || length > size - position) {
        throw std::runtime_error("truncated world.dat string");
    }
    return std::string(reinterpret_cast<const char*>(data + position), length);
}

static void world_require(const uint8_t* data, size_t position, size_t length, size_t size) {
    (void)data;
    if (position > size || length > size - position) {
        throw std::runtime_error("truncated world.dat payload");
    }
}

static void world_skip(const uint8_t* data, size_t& position, size_t length, size_t size) {
    world_require(data, position, length, size);
    position += length;
}

static void world_require_count(const uint8_t* data, size_t position, uint32_t count, size_t stride, size_t size) {
    if (stride != 0 && count > (size - (position <= size ? position : size)) / stride) {
        throw std::runtime_error("world.dat array count exceeds remaining payload at offset " +
            std::to_string(position) + " (count=" + std::to_string(count) +
            ", stride=" + std::to_string(stride) + ", size=" + std::to_string(size) + ")");
    }
    world_require(data, position, static_cast<size_t>(count) * stride, size);
}

inline void World::reset() {
    name = "EXIT";
    width = 0;
    height = 0;
    tile_count = 0;
    version = 0;
    flags = 0;
    tiles.clear();
    dropped.items.clear();
    dropped.items_count = 0;
    dropped.last_dropped_item_uid = 0;
    base_weather = 0;
    current_weather = 0;
    parseError.clear();
}

inline void World::parse(uint8_t* data, size_t extData) {
    parse(data, extData, ParseOptions{});
}

inline void World::parse(uint8_t* data, size_t extData, const ParseOptions& options) {
    reset();
    active_data_size = extData;
    /*
    json jsonData;
    for (size_t j = 0; j < extData; j++) {
        uint8_t data8 = *reinterpret_cast<const uint8_t*>(&data[j]);
        uint16_t data16 = *reinterpret_cast<const uint16_t*>(&data[j]);
        uint32_t data32 = *reinterpret_cast<const uint32_t*>(&data[j]);
        json entry = {
            {"index", j},
            {"data8", data8},
            {"data16", data16},
            {"data32", data32}
        };
        jsonData.push_back(entry);
    }
    std::ofstream file("output.json");
    if (file.is_open()) {
        file << jsonData.dump(4); // 4 = indentasi biar rapi
        file.close();
        std::cout << "Data tersimpan dalam output.json\n";
    }
    else {
        std::cerr << "Gagal membuka file!\n";
    }
    */
    try {
        parseStatus = "none";
        parseError.clear();
        current_options = options;
        size_t position = 0;
        if (data == nullptr || extData < 8) {
            throw std::runtime_error("world.dat is shorter than its fixed header");
        }
        version = world_read_le<uint16_t>(data, position, active_data_size);
        position += sizeof(uint16_t);
        flags = world_read_le<uint32_t>(data, position, active_data_size);
        position += sizeof(uint32_t);

        // read the world name
        uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
        position += sizeof(uint16_t);

        this->name = world_read_string(data, position, str_len, active_data_size);
        position += str_len;

        // read width, height, tile_count
        this->width = world_read_le<uint32_t>(data, position, active_data_size);
        position += sizeof(uint32_t);

        this->height = world_read_le<uint32_t>(data, position, active_data_size);
        position += sizeof(uint32_t);

        this->tile_count = world_read_le<uint32_t>(data, position, active_data_size);
        position += sizeof(uint32_t);

        if (width == 0 || height == 0) {
            throw std::runtime_error("world.dat dimensions must be non-zero");
        }
        world_require_count(data, position + 5, tile_count, 8, active_data_size);

        world_skip(data, position, 5, active_data_size);

        // parse tiles
        for (uint32_t i = 0; i < this->tile_count; ++i) {
            Tile tile;

            tile.foreground_item_id = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            tile.background_item_id = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            tile.parent_block_index = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            tile.x = i % this->width;
            tile.y = i / this->width;

            tile.flags_number = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            tile.flags = TileFlags::from_u16(tile.flags_number);

            if (tile.flags.has_parent) {
                uint16_t parent = world_read_le<uint16_t>(data, position, active_data_size);
                (void)parent; // Rust also consumes this field without storing it.
                position += sizeof(uint16_t);
            }

            if (tile.flags.has_extra_data) {
                uint8_t extra_tile_type = world_read_u8(data, position, active_data_size);
                position += sizeof(uint8_t);
                tile.extra_type = extra_tile_type;
                const size_t extra_payload_start = position;
                this->get_extra_tile_data(tile, data, position, extra_tile_type, extData);
                const size_t extra_payload_end = position;
                tile.extra_data_raw.assign(data + extra_payload_start, data + extra_payload_end);
                get_ghidra_common_tail(tile, data, position);
            }

            static const std::vector<uint16_t> cbor_foreground_ids = {
                15376, 15546, 3548, 12598, 14662, 14666,
                8624, 8630, 8636, 8642, 8648, 8654, 8660, 8666,
                8672, 8678, 8684, 8690, 8696, 8702, 8708, 8714
            };
            if (std::find(cbor_foreground_ids.begin(), cbor_foreground_ids.end(), tile.foreground_item_id)
                != cbor_foreground_ids.end()) {
                uint32_t extra_len = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                world_require(data, position, extra_len, active_data_size);
                tile.cbor_data.assign(data + position, data + position + extra_len);
                position += extra_len;
            }
            /*
            std::cout << "[Berhasil Akses Tile ke " << i << " (" << position << ") < (" << extData << ")" << "]\n1.Foreground And Background:" << tile.foreground_item_id << " : " << tile.background_item_id << "\nX,Y: " << tile.x << " : " << tile.y << "\nType: " << tile.tile_type << std::endl;
            // push tile

            json tile_json = {
        {"index", i},
        {"position", position},
        {"extData", extData},
        {"foreground_item_id", tile.foreground_item_id},
        {"background_item_id", tile.background_item_id},
        {"x", tile.x},
        {"y", tile.y},
        {"Flags Number", tile.flags_number},
            };
            map_json.push_back(tile_json);

            */
            this->tiles.push_back(tile);
        }
        /*
        std::ofstream file("map.json");
        if (file.is_open()) {
            file << map_json.dump(4); // Indentasi agar lebih rapi
            file.close();
            std::cout << "Data tersimpan dalam map.json\n";
        }
        else {
            std::cerr << "Gagal membuka file!\n";
        }
        */
        // skip 12 unknown bytes
        world_skip(data, position, 12, active_data_size);

        // read dropped item info
        this->dropped.items_count = world_read_le<uint32_t>(data, position, active_data_size);
        position += sizeof(uint32_t);
        world_require_count(data, position + sizeof(uint32_t), this->dropped.items_count, 16, active_data_size);

        this->dropped.last_dropped_item_uid = world_read_le<uint32_t>(data, position, active_data_size);
        position += sizeof(uint32_t);

        for (uint32_t i = 0; i < this->dropped.items_count; ++i) {
            DroppedItem item;
            item.id = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            item.x = world_read_le<float>(data, position, active_data_size);
            position += sizeof(float);

            item.y = world_read_le<float>(data, position, active_data_size);
            position += sizeof(float);

            item.count = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            item.flags = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            item.uid = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            this->dropped.items.push_back(item);
        }

        // read base_weather, skip 2 unknown bytes, read current_weather
        uint16_t base_weather_val = world_read_le<uint16_t>(data, position, active_data_size);
        position += sizeof(uint16_t);

        position += sizeof(uint16_t); // skip unknown

        uint16_t current_weather_val = world_read_le<uint16_t>(data, position, active_data_size);
        position += sizeof(uint16_t);

        this->base_weather = base_weather_val;
        this->current_weather = current_weather_val;
        parseStatus = "success";
    } 
    catch (const std::exception& e) {
        std::cerr << "Exception in World::parse: " << e.what() << std::endl;
        parseError = e.what();
        tiles.clear();
        dropped.items.clear();
        parseStatus = "failed";
    }
    catch (...) {
        std::cerr << "Unknown exception in World::parse." << std::endl;
        parseError = "unknown exception";
        tiles.clear();
        dropped.items.clear();
        parseStatus = "failed";
    }
} 


// --------------------------------------------------
// get_extra_tile_data()
// --------------------------------------------------


inline void World::get_extra_tile_data(Tile& tile, uint8_t* data, size_t& position, uint8_t extra_tile_type) {
    get_extra_tile_data(tile, data, position, extra_tile_type, active_data_size);
}

inline void World::get_ghidra_common_tail(Tile& tile, uint8_t* data, size_t& position) {
    if (!current_options.use_ghidra_extensions || !current_options.decode_ghidra_common_tail) return;
    if (!current_options.item_flags_lookup) {
        throw std::runtime_error("Ghidra common tail requires item_flags_lookup for foreground items");
    }
    const uint16_t world_version = version;
    const uint8_t flags = current_options.item_flags_lookup(tile.foreground_item_id);
    auto take = [&](size_t count) {
        world_require(data, position, count, active_data_size);
        tile.ghidra_common_tail.insert(tile.ghidra_common_tail.end(), data + position, data + position + count);
        position += count;
    };
    if ((flags & 0x02) == 0) {
        if (tile.foreground_item_id == 0x1992 && world_version > 4) {
            take(24);
            if (world_version >= 11 && !current_options.param6_bit0) {
                take(4);
                take(8);
            }
            if (world_version >= 15) take(4);
        } else if ((current_options.common_tail_star_selector_lookup
                        ? current_options.common_tail_star_selector_lookup(tile)
                        : current_options.common_tail_star_selector) &&
                   world_version > 10 && !current_options.param6_bit0) {
            take(8);
        }
    } else {
        if (tile.foreground_item_id != 0x16b6) take(1);
        take(16);
    }
}

inline void World::get_extra_tile_data(Tile& tile, uint8_t* data, size_t& position, uint8_t extra_tile_type, size_t data_size) {
        active_data_size = data_size;
        tile.extra_type = extra_tile_type;
        switch (extra_tile_type) {
        case 1: { // gtworld-r: Sign
            uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string text = world_read_string(data, position, str_len, active_data_size);
            position += str_len;
            std::string text2, text3;
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                uint16_t len2 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                text2 = world_read_string(data, position, len2, active_data_size); position += len2;
                uint16_t len3 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                text3 = world_read_string(data, position, len3, active_data_size); position += len3;
            }
            uint8_t flags = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = Sign{ text, text2, text3, flags };
            break;
        }
        case 2: { // gtworld-r: Door
            uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string text = world_read_string(data, position, str_len, active_data_size);
            position += str_len;

            uint32_t owner_uid = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = Door{ text, owner_uid };
            break;
        }
        case 3: { // TileType::Lock
            uint8_t settings = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            uint32_t owner_uid = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint32_t access_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            world_require_count(data, position, access_count, sizeof(uint32_t), active_data_size);
            std::vector<uint32_t> access_uids;
            access_uids.reserve(access_count);
            for (uint32_t i = 0; i < access_count; ++i) {
                access_uids.push_back(world_read_le<uint32_t>(data, position, active_data_size));
                position += sizeof(uint32_t);
            }

            uint8_t minimum_level = 0;
            if (current_options.use_ghidra_extensions) {
                Lock value{ settings, owner_uid, access_count, access_uids, minimum_level };
                if (version > 11) {
                    value.unknown_version_value1 = world_read_le<uint32_t>(data, position, active_data_size);
                    position += 4;
                    value.has_unknown_version_value1 = true;
                }
                if (version > 12) {
                    value.unknown_version_value2 = world_read_le<uint32_t>(data, position, active_data_size);
                    position += 4;
                    value.has_unknown_version_value2 = true;
                }
                tile.tile_type = value;
                break;
            }
            minimum_level = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            world_skip(data, position, 7, active_data_size); // Rust-only payload

            if (tile.foreground_item_id == 5814) {
                world_skip(data, position, 16, active_data_size);
            }

            tile.tile_type = Lock{ settings, owner_uid, access_count, access_uids, minimum_level };
            break;
        }
        case 4: { // TileType::Seed
            uint32_t time_passed = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint8_t item_on_tree = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            Seed seed{ time_passed, item_on_tree, tile.foreground_item_id };
            if (current_options.grow_time_lookup) {
                seed.grow_time = current_options.grow_time_lookup(tile.foreground_item_id);
                seed.has_grow_time = true;
            }
            tile.tile_type = seed;
            break;
        }
        case 6: { // TileType::Mailbox
            uint16_t str_len_1 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_1 = world_read_string(data, position, str_len_1, active_data_size);
            position += str_len_1;

            uint16_t str_len_2 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_2 = world_read_string(data, position, str_len_2, active_data_size);
            position += str_len_2;

            uint16_t str_len_3 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_3 = world_read_string(data, position, str_len_3, active_data_size);
            position += str_len_3;

            uint8_t unknown_4 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = Mailbox{ unknown_1, unknown_2, unknown_3, unknown_4 };
            break;
        }
        case 7: { // TileType::Bulletin
            uint16_t str_len_1 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_1 = world_read_string(data, position, str_len_1, active_data_size);
            position += str_len_1;

            uint16_t str_len_2 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_2 = world_read_string(data, position, str_len_2, active_data_size);
            position += str_len_2;

            uint16_t str_len_3 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_3 = world_read_string(data, position, str_len_3, active_data_size);
            position += str_len_3;

            uint8_t unknown_4 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = Bulletin{ unknown_1, unknown_2, unknown_3, unknown_4 };
            break;
        }
        case 8: { // TileType::Dice
            uint8_t symbol = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = Dice{ symbol };
            break;
        }
        case 9: { // TileType::ChemicalSource
            uint32_t time_passed = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            bool ready_to_harvest = current_options.grow_time_lookup &&
                (time_passed >= current_options.grow_time_lookup(tile.foreground_item_id));

            std::chrono::seconds elapsed(time_passed);

            ChemicalSource value{ time_passed, ready_to_harvest, elapsed };
            if (current_options.use_ghidra_extensions &&
                (tile.foreground_item_id == 0x14c6 ||
                 (tile.foreground_item_id == 0x29a0 && version > 16))) {
                value.ghidra_item_value = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.has_ghidra_item_value = true;
            }
            tile.tile_type = value;
            break;
        }
        case 10: { // TileType::AchievementBlock
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint8_t tile_type = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = AchievementBlock{ unknown_1, tile_type };
            break;
        }
        case 11: { // TileType::HearthMonitor
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string player_name = world_read_string(data, position, str_len, active_data_size);
            position += str_len;

            tile.tile_type = HearthMonitor{ unknown_1, player_name };
            break;
        }
        case 12: { // TileType::DonationBox
            uint16_t str_len_1 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_1 = world_read_string(data, position, str_len_1, active_data_size);
            position += str_len_1;

            uint16_t str_len_2 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_2 = world_read_string(data, position, str_len_2, active_data_size);
            position += str_len_2;

            uint16_t str_len_3 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string unknown_3 = world_read_string(data, position, str_len_3, active_data_size);
            position += str_len_3;

            uint8_t unknown_4 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = DonationBox{ unknown_1, unknown_2, unknown_3, unknown_4 };
            break;
        }
        case 13: { // Ghidra: same string-triplet payload as types 6/7/12
            uint16_t len1 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string text1 = world_read_string(data, position, len1, active_data_size);
            position += len1;
            uint16_t len2 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string text2 = world_read_string(data, position, len2, active_data_size);
            position += len2;
            uint16_t len3 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string text3 = world_read_string(data, position, len3, active_data_size);
            position += len3;
            uint8_t flag = world_read_u8(data, position++, active_data_size);
            tile.tile_type = UnknownType13{ text1, text2, text3, flag };
            break;
        }
        case 14: { // TileType::Mannequin
            uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string text = world_read_string(data, position, str_len, active_data_size);
            position += str_len;

            uint8_t unknown_1 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            uint32_t clothing_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint16_t clothing_2 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_3 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_4 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_5 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_6 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_7 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_8 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_9 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_10 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            Mannequin mannequin{ text, unknown_1, clothing_1, clothing_2, clothing_3,
                clothing_4, clothing_5, clothing_6, clothing_7, clothing_8, clothing_9, clothing_10 };
            const bool special_item = clothing_1 == 0x1650 || clothing_1 == 0x273c ||
                clothing_2 == 0x1650 || clothing_2 == 0x273c ||
                clothing_3 == 0x1650 || clothing_3 == 0x273c ||
                clothing_4 == 0x1650 || clothing_4 == 0x273c ||
                clothing_5 == 0x1650 || clothing_5 == 0x273c ||
                clothing_6 == 0x1650 || clothing_6 == 0x273c ||
                clothing_7 == 0x1650 || clothing_7 == 0x273c ||
                clothing_8 == 0x1650 || clothing_8 == 0x273c ||
                clothing_9 == 0x1650 || clothing_9 == 0x273c ||
                clothing_10 == 0x1650 || clothing_10 == 0x273c;
            if (current_options.use_ghidra_extensions && version > 3 && special_item) {
                mannequin.special_value1 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                mannequin.special_value2 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                mannequin.has_special_values = true;
            }
            tile.tile_type = mannequin;
            break;
        }
        case 15: { // TileType::BunnyEgg
            uint32_t egg_placed = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = BunnyEgg{ egg_placed };
            break;
        }
        case 16: { // TileType::GamePack
            uint8_t team = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = GamePack{ team };
            break;
        }
        case 17: { // TileType::GameGenerator
            tile.tile_type = GameGenerator{};
            break;
        }
        case 18: { // TileType::XenoniteCrystal
            uint8_t unknown_1 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = XenoniteCrystal{ unknown_1, unknown_2 };
            break;
        }
        case 19: { // TileType::PhoneBooth
            uint16_t clothing_1 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_2 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_3 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_4 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_5 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_6 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_7 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_8 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            uint16_t clothing_9 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            tile.tile_type = PhoneBooth{
                clothing_1, clothing_2, clothing_3, clothing_4,
                clothing_5, clothing_6, clothing_7, clothing_8, clothing_9
            };
            break;
        }
        case 20: { // TileType::Crystal
            uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string unknown_1 = world_read_string(data, position, str_len, active_data_size);
            position += str_len;

            Crystal crystal{};
            crystal.unknown_1 = unknown_1;
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                crystal.ghidra_count = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                world_require_count(data, position, crystal.ghidra_count, sizeof(uint32_t), active_data_size);
                crystal.ghidra_values.reserve(crystal.ghidra_count);
                for (uint32_t i = 0; i < crystal.ghidra_count; ++i) {
                    crystal.ghidra_values.push_back(world_read_le<uint32_t>(data, position, active_data_size));
                    position += sizeof(uint32_t);
                }
                crystal.has_ghidra_values = true;
            }
            tile.tile_type = crystal;
            break;
        }

        case 21: { // TileType::CrimeInProgress
            uint16_t str_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string unknown_1 = world_read_string(data, position, str_len, active_data_size);
            position += str_len;

            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint8_t unknown_3 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            tile.tile_type = CrimeInProgress{ unknown_1, unknown_2, unknown_3 };
            break;
        }

        case 23: { // TileType::DisplayBlock
            uint32_t item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = DisplayBlock{ item_id };
            break;
        }

        case 24: { // TileType::VendingMachine
            uint32_t item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            int32_t price = world_read_le<int32_t>(data, position, active_data_size);
            position += sizeof(int32_t);

            VendingMachine value{ item_id, price };
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                value.ghidra_value1 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.ghidra_value2 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.has_ghidra_values = true;
            }
            tile.tile_type = value;
            break;
        }

        case 25: { // TileType::FishTankPort
            if (current_options.use_ghidra_extensions) {
                FishTankPort value{};
                uint16_t len = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text = world_read_string(data, position, len, active_data_size); position += len;
                value.ghidra_count = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.ghidra_value = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                world_require_count(data, position, value.ghidra_count, 4, active_data_size);
                for (uint32_t i = 0; i < value.ghidra_count; ++i) {
                    value.ghidra_values.push_back(world_read_le<uint32_t>(data, position, active_data_size)); position += 4;
                }
                if (version > 23 && !current_options.param6_bit0) {
                    uint16_t optional_len = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                    value.ghidra_optional_text = world_read_string(data, position, optional_len, active_data_size); position += optional_len;
                    value.has_ghidra_optional_text = true;
                }
                value.has_ghidra_layout = true;
                tile.tile_type = value;
                break;
            }
            uint8_t flags = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            uint32_t fish_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            std::vector<FishInfo> fishes;
            for (uint32_t i = 0; i < fish_count / 2; i++) {
                uint32_t fish_item_id = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);

                uint32_t lbs = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);

                fishes.push_back(FishInfo{ fish_item_id, lbs });
            }

            FishTankPort value{};
            value.flags = flags;
            value.fishes = std::move(fishes);
            tile.tile_type = value;
            break;
        }

        case 26: { // TileType::SolarCollector
            if (current_options.use_ghidra_extensions) {
                SolarCollector value{};
                value.ghidra_value1 = world_read_u8(data, position++, active_data_size);
                value.ghidra_value2 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.has_ghidra_values = true;
                tile.tile_type = value;
                break;
            }
            std::array<uint8_t, 5> unknown_1;
            world_require(data, position, 5, active_data_size);
            std::memcpy(unknown_1.data(), data + position, 5);
            position += 5;

            tile.tile_type = SolarCollector{ unknown_1 };
            break;
        }

        case 27: { // TileType::Forge
            uint32_t temperature = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = Forge{ temperature };
            break;
        }

        case 28: { // TileType::GivingTree
            uint8_t unknown_1 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint8_t unknown_3 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = GivingTree{ unknown_1, unknown_2, unknown_3 };
            break;
        }

        case 30: { // TileType::SteamOrgan
            uint8_t instrument_type = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            uint32_t note = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            SteamOrgan value{ instrument_type, note };
            if (current_options.use_ghidra_extensions) {
                value.ghidra_value2 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.has_ghidra_value2 = true;
            }
            tile.tile_type = value;
            break;
        }
        case 31: { // TileType::SilkWorm
            uint8_t type_ = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);

            uint16_t name_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string name = world_read_string(data, position, name_len, active_data_size);
            position += name_len;

            uint32_t age = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
            uint8_t can_be_fed = world_read_u8(data, position, active_data_size); position += 1;
            uint32_t food_saturation = 0, water_saturation = 0, color = 0, sick_duration = 0;
            std::array<uint32_t,4> nested{};
            bool ghidra_nested_available = false;
            if (current_options.use_ghidra_extensions) {
                ghidra_nested_available = current_options.type31_nested_available_lookup
                    ? current_options.type31_nested_available_lookup(tile)
                    : current_options.type31_nested_available;
                if (ghidra_nested_available) {
                    for (auto& v : nested) { v = world_read_le<uint32_t>(data, position, active_data_size); position += 4; }
                }
            } else {
                food_saturation = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                water_saturation = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                color = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                sick_duration = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
            }

            SilkWorm worm{
                type_, name, age, unknown_1, unknown_2, can_be_fed, food_saturation, water_saturation,
                {static_cast<uint8_t>(color >> 24), static_cast<uint8_t>((color >> 16) & 0xFF),
                 static_cast<uint8_t>((color >> 8) & 0xFF), static_cast<uint8_t>(color & 0xFF)},
                sick_duration
            };
            worm.ghidra_nested_values = nested;
            worm.has_ghidra_nested_values = current_options.use_ghidra_extensions && ghidra_nested_available;
            worm.has_ghidra_layout = current_options.use_ghidra_extensions;
            tile.tile_type = worm;
            break;
        }

        case 32: { // TileType::SewingMachine
            uint32_t bolt_len = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            std::vector<uint32_t> bolt_id_list;
            world_require_count(data, position, bolt_len, sizeof(uint32_t), active_data_size);
            for (uint32_t i = 0; i < bolt_len; i++) {
                uint32_t bolt_id = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                bolt_id_list.push_back(bolt_id);
            }

            tile.tile_type = SewingMachine{ bolt_id_list };
            break;
        }

        case 33: { // TileType::CountryFlag
            if (current_options.use_ghidra_extensions) {
                CountryFlag value{};
                // FUN_013d5884 case 0x21: payload is present when param_6 is
                // clear, or when the foreground item resolves to 0x0d42.
                if (!current_options.param6_bit0 || tile.foreground_item_id == 0x0d42) {
                    value.ghidra_value = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                    uint16_t len = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                    value.country = world_read_string(data, position, len, active_data_size); position += len;
                    value.has_ghidra_payload = true;
                }
                tile.tile_type = value;
                break;
            }
            uint16_t country_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string country = world_read_string(data, position, country_len, active_data_size);
            position += country_len;

            tile.tile_type = CountryFlag{ country };
            break;
        }

        case 34: { // TileType::LobsterTrap
            LobsterTrap value{};
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                value.ghidra_value1 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.ghidra_value2 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.has_ghidra_values = true;
            }
            tile.tile_type = value;
            break;
        }

        case 35: { // TileType::PaintingEasel
            uint32_t item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint16_t label_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string label = world_read_string(data, position, label_len, active_data_size);
            position += label_len;

            tile.tile_type = PaintingEasel{ item_id, label };
            break;
        }

        case 36: { // TileType::PetBattleCage
            uint16_t label_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string label = world_read_string(data, position, label_len, active_data_size);
            position += label_len;

            uint32_t base_pet = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint32_t combined_pet_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            uint32_t combined_pet_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = PetBattleCage{ label, base_pet, combined_pet_1, combined_pet_2 };
            break;
        }

        case 37: { // TileType::PetTrainer
            uint16_t name_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);

            std::string name = world_read_string(data, position, name_len, active_data_size);
            position += name_len;

            uint32_t pet_total_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            std::vector<uint32_t> pets_id;
            world_require_count(data, position, pet_total_count, 4, active_data_size);
            for (uint32_t i = 0; i < pet_total_count; i++) {
                uint32_t pet_id = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                pets_id.push_back(pet_id);
            }
            PetTrainer value{ name, pet_total_count, unknown_1, pets_id };
            if (current_options.use_ghidra_extensions && version > 23 && !current_options.param6_bit0) {
                uint16_t text_len = world_read_le<uint16_t>(data, position, active_data_size);
                position += sizeof(uint16_t);
                value.ghidra_optional_text = world_read_string(data, position, text_len, active_data_size);
                position += text_len;
                value.has_ghidra_optional_text = true;
            }
            tile.tile_type = value;
            break;
        }

        case 38: { // TileType::SteamEngine
            uint32_t temperature = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = SteamEngine{ temperature };
            break;
        }

        case 39: { // TileType::LockBot
            uint32_t time_passed = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            tile.tile_type = LockBot{ time_passed };
            break;
        }
        case 40: { // TileType::WeatherMachine
            uint32_t settings = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = WeatherMachine{ settings };
            break;
        }

        case 41: { // TileType::SpiritStorageUnit
            uint32_t ghost_jar_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = SpiritStorageUnit{ ghost_jar_count };
            break;
        }

        case 42: { // TileType::DataBedrock
            if (!current_options.use_ghidra_extensions) {
                world_skip(data, position, 21, active_data_size);
                tile.tile_type = DataBedrock{};
                break;
            }
            DataBedrock value{};
            value.initial_flag = world_read_u8(data, position++, active_data_size);
            if (!current_options.param6_bit0) value.tile_flags.push_back(world_read_u8(data, position++, active_data_size));
            if (current_options.tile_version > 18) for (int i=0;i<3;++i) { value.tile_values.push_back(world_read_le<uint32_t>(data,position,active_data_size)); position+=4; }
            if (current_options.tile_version > 17) { value.tile_value4=world_read_le<uint32_t>(data,position,active_data_size); position+=4; value.has_tile_value4=true; }
            if (version > 18) for (int i=0;i<3;++i) { value.world_values.push_back(world_read_le<uint32_t>(data,position,active_data_size)); position+=4; }
            if (version > 18 && version != 19) for (int i=0;i<2;++i) { value.world_tail.push_back(world_read_le<uint32_t>(data,position,active_data_size)); position+=4; }
            tile.tile_type = value;
            break;
        }

        case 43: { // TileType::Shelf
            uint32_t top_left_item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t top_right_item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t bottom_left_item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t bottom_right_item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = Shelf{ top_left_item_id, top_right_item_id, bottom_left_item_id, bottom_right_item_id };
            break;
        }

        case 44: { // TileType::VipEntrance
            uint8_t unknown_1 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            uint32_t owner_uid = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t access_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);

            std::vector<uint32_t> access_uids;
            world_require_count(data, position, access_count, sizeof(uint32_t), active_data_size);
            for (uint32_t i = 0; i < access_count; i++) {
                uint32_t uid = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                access_uids.push_back(uid);
            }

            tile.tile_type = VipEntrance{ unknown_1, owner_uid, access_uids };
            break;
        }

        case 45: { // TileType::ChallangeTimer
            ChallangeTimer value{};
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                uint16_t len = world_read_le<uint16_t>(data, position, active_data_size);
                position += sizeof(uint16_t);
                value.ghidra_text = world_read_string(data, position, len, active_data_size);
                position += len;
                value.ghidra_value1 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.ghidra_value2 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.ghidra_value3 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.ghidra_value4 = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                value.ghidra_flag = world_read_u8(data, position++, active_data_size);
                value.has_ghidra_data = true;
            }
            tile.tile_type = value;
            break;
        }

        case 46: {
            // Spotlight exists in the Rust TileType enum. Ghidra has no
            // switch arm for 0x2e, so this marker consumes no payload bytes.
            tile.tile_type = Spotlight{};
            break;
        }

        case 47: { // TileType::FishWallMount
            uint16_t label_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string label = world_read_string(data, position, label_len, active_data_size);
            position += label_len;
            uint32_t item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint8_t lb = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = FishWallMount{ label, item_id, lb };
            break;
        }

        case 48: { // TileType::Portrait pp
            uint16_t label_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string label = world_read_string(data, position, label_len, active_data_size);
            position += label_len; //Bener
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_3 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_4 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            if (current_options.use_ghidra_extensions) {
                Portrait value{};
                value.label = label;
                value.unknown_1 = unknown_1;
                value.unknown_2 = unknown_2;
                value.unknown_3 = unknown_3;
                value.unknown_4 = unknown_4;
                for(auto& field:value.ghidra_item_values){field=world_read_le<uint16_t>(data,position,active_data_size);position+=2;}
                const bool special_values = current_options.type48_special_values_lookup
                    ? current_options.type48_special_values_lookup(tile)
                    : current_options.type48_special_values;
                const bool later_text = current_options.type48_later_text_lookup
                    ? current_options.type48_later_text_lookup(tile)
                    : current_options.type48_later_text;
                if(version>3&&special_values){for(auto&v:value.ghidra_special_values){v=world_read_le<uint32_t>(data,position,active_data_size);position+=4;}value.has_ghidra_special_values=true;}
                if(version>8){value.ghidra_later_value=world_read_le<uint32_t>(data,position,active_data_size);position+=4;value.has_ghidra_later_value=true;}
                if(current_options.tile_version>22&&later_text){uint16_t n=world_read_le<uint16_t>(data,position,active_data_size);position+=2;value.ghidra_later_text=world_read_string(data,position,n,active_data_size);position+=n;value.has_ghidra_later_text=true;}
                tile.tile_type=value;break;
            }
            uint32_t face = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t hat = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t hair = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint16_t unknown_5 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            uint16_t unknown_6 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            Portrait value{};
            value.label = label;
            value.unknown_1 = unknown_1;
            value.unknown_2 = unknown_2;
            value.unknown_3 = unknown_3;
            value.unknown_4 = unknown_4;
            value.face = face;
            value.hat = hat;
            value.hair = hair;
            value.unknown_5 = unknown_5;
            value.unknown_6 = unknown_6;
            const bool special_values = current_options.type48_special_values_lookup
                ? current_options.type48_special_values_lookup(tile)
                : current_options.type48_special_values;
            const bool later_text = current_options.type48_later_text_lookup
                ? current_options.type48_later_text_lookup(tile)
                : current_options.type48_later_text;
            if (current_options.use_ghidra_extensions && version > 3 && special_values) {
                for (auto& v : value.ghidra_special_values) { v=world_read_le<uint32_t>(data,position,active_data_size); position+=4; }
                value.has_ghidra_special_values=true;
            }
            if (current_options.use_ghidra_extensions && version > 8) { value.ghidra_later_value=world_read_le<uint32_t>(data,position,active_data_size); position+=4; value.has_ghidra_later_value=true; }
            if (current_options.use_ghidra_extensions && current_options.tile_version > 22 && later_text) { uint16_t n=world_read_le<uint16_t>(data,position,active_data_size);position+=2;value.ghidra_later_text=world_read_string(data,position,n,active_data_size);position+=n;value.has_ghidra_later_text=true; }
            tile.tile_type = value;
            break;
        }

        case 49: { // TileType::GuildWeatherMachine
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t gravity = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint8_t flags = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = GuildWeatherMachine{ unknown_1, gravity, flags };
            break;
        }

        case 50: { // TileType::FossilPrepStation
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = FossilPrepStation{ unknown_1 };
            break;
        }

        case 51: { // TileType::DnaExtractor
            DnaExtractor value{};
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                uint32_t count = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                world_require_count(data, position, count, sizeof(uint32_t), active_data_size);
                value.ghidra_values.reserve(count);
                for (uint32_t i = 0; i < count; ++i) {
                    value.ghidra_values.push_back(world_read_le<uint32_t>(data, position, active_data_size));
                    position += sizeof(uint32_t);
                }
                value.has_ghidra_data = true;
            }
            tile.tile_type = value;
            break;
        }
        case 52: { // TileType::Howler
            Howler value{};
            if (current_options.use_ghidra_extensions) {
                value.ghidra_value1 = world_read_u8(data, position++, active_data_size);
                value.ghidra_value2 = world_read_u8(data, position++, active_data_size);
                value.ghidra_value3 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.has_ghidra_data = true;
            }
            tile.tile_type = value;
            break;
        }
        case 53: {
            // TileType::ChemsynthTank
            uint32_t current_chem = 0;
            uint32_t target_chem = 0;
            if (!current_options.use_ghidra_extensions || current_options.param6_bit0) {
                current_chem = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                target_chem = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
            }
            tile.tile_type = ChemsynthTank{ current_chem, target_chem };
            break;
        }
        case 54: {
            // TileType::StorageBlock
            if (current_options.use_ghidra_extensions) {
                StorageBlock value{};
                uint16_t len = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text = world_read_string(data, position, len, active_data_size); position += len;
                value.has_ghidra_layout = true;
                tile.tile_type = value;
                break;
            }
            uint16_t data_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::vector<StorageBlockItemInfo> items;
            world_require(data, position, data_len, active_data_size);
            for (int i = 0; i < data_len / 13; i++) {
                world_skip(data, position, 3, active_data_size);
                uint32_t id = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                world_skip(data, position, 2, active_data_size);
                uint32_t amount = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                items.push_back({ id, amount });
            }
            StorageBlock value{};
            value.items = std::move(items);
            tile.tile_type = value;
            break;
        }
        case 55: {
            // TileType::CookingOven
            uint32_t temperature_level = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t ingredient_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            if (current_options.use_ghidra_extensions) {
                CookingOven value{};
                value.temperature_level = temperature_level;
                value.ghidra_values.reserve(ingredient_count);
                world_require_count(data, position, ingredient_count, 4, active_data_size);
                for (uint32_t i=0;i<ingredient_count;++i) { value.ghidra_values.push_back(world_read_le<uint32_t>(data,position,active_data_size)); position+=4; }
                value.unknown_1 = world_read_le<uint32_t>(data,position,active_data_size); position+=4;
                if (version > 13) { value.ghidra_optional_value=world_read_le<uint64_t>(data,position,active_data_size); position+=8; value.has_ghidra_optional_value=true; }
                value.has_ghidra_layout=true;
                tile.tile_type=value;
                break;
            }
            std::vector<CookingOvenIngredientInfo> ingredients;
            world_require_count(data, position, ingredient_count, 8, active_data_size);
            for (uint32_t i = 0; i < ingredient_count; i++) {
                uint32_t item_id = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                uint32_t time_added = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                ingredients.push_back({ item_id, time_added });
            }
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_3 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            CookingOven value{};
            value.temperature_level = temperature_level;
            value.ingredients = std::move(ingredients);
            value.unknown_1 = unknown_1;
            value.unknown_2 = unknown_2;
            value.unknown_3 = unknown_3;
            tile.tile_type = value;
            break;
        }
        case 56: {
            // TileType::AudioRack
            uint16_t note_len = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            std::string note = world_read_string(data, position, note_len, active_data_size);
            position += note_len;
            uint32_t volume = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = AudioRack{ note, volume };
            break;
        }
        case 57: {
            // TileType::GeigerCharger
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = GeigerCharger{ unknown_1 };
            break;
        }
        case 58: {
            // TileType::AdventureBegins
            AdventureBegins value{};
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                value.ghidra_flag = world_read_u8(data, position, active_data_size);
                position += sizeof(uint8_t);
                value.ghidra_value = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                uint16_t len = world_read_le<uint16_t>(data, position, active_data_size);
                position += sizeof(uint16_t);
                value.ghidra_text = world_read_string(data, position, len, active_data_size);
                position += len;
                value.has_ghidra_data = true;
            }
            tile.tile_type = value;
            break;
        }
        case 59: {
            // TileType::TombRobber
            TombRobber value{};
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                uint16_t len1 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text1 = world_read_string(data, position, len1, active_data_size); position += len1;
                uint16_t len2 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text2 = world_read_string(data, position, len2, active_data_size); position += len2;
                value.ghidra_flag = world_read_u8(data, position, active_data_size);
                position += sizeof(uint8_t);
                value.has_ghidra_data = true;
            }
            tile.tile_type = value;
            break;
        }
        case 60: {
            // TileType::BalloonOMatic
            uint32_t total_rarity = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint8_t team_type = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = BalloonOMatic{ total_rarity, team_type };
            break;
        }
        case 61: {
            if (current_options.use_ghidra_extensions) {
                TrainingPort value{};
                for (auto& record : value.ghidra_records) {
                    for (auto& field : record.values) { field = world_read_le<uint32_t>(data, position, active_data_size); position += 4; }
                    record.count = world_read_le<uint32_t>(data, position, active_data_size); position += 4;
                    world_require_count(data, position, record.count, 8, active_data_size);
                    for (uint32_t i=0;i<record.count;++i) { std::array<uint32_t,2> pair{}; pair[0]=world_read_le<uint32_t>(data,position,active_data_size);position+=4;pair[1]=world_read_le<uint32_t>(data,position,active_data_size);position+=4;record.pairs.push_back(pair); }
                }
                value.has_ghidra_records = true; tile.tile_type=value; break;
            }
            // TileType::TrainingPort
            uint32_t fish_lb = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint16_t fish_status = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            uint32_t fish_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t fish_total_exp = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t fish_level = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = TrainingPort{ fish_lb, fish_status, fish_id, fish_total_exp, fish_level, unknown_2 };
            break;
        }
        case 62: {
            // TileType::ItemSucker
            uint32_t item_id_to_suck = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t item_amount = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            ItemSucker value{ item_id_to_suck, item_amount, 0, 0 };
            if (current_options.use_ghidra_extensions) {
                value.ghidra_flag1=world_read_u8(data,position++,active_data_size); value.ghidra_flag2=world_read_u8(data,position++,active_data_size); value.has_ghidra_layout=true;
                if (current_options.param6_bit0) { value.ghidra_tail=world_read_le<uint32_t>(data,position,active_data_size);position+=4; }
            } else { value.flags=world_read_le<uint16_t>(data,position,active_data_size);position+=2;value.limit=world_read_le<uint32_t>(data,position,active_data_size);position+=4; }
            tile.tile_type = value;
            break;
        }
        case 63: {
            // TileType::CyBot
            if (current_options.use_ghidra_extensions) {
                uint32_t count=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                CyBot value{};world_require_count(data,position,count,19,active_data_size);
                for(uint32_t i=0;i<count;++i){CyBotCommandData command{};command.command_id=world_read_le<uint32_t>(data,position,active_data_size);position+=4;command.ghidra_flag=world_read_u8(data,position++,active_data_size);command.ghidra_value2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;command.ghidra_value3=world_read_le<uint32_t>(data,position,active_data_size);position+=4;for(auto&b:command.ghidra_unknown)b=world_read_u8(data,position++,active_data_size);uint16_t len=world_read_le<uint16_t>(data,position,active_data_size);position+=2;command.ghidra_text=world_read_string(data,position,len,active_data_size);position+=len;command.has_ghidra_layout=true;value.ghidra_commands.push_back(command);}
                value.ghidra_value1=world_read_le<uint32_t>(data,position,active_data_size);position+=4;value.ghidra_value2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;value.has_ghidra_layout=true;tile.tile_type=value;break;
            }
            uint32_t sync_timer = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t activated = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t command_data_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            std::vector<CyBotCommandData> command_datas;
            world_require_count(data, position, command_data_count, 15, active_data_size);
            CyBot value{};
            value.sync_timer = sync_timer;
            value.activated = activated;
            value.command_datas = command_datas;
            if (current_options.use_ghidra_extensions) {
                for (uint32_t i=0;i<command_data_count;++i) {
                    CyBotCommandData command{};
                    command.command_id=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                    command.ghidra_flag=world_read_u8(data,position++,active_data_size);
                    command.ghidra_value2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                    command.ghidra_value3=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                    for(auto& byte:command.ghidra_unknown)byte=world_read_u8(data,position++,active_data_size);
                    uint16_t len=world_read_le<uint16_t>(data,position,active_data_size);position+=2;
                    command.ghidra_text=world_read_string(data,position,len,active_data_size);position+=len;command.has_ghidra_layout=true;
                    value.ghidra_commands.push_back(command);
                }
                value.ghidra_value1=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                value.ghidra_value2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                value.has_ghidra_layout=true; tile.tile_type=value; break;
            }
            for (uint32_t i = 0; i < command_data_count; i++) {
                uint32_t command_id = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                uint32_t is_command_used = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                world_skip(data, position, 7, active_data_size);
                CyBotCommandData command{};
                command.command_id = command_id;
                command.is_command_used = is_command_used;
                command_datas.push_back(command);
            }
            value.command_datas = std::move(command_datas);
            tile.tile_type = value;
            break;
        }
        case 65: {
            // TileType::GuildItem
            if (!current_options.use_ghidra_extensions) world_skip(data, position, 17, active_data_size); // Rust behavior; Ghidra switch has no payload arm.
            tile.tile_type = GuildItem{};
            break;
        }

        case 66: { // TileType::Growscan
            uint8_t unknown_1 = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = Growscan{ unknown_1 };
            break;
        }
        case 67: {
            if (current_options.use_ghidra_extensions) {
                ContainmentFieldPowerNode value{};
                value.ghost_jar_count=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                value.ghidra_value2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                uint32_t count=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                world_require_count(data,position,count,4,active_data_size);
                for(uint32_t i=0;i<count;++i){value.ghidra_values.push_back(world_read_le<uint32_t>(data,position,active_data_size));position+=4;}
                value.has_ghidra_value2=true;value.has_ghidra_layout=true;tile.tile_type=value;break;
            }
            // TileType::ContainmentFieldPowerNode
            uint32_t ghost_jar_count = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_1_size = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            std::vector<uint32_t> unknown_1;
            for (uint32_t i = 0; i < unknown_1_size; i++) {
                uint32_t value = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                unknown_1.push_back(value);
            }
            ContainmentFieldPowerNode value{};
            value.ghost_jar_count = ghost_jar_count;
            value.unknown_1 = std::move(unknown_1);
            tile.tile_type = value;
            break;
        }
        case 68: {
            // TileType::SpiritBoard
            if (current_options.use_ghidra_extensions) {
                SpiritBoard value{};
                value.unknown_1=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                uint16_t n1=world_read_le<uint16_t>(data,position,active_data_size);position+=2;value.ghidra_text1=world_read_string(data,position,n1,active_data_size);position+=n1;
                uint16_t n2=world_read_le<uint16_t>(data,position,active_data_size);position+=2;value.ghidra_text2=world_read_string(data,position,n2,active_data_size);position+=n2;
                uint32_t count=world_read_le<uint32_t>(data,position,active_data_size);position+=4;world_require_count(data,position,count,4,active_data_size);
                for(uint32_t i=0;i<count;++i){value.ghidra_values.push_back(world_read_le<uint32_t>(data,position,active_data_size));position+=4;}
                value.has_ghidra_layout=true;tile.tile_type=value;break;
            }
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t unknown_3 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            SpiritBoard value{};
            value.unknown_1 = unknown_1;
            value.unknown_2 = unknown_2;
            value.unknown_3 = unknown_3;
            tile.tile_type = value;
            break;
        }
        case 72: {
            // TileType::StormyCloud
            uint32_t sting_duration = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t is_solid = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t non_solid_duration = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = StormyCloud{ sting_duration, is_solid, non_solid_duration };
            break;
        }
        case 73: {
            // TileType::TemporaryPlatform
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            tile.tile_type = TemporaryPlatform{ unknown_1 };
            break;
        }
        case 74: {
            SafeVault value{};
            if (current_options.use_ghidra_extensions && !current_options.param6_bit0) {
                uint16_t len1 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text1 = world_read_string(data, position, len1, active_data_size); position += len1;
                uint16_t len2 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text2 = world_read_string(data, position, len2, active_data_size); position += len2;
                uint16_t len3 = world_read_le<uint16_t>(data, position, active_data_size); position += 2;
                value.ghidra_text3 = world_read_string(data, position, len3, active_data_size); position += len3;
                value.has_ghidra_data = true;
            }
            tile.tile_type = value;
            break;
        }
        case 75: {
            // TileType::AngelicCountingCloud
            uint32_t is_raffling = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            if (current_options.use_ghidra_extensions) {
                AngelicCountingCloud value{}; value.is_raffling=is_raffling;
                uint16_t n=world_read_le<uint16_t>(data,position,active_data_size);position+=2;
                value.ghidra_text=world_read_string(data,position,n,active_data_size);position+=n;
                value.has_ghidra_layout=true;tile.tile_type=value;break;
            }
            uint16_t unknown_1 = world_read_le<uint16_t>(data, position, active_data_size);
            position += sizeof(uint16_t);
            uint8_t ascii_code = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            AngelicCountingCloud value{};
            value.is_raffling = is_raffling;
            value.unknown_1 = unknown_1;
            value.ascii_code = ascii_code;
            tile.tile_type = value;
            break;
        }
        case 77: {
            // TileType::InfinityWeatherMachine
            uint32_t interval_minutes = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t weather_machine_list_size = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            std::vector<uint32_t> weather_machine_list;
            world_require_count(data, position, weather_machine_list_size, sizeof(uint32_t), active_data_size);
            for (uint32_t i = 0; i < weather_machine_list_size; i++) {
                uint32_t weather_machine = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                weather_machine_list.push_back(weather_machine);
            }
            tile.tile_type = InfinityWeatherMachine{ interval_minutes, weather_machine_list };
            break;
        }
        case 79: {
            // TileType::PineappleGuzzler
            PineappleGuzzler value{};
            if (current_options.use_ghidra_extensions) {
                value.ghidra_value = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.has_ghidra_value = true;
            }
            tile.tile_type = value;
            break;
        }
        case 80: {
            // TileType::KrakenGalaticBlock
            if (current_options.use_ghidra_extensions) {
                KrakenGalaticBlock value{};
                for(auto& field:value.ghidra_values){field=world_read_le<uint32_t>(data,position,active_data_size);position+=4;}
                value.has_ghidra_layout=true;tile.tile_type=value;break;
            }
            uint8_t pattern_index = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            uint32_t unknown_1 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint8_t r = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            uint8_t g = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            uint8_t b = world_read_u8(data, position, active_data_size);
            position += sizeof(uint8_t);
            tile.tile_type = KrakenGalaticBlock{ pattern_index, unknown_1, r, g, b };
            break;
        }
        case 81: {
            // TileType::FriendsEntrance
            uint32_t owner_user_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            uint32_t packed=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
            FriendsEntrance value{owner_user_id,static_cast<uint16_t>(packed),static_cast<uint16_t>(packed>>16)};
            value.ghidra_value2=packed;value.has_ghidra_layout=current_options.use_ghidra_extensions;
            tile.tile_type = value;
            break;
        }
        case 22: { // Ghidra arm only resets internal state and consumes no payload.
            tile.tile_type = UnknownType22{};
            break;
        }
        case 29: { // Ghidra arm has no per-type payload.
            tile.tile_type = UnknownType29{};
            break;
        }
        case 64: {
            if (current_options.use_ghidra_extensions) {
                UnknownType64 value;
                uint16_t len = world_read_le<uint16_t>(data, position, active_data_size);
                position += sizeof(uint16_t);
                value.text = world_read_string(data, position, len, active_data_size);
                position += len;
                tile.tile_type = value;
            } else {
                tile.tile_type = Basic{};
            }
            break;
        }
        case 69: {
            TesseractManipulator value{};
            value.gems = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            value.unknown_2 = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            value.item_id = world_read_le<uint32_t>(data, position, active_data_size);
            position += sizeof(uint32_t);
            if (current_options.use_ghidra_extensions) {
                if (current_options.tile_version > 7) {
                    value.unknown_4 = world_read_le<uint32_t>(data, position, active_data_size);
                    position += sizeof(uint32_t);
                    value.has_fourth_value = true;
                }
            } else {
                // gtworld-r consumes four u32 values for this type.
                value.unknown_4 = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                value.has_fourth_value = true;
            }
            tile.tile_type = value;
            break;
        }
        case 70: {
            if (current_options.use_ghidra_extensions) {
                UnknownType70 value{};
                for (int i = 0; i < 3; ++i) {
                    uint32_t field = world_read_le<uint32_t>(data, position, active_data_size);
                    position += sizeof(uint32_t);
                    if (i == 0) value.value1 = field; else if (i == 1) value.value2 = field; else value.value3 = field;
                }
                if (current_options.tile_version > 7) {
                    value.value4 = world_read_le<uint32_t>(data, position, active_data_size);
                    position += sizeof(uint32_t);
                    value.has_value4 = true;
                }
                tile.tile_type = value;
            } else {
                tile.tile_type = Basic{};
            }
            break;
        }
        case 78: {
            if (current_options.use_ghidra_extensions) {
                UnknownType78 value;
                value.value = world_read_le<uint32_t>(data, position, active_data_size);
                position += sizeof(uint32_t);
                tile.tile_type = value;
            } else {
                tile.tile_type = Basic{};
            }
            break;
        }
        case 71: {
            if (current_options.use_ghidra_extensions) {
                UnknownType71 value{};
                value.value1=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                value.value2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                value.value3=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                if(current_options.tile_version>7){value.version_value=world_read_le<uint32_t>(data,position,active_data_size);position+=4;value.has_version=true;}
                const bool nested_object = current_options.type71_nested_object_lookup
                    ? current_options.type71_nested_object_lookup(tile)
                    : current_options.type71_nested_object;
                if(nested_object){for(auto&v:value.nested_values){v=world_read_le<uint32_t>(data,position,active_data_size);position+=4;}for(auto&v:value.nested_flags)v=world_read_u8(data,position++,active_data_size);value.has_nested=true;}
                value.tail1=world_read_le<uint32_t>(data,position,active_data_size);position+=4;value.tail2=world_read_le<uint32_t>(data,position,active_data_size);position+=4;
                tile.tile_type=value;
            } else tile.tile_type=Basic{};
            break;
        }
        case 76: {
            if (current_options.use_ghidra_extensions) {
                UnknownType76 value{};
                for(auto&record:value.records){for(auto&v:record.values){v=world_read_le<uint32_t>(data,position,active_data_size);position+=4;}record.count=world_read_le<uint32_t>(data,position,active_data_size);position+=4;world_require_count(data,position,record.count,8,active_data_size);for(uint32_t i=0;i<record.count;++i){std::array<uint32_t,2> pair{};pair[0]=world_read_le<uint32_t>(data,position,active_data_size);position+=4;pair[1]=world_read_le<uint32_t>(data,position,active_data_size);position+=4;record.pairs.push_back(pair);}}
                tile.tile_type=value;
            } else tile.tile_type=Basic{};
            break;
        }
        default: {
            tile.tile_type = Basic{};
            break;
        }
        }
}

