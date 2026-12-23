#include "item_decoder.h"

#include <fstream>
#include <iterator>
#include <utility>
#include <stdexcept>

namespace {

constexpr char SECRET[] = "PBG892FXX982ABC*";

class Reader {
public:
    explicit Reader(const std::vector<std::uint8_t>& bytes) : bytes_(bytes) {}

    std::uint8_t u8() {
        require(1);
        return bytes_[position_++];
    }

    std::uint16_t u16() {
        const std::uint16_t a = u8();
        const std::uint16_t b = u8();
        return static_cast<std::uint16_t>(a | (b << 8));
    }

    std::uint32_t u32() {
        const std::uint32_t a = u16();
        const std::uint32_t b = u16();
        return a | (b << 16);
    }

    void skip(std::size_t count) {
        require(count);
        position_ += count;
    }

    std::string read_str() {
        const std::uint16_t length = u16();
        std::string result;
        result.reserve(static_cast<std::size_t>(length) * 2);
        for (std::uint32_t i = 0; i < length; ++i) {
            append_utf8(result, u8());
        }
        return result;
    }

    std::string read_item_name(std::uint32_t item_id) {
        const std::uint16_t length = u16();
        std::string result;
        result.reserve(static_cast<std::size_t>(length) * 2);
        constexpr std::size_t secret_length = sizeof(SECRET) - 1;
        for (std::uint32_t i = 0; i < length; ++i) {
            const std::size_t secret_pos = (static_cast<std::uint64_t>(i) + item_id) % secret_length;
            append_utf8(result, static_cast<std::uint8_t>(u8() ^ static_cast<std::uint8_t>(SECRET[secret_pos])));
        }
        return result;
    }

private:
    static void append_utf8(std::string& out, std::uint8_t codepoint) {
        if (codepoint < 0x80) {
            out.push_back(static_cast<char>(codepoint));
        } else {
            out.push_back(static_cast<char>(0xC0 | (codepoint >> 6)));
            out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
        }
    }

    void require(std::size_t count) const {
        if (count > bytes_.size() - position_) {
            throw std::ios_base::failure("unexpected end of items.dat");
        }
    }

    const std::vector<std::uint8_t>& bytes_;
    std::size_t position_ = 0;
};

Item read_item(Reader& reader, std::uint16_t version) {
    Item item;
    item.id = reader.u32();
    item.flags = ItemFlag::from_bits(reader.u16());
    item.action_type = reader.u8();
    item.material = reader.u8();
    item.name = reader.read_item_name(item.id);
    item.texture_file_name = reader.read_str();
    item.texture_hash = reader.u32();
    item.visual_effect = reader.u8();
    item.cooking_ingredient = reader.u32();
    item.texture_x = reader.u8();
    item.texture_y = reader.u8();
    item.render_type = reader.u8();
    item.is_stripey_wallpaper = reader.u8();
    item.collision_type = reader.u8();
    item.block_health = reader.u8();
    item.drop_chance = reader.u32();
    item.clothing_type = reader.u8();
    item.rarity = reader.u16();
    item.max_item = reader.u8();
    item.file_name = reader.read_str();
    item.file_hash = reader.u32();
    item.audio_volume = reader.u32();
    item.pet_name = reader.read_str();
    item.pet_prefix = reader.read_str();
    item.pet_suffix = reader.read_str();
    item.pet_ability = reader.read_str();
    item.seed_base_sprite = reader.u8();
    item.seed_overlay_sprite = reader.u8();
    item.tree_base_sprite = reader.u8();
    item.tree_overlay_sprite = reader.u8();
    item.base_color = reader.u32();
    item.overlay_color = reader.u32();
    item.ingredient = reader.u32();
    item.grow_time = reader.u32();

    reader.u16();
    item.is_rayman = reader.u16();
    item.extra_options = reader.read_str();
    item.texture_path_2 = reader.read_str();
    item.extra_option2 = reader.read_str();
    reader.skip(80);

    if (version >= 11) item.punch_option = reader.read_str();
    if (version >= 12) reader.skip(13);
    if (version >= 13) reader.skip(4);
    if (version >= 14) reader.skip(4);
    if (version >= 15) {
        reader.skip(25);
        (void)reader.read_str();
    }
    if (version >= 16) (void)reader.read_str();
    if (version >= 17) reader.skip(4);
    if (version >= 18) reader.skip(4);
    if (version >= 19) reader.skip(9);
    if (version >= 21) reader.skip(2);
    if (version >= 22) item.description = reader.read_str();
    if (version >= 23) reader.skip(4);
    if (version >= 24) reader.skip(1);
    if (version >= 25) {
        item.hit_sound_fx = reader.read_str();
        item.hit_sound_fx_hash = reader.u32();
    }
    if (version >= 26) reader.skip(1);
    if (version >= 27) item.unknown_v27 = reader.read_str();
    return item;
}

} // namespace

ItemFlag ItemFlag::from_bits(std::uint16_t bits) {
    ItemFlag flag;
    flag.flippable = (bits & 0x0001) != 0;
    flag.editable = (bits & 0x0002) != 0;
    flag.seedless = (bits & 0x0004) != 0;
    flag.permanent = (bits & 0x0008) != 0;
    flag.dropless = (bits & 0x0010) != 0;
    flag.no_self = (bits & 0x0020) != 0;
    flag.no_shadow = (bits & 0x0040) != 0;
    flag.world_locked = (bits & 0x0080) != 0;
    flag.beta = (bits & 0x0100) != 0;
    flag.auto_pickup = (bits & 0x0200) != 0;
    flag.mod_flag = (bits & 0x0400) != 0;
    flag.random_grow = (bits & 0x0800) != 0;
    flag.is_public = (bits & 0x1000) != 0;
    flag.foreground = (bits & 0x2000) != 0;
    flag.holiday = (bits & 0x4000) != 0;
    flag.untradeable = (bits & 0x8000) != 0;
    return flag;
}

std::vector<Item> load_from_memory(const std::vector<std::uint8_t>& data) {
    Reader reader(data);
    const std::uint16_t version = reader.u16();
    const std::uint32_t item_count = reader.u32();
    std::vector<Item> items;
    for (std::uint32_t i = 0; i < item_count; ++i) {
        Item item = read_item(reader, version);
        if (item.id != static_cast<std::uint32_t>(items.size())) {
            throw std::runtime_error(
                "Item ID mismatch: expected " + std::to_string(items.size()) +
                ", got " + std::to_string(item.id) +
                " (items.dat version " + std::to_string(version) + ")");
        }
        items.push_back(std::move(item));
    }
    return items;
}

std::vector<Item> load_from_file(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::ios_base::failure("failed to open items.dat: " + path);
    std::vector<std::uint8_t> data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (file.bad()) throw std::ios_base::failure("failed to read items.dat: " + path);
    return load_from_memory(data);
}
