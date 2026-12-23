#include "world.h"
#include "item_decoder/item_decoder.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static std::string json_escape(const std::string& value) {
    std::ostringstream out;
    for (unsigned char ch : value) {
        switch (ch) {
        case '"': out << "\\\""; break;
        case '\\': out << "\\\\"; break;
        case '\b': out << "\\b"; break;
        case '\f': out << "\\f"; break;
        case '\n': out << "\\n"; break;
        case '\r': out << "\\r"; break;
        case '\t': out << "\\t"; break;
        default:
            if (ch < 0x20) {
                const char hex[] = "0123456789abcdef";
                out << "\\u00" << hex[ch >> 4] << hex[ch & 0x0f];
            } else {
                out << static_cast<char>(ch);
            }
        }
    }
    return out.str();
}

static void write_hex(std::ostream& out, const std::vector<uint8_t>& bytes) {
    static constexpr char digits[] = "0123456789abcdef";
    for (uint8_t byte : bytes) {
        out << digits[byte >> 4] << digits[byte & 0x0f];
    }
}

static void write_world_json(const World& world, const std::string& path, const std::string& mode) {
    std::ofstream out(path, std::ios::binary);
    if (!out) throw std::runtime_error("cannot create JSON output: " + path);

    out << std::setprecision(9);
    out << "{\n  \"world\": {\n"
        << "    \"name\": \"" << json_escape(world.name) << "\",\n"
        << "    \"parser_mode\": \"" << json_escape(mode) << "\",\n"
        << "    \"version\": " << world.version << ",\n"
        << "    \"flags\": " << world.flags << ",\n"
        << "    \"width\": " << world.width << ",\n"
        << "    \"height\": " << world.height << ",\n"
        << "    \"tile_count\": " << world.tile_count << ",\n"
        << "    \"base_weather\": " << world.base_weather << ",\n"
        << "    \"current_weather\": " << world.current_weather << "\n"
        << "  },\n  \"tiles\": [\n";

    for (size_t i = 0; i < world.tiles.size(); ++i) {
        const Tile& tile = world.tiles[i];
        out << "    {\n"
            << "      \"index\": " << i << ",\n"
            << "      \"x\": " << tile.x << ",\n"
            << "      \"y\": " << tile.y << ",\n"
            << "      \"foreground_item_id\": " << tile.foreground_item_id << ",\n"
            << "      \"background_item_id\": " << tile.background_item_id << ",\n"
            << "      \"parent_block_index\": " << tile.parent_block_index << ",\n"
            << "      \"flags_number\": " << tile.flags_number << ",\n"
            << "      \"extra_type\": " << static_cast<unsigned>(tile.extra_type) << ",\n"
            << "      \"extra_type_name\": \"" << json_escape(TileTypeToString(tile.tile_type)) << "\",\n"
            << "      \"extra_payload_hex\": \"";
        write_hex(out, tile.extra_data_raw);
        out << "\",\n      \"common_tail_hex\": \"";
        write_hex(out, tile.ghidra_common_tail);
        out << "\",\n      \"cbor_hex\": \"";
        write_hex(out, tile.cbor_data);
        out << "\"\n    }" << (i + 1 == world.tiles.size() ? "\n" : ",\n");
    }

    out << "  ],\n  \"dropped_items\": [\n";
    for (size_t i = 0; i < world.dropped.items.size(); ++i) {
        const DroppedItem& item = world.dropped.items[i];
        out << "    {\"id\": " << item.id
            << ", \"x\": " << item.x
            << ", \"y\": " << item.y
            << ", \"count\": " << static_cast<unsigned>(item.count)
            << ", \"flags\": " << static_cast<unsigned>(item.flags)
            << ", \"uid\": " << item.uid << "}"
            << (i + 1 == world.dropped.items.size() ? "\n" : ",\n");
    }
    out << "  ],\n  \"dropped_items_count\": " << world.dropped.items_count
        << ",\n  \"last_dropped_item_uid\": " << world.dropped.last_dropped_item_uid << "\n}\n";
    if (!out) throw std::runtime_error("failed while writing JSON output: " + path);
}

int main(int argc, char** argv) {
    if (argc != 8) {
        std::cerr << "Usage: example <world.dat> <items.dat|-> <mode:ghidra|rust> <param6-bit0:0|1> <param8-version> <decode-common-tail:0|1> <output.json>\n";
        return 2;
    }

    try {
        std::ifstream file(argv[1], std::ios::binary | std::ios::ate);
        if (!file) throw std::runtime_error("cannot open world file");
        const std::streamsize length = file.tellg();
        if (length < 0) throw std::runtime_error("cannot determine world file size");
        file.seekg(0, std::ios::beg);

        std::vector<uint8_t> bytes(static_cast<size_t>(length));
        if (!bytes.empty() && !file.read(reinterpret_cast<char*>(bytes.data()), length)) {
            throw std::runtime_error("failed while reading world file");
        }

        const std::string mode = argv[3];
        if (mode != "ghidra" && mode != "rust") {
            throw std::runtime_error("mode must be ghidra or rust");
        }
        World::ParseOptions options;
        options.use_ghidra_extensions = mode == "ghidra";
        const std::string param6 = argv[4];
        if (param6 != "0" && param6 != "1") {
            throw std::runtime_error("param6-bit0 must be 0 or 1");
        }
        options.param6_bit0 = param6 == "1";
        const unsigned long param8_version = std::stoul(argv[5]);
        if (param8_version > UINT32_MAX) throw std::runtime_error("param8-version is too large");
        options.tile_version = static_cast<uint32_t>(param8_version);
        const std::string common_tail = argv[6];
        if (common_tail != "0" && common_tail != "1") {
            throw std::runtime_error("decode-common-tail must be 0 or 1");
        }
        options.decode_ghidra_common_tail = mode == "ghidra" && common_tail == "1";
        std::vector<Item> items;
        if (options.decode_ghidra_common_tail) {
            items = load_from_file(argv[2]);
            options.item_flags_lookup = [&items](uint16_t item_id) -> uint8_t {
                if (item_id >= items.size() || items[item_id].id != item_id) {
                    throw std::runtime_error("items.dat has no foreground item " +
                                             std::to_string(item_id));
                }
                // The native ItemInfo + 0x65 mapping is not established yet.
                // Do not enable this path for authoritative output based on this
                // provisional editable-bit mapping alone.
                return items[item_id].flags.editable ? 0x02 : 0x00;
            };
        }
        if (mode == "ghidra") {
            // These selectors depend on caller-side state, not only world.dat.
            options.type31_nested_available_lookup = [](const Tile&) { return false; };
            options.type48_special_values_lookup = [](const Tile&) { return false; };
            options.type48_later_text_lookup = [](const Tile&) { return false; };
            options.type71_nested_object_lookup = [](const Tile&) { return false; };
            options.common_tail_star_selector_lookup = [](const Tile&) { return false; };
        }

        World world;
        world.parse(bytes.data(), bytes.size(), options);
        if (world.parseStatus != "success") {
            std::cerr << "World parse failed: " << world.parseError << '\n';
            return 1;
        }
        write_world_json(world, argv[7], mode);
        std::cout << "Decoded " << world.tiles.size() << " tiles from " << world.name
                  << " into " << argv[7] << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
