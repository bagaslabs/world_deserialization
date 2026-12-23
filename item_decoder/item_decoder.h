#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct ItemFlag {
    bool flippable = false;
    bool editable = false;
    bool seedless = false;
    bool permanent = false;
    bool dropless = false;
    bool no_self = false;
    bool no_shadow = false;
    bool world_locked = false;
    bool beta = false;
    bool auto_pickup = false;
    bool mod_flag = false;
    bool random_grow = false;
    bool is_public = false;
    bool foreground = false;
    bool holiday = false;
    bool untradeable = false;

    static ItemFlag from_bits(std::uint16_t bits);
};

struct Item {
    std::uint32_t id = 0;
    ItemFlag flags;
    std::uint8_t action_type = 0;
    std::uint8_t material = 0;
    std::string name;
    std::string texture_file_name;
    std::uint32_t texture_hash = 0;
    std::uint32_t cooking_ingredient = 0;
    std::uint8_t visual_effect = 0;
    std::uint8_t texture_x = 0;
    std::uint8_t texture_y = 0;
    std::uint8_t render_type = 0;
    std::uint8_t is_stripey_wallpaper = 0;
    std::uint8_t collision_type = 0;
    std::uint8_t block_health = 0;
    std::uint32_t drop_chance = 0;
    std::uint8_t clothing_type = 0;
    std::uint16_t rarity = 0;
    std::uint8_t max_item = 0;
    std::string file_name;
    std::uint32_t file_hash = 0;
    std::uint32_t audio_volume = 0;
    std::string pet_name;
    std::string pet_prefix;
    std::string pet_suffix;
    std::string pet_ability;
    std::uint8_t seed_base_sprite = 0;
    std::uint8_t seed_overlay_sprite = 0;
    std::uint8_t tree_base_sprite = 0;
    std::uint8_t tree_overlay_sprite = 0;
    std::uint32_t base_color = 0;
    std::uint32_t overlay_color = 0;
    std::uint32_t ingredient = 0;
    std::uint32_t grow_time = 0;
    std::uint16_t is_rayman = 0;
    std::string extra_options;
    std::string texture_path_2;
    std::string extra_option2;
    std::string punch_option;
    std::string description;
    std::string hit_sound_fx;
    std::uint32_t hit_sound_fx_hash = 0;
    std::string unknown_v27;
};

std::vector<Item> load_from_file(const std::string& path);
std::vector<Item> load_from_memory(const std::vector<std::uint8_t>& data);
