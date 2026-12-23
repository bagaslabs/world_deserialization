#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <string>
#include <variant>
#include <vector>
#include <chrono>
#include <cstring> // Untuk std::memcpy
#include <functional>
#include <unordered_map>
#include <type_traits>
#include <limits>
#include <utility>

using namespace std;
using namespace chrono;

struct TileFlags {
    bool has_extra_data;
    bool has_parent;
    bool was_spliced;
    bool will_spawn_seeds_too;
    bool is_seedling;
    bool flipped_x;
    bool is_on;
    bool is_open_to_public;
    bool bg_is_on;
    bool fg_alt_mode;
    bool is_wet;
    bool glued;
    bool on_fire;
    bool painted_red;
    bool painted_green;
    bool painted_blue;

    static TileFlags from_u16(uint16_t value) {
        return TileFlags{
            static_cast<bool>(value & 0x01),
            static_cast<bool>(value & 0x02),
            static_cast<bool>(value & 0x04),
            static_cast<bool>(value & 0x08),
            static_cast<bool>(value & 0x10),
            static_cast<bool>(value & 0x20),
            static_cast<bool>(value & 0x40),
            static_cast<bool>(value & 0x80),
            static_cast<bool>(value & 0x100),
            static_cast<bool>(value & 0x200),
            static_cast<bool>(value & 0x400),
            static_cast<bool>(value & 0x800),
            static_cast<bool>(value & 0x1000),
            static_cast<bool>(value & 0x2000),
            static_cast<bool>(value & 0x4000),
            static_cast<bool>(value & 0x8000)
        };
    }

    uint16_t to_u16() const {
        uint16_t value = 0;
        if (has_extra_data) value |= 0x01;
        if (has_parent) value |= 0x02;
        if (was_spliced) value |= 0x04;
        if (will_spawn_seeds_too) value |= 0x08;
        if (is_seedling) value |= 0x10;
        if (flipped_x) value |= 0x20;
        if (is_on) value |= 0x40;
        if (is_open_to_public) value |= 0x80;
        if (bg_is_on) value |= 0x100;
        if (fg_alt_mode) value |= 0x200;
        if (is_wet) value |= 0x400;
        if (glued) value |= 0x800;
        if (on_fire) value |= 0x1000;
        if (painted_red) value |= 0x2000;
        if (painted_green) value |= 0x4000;
        if (painted_blue) value |= 0x8000;
        return value;
    }
};

struct Basic {
};

struct Door {
    string text;
    uint32_t owner_uid;
};

struct Sign {
    string text;
    string text2;
    string text3;
    uint8_t flags = 0;
};

struct Lock {
    uint8_t settings;
    uint32_t owner_uid;
    uint32_t access_count;
    vector<uint32_t> access_uids;
    uint8_t minimum_level;
    uint32_t unknown_version_value1 = 0;
    uint32_t unknown_version_value2 = 0;
    bool has_unknown_version_value1 = false;
    bool has_unknown_version_value2 = false;
};

struct Seed {
    uint32_t time_passed;
    uint8_t item_on_tree;
    uint16_t seedID;
    uint32_t grow_time = 0;
    bool has_grow_time = false;

    std::chrono::steady_clock::time_point elapsed = std::chrono::steady_clock::now();
    bool ready_to_harvest() const {
        auto elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - elapsed
        ).count();
        return has_grow_time && time_passed + elapsed_time >= grow_time;
    }
};

struct Mailbox {
    string unknown_1, unknown_2, unknown_3;
    uint8_t unknown_4;
};

struct Bulletin {
    string unknown_1, unknown_2, unknown_3;
    uint8_t unknown_4;
};

struct Dice {
    uint8_t symbol;
};

struct ChemicalSource {
    uint32_t time_passed;
    bool ready_to_harvest;
    duration<uint32_t> elapsed;
    uint32_t ghidra_item_value = 0;
    bool has_ghidra_item_value = false;
};

struct AchievementBlock {
    uint32_t unknown_1;
    uint8_t tile_type;
};

struct HearthMonitor {
    uint32_t unknown_1;
    string player_name;
};

struct DonationBox {
    string unknown_1, unknown_2, unknown_3;
    uint8_t unknown_4;
};

struct Mannequin {
    std::string text;
    uint8_t unknown_1;
    uint32_t clothing_1;
    uint16_t clothing_2;
    uint16_t clothing_3;
    uint16_t clothing_4;
    uint16_t clothing_5;
    uint16_t clothing_6;
    uint16_t clothing_7;
    uint16_t clothing_8;
    uint16_t clothing_9;
    uint16_t clothing_10;
    uint32_t special_value1 = 0;
    uint32_t special_value2 = 0;
    bool has_special_values = false;
};

struct BunnyEgg {
    uint32_t egg_placed;
};

struct GamePack {
    uint8_t team;
};

struct GameGenerator{};

struct XenoniteCrystal {
    uint8_t unknown_1;
    uint32_t unknown_2;
};

struct PhoneBooth {
    uint16_t clothing[9];
};

struct Crystal {
    string unknown_1;
    uint32_t ghidra_count = 0;
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_values = false;
};

struct CrimeInProgress {
    string unknown_1;
    uint32_t unknown_2;
    uint8_t unknown_3;
};

struct DisplayBlock {
    uint32_t item_id;
};

struct VendingMachine {
    uint32_t item_id;
    int32_t price;
    uint32_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_values = false;
};

struct GivingTree{
    uint8_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
    uint8_t unknown_3 = 0;
};

struct CountryFlag {
    string country;
    uint32_t ghidra_value = 0;
    bool has_ghidra_payload = false;
};

struct WeatherMachine {
    uint32_t settings;
};

struct DataBedrock { uint8_t initial_flag = 0; std::vector<uint8_t> tile_flags; std::vector<uint32_t> tile_values, world_values, world_tail; uint32_t tile_value4 = 0; bool has_tile_value4 = false; };
struct Spotlight{};

struct FishInfo {
    uint32_t fish_item_id;
    uint32_t lbs;
};

struct FishTankPort {
    uint8_t flags;
    vector<FishInfo> fishes;
    string ghidra_text;
    uint32_t ghidra_count = 0;
    uint32_t ghidra_value = 0;
    vector<uint32_t> ghidra_values;
    string ghidra_optional_text;
    bool has_ghidra_layout = false;
    bool has_ghidra_optional_text = false;
};

struct SolarCollector {
    std::array<uint8_t, 5> unknown_1;
    uint8_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_values = false;
};

struct Forge {
    uint32_t temperature;
};

struct SteamOrgan {
    uint8_t instrument_type;
    uint32_t note;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_value2 = false;
};

struct SilkWormColor {
    uint8_t a;
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

struct SilkWorm {
    uint8_t type_;
    string name;
    uint32_t age, unknown_1, unknown_2;
    uint8_t can_be_fed;
    uint32_t food_saturation;
    uint32_t water_saturation;
    SilkWormColor color;
    uint32_t sick_duration;
    uint8_t ghidra_unknown1 = 0;
    std::array<uint32_t, 4> ghidra_nested_values{};
    bool has_ghidra_nested_values = false;
    bool has_ghidra_layout = false;
};

struct SewingMachine {
    std::vector<uint32_t> bolt_id_list;
};

struct PaintingEasel {
    uint32_t item_id;
    string label;
};

struct PetBattleCage {
    string label;
    uint32_t base_pet, combined_pet_1, combined_pet_2;
};

struct PetTrainer {
    string name;
    uint32_t pet_total_count, unknown_1;
    vector<uint32_t> pets_id;
    string ghidra_optional_text;
    bool has_ghidra_optional_text = false;
};

struct SteamEngine {
    uint32_t temperature;
};

struct LockBot {
    uint32_t time_passed;
};

struct Shelf {
    uint32_t top_left_item_id, top_right_item_id, bottom_left_item_id, bottom_right_item_id;
};

struct VipEntrance {
    uint8_t unknown_1;
    uint32_t owner_uid;
    vector<uint32_t> access_uids;
};

struct FishWallMount {
    string label;
    uint32_t item_id;
    uint8_t lb;
};

struct Portrait {
    std::string label;
    uint32_t unknown_1;
    uint32_t unknown_2;
    uint32_t unknown_3;
    uint32_t unknown_4;
    uint32_t face;
    uint32_t hat;
    uint32_t hair;
    uint16_t unknown_5;
    uint16_t unknown_6;
    std::array<uint32_t,2> ghidra_special_values{};
    std::array<uint16_t,3> ghidra_item_values{};
    uint32_t ghidra_later_value = 0;
    std::string ghidra_later_text;
    bool has_ghidra_special_values=false, has_ghidra_later_value=false, has_ghidra_later_text=false;
};

struct FossilPrepStation {
    uint32_t unknown_1;
};

struct ChemsynthTank {
    uint32_t current_chem, target_chem;
};

struct StorageBlockItemInfo {
    uint32_t id;
    uint32_t amount;
};

struct StorageBlock {
    vector<StorageBlockItemInfo> items;
    string ghidra_text;
    bool has_ghidra_layout = false;
};

struct CookingOvenIngredientInfo {
    uint32_t item_id;
    uint32_t time_added;
};

struct CookingOven {
    uint32_t temperature_level;
    vector<CookingOvenIngredientInfo> ingredients;
    uint32_t unknown_1, unknown_2, unknown_3;
    std::vector<uint32_t> ghidra_values;
    uint64_t ghidra_optional_value = 0;
    bool has_ghidra_layout = false;
    bool has_ghidra_optional_value = false;
};

struct AudioRack {
    string note;
    uint32_t volume;
};

struct GeigerCharger {
    uint32_t unknown_1;
};

struct BalloonOMatic {
    uint32_t total_rarity;
    uint8_t team_type;
};

struct TrainingPort {
    uint32_t fish_lb;
    uint16_t fish_status;
    uint32_t fish_id, fish_total_exp, fish_level, unknown_2;
    struct Record { std::array<uint32_t,24> values{}; uint32_t count = 0; std::vector<std::array<uint32_t,2>> pairs; };
    std::array<Record,3> ghidra_records{};
    bool has_ghidra_records = false;
};

struct TesseractManipulator {
    uint32_t gems, unknown_2, item_id, unknown_4;
    bool has_fourth_value = false;
};

struct ItemSucker {
    uint32_t item_id_to_suck, item_amount;
    uint16_t flags;
    uint32_t limit;
    uint8_t ghidra_flag1 = 0, ghidra_flag2 = 0;
    uint32_t ghidra_tail = 0;
    bool has_ghidra_layout = false;
};

struct CyBotCommandData {
    uint32_t command_id;
    uint32_t is_command_used;
    uint8_t ghidra_flag=0;
    uint32_t ghidra_value2=0,ghidra_value3=0;
    std::array<uint8_t,4> ghidra_unknown{};
    std::string ghidra_text;
    bool has_ghidra_layout=false;
};

struct CyBot {
    uint32_t sync_timer, activated;
    vector<CyBotCommandData> command_datas;
    std::vector<uint32_t> ghidra_tail;
    bool has_ghidra_layout = false;
    std::vector<CyBotCommandData> ghidra_commands;
    uint32_t ghidra_value1=0,ghidra_value2=0;
};

struct InfinityWeatherMachine {
    uint32_t interval_minutes;
    vector<uint32_t> weather_machine_list;
};

struct KrakenGalaticBlock {
    uint8_t pattern_index;
    uint32_t unknown_1;
    uint8_t r, g, b;
    std::array<uint32_t,3> ghidra_values{};
    bool has_ghidra_layout=false;
};

struct FriendsEntrance {
    uint32_t owner_user_id;
    uint16_t unknown_1, unknown_2;
    uint32_t ghidra_value2=0;
    bool has_ghidra_layout=false;
};

struct LobsterTrap {
    uint32_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_values = false;
};
struct ChallangeTimer { std::string ghidra_text; uint32_t ghidra_value1 = 0, ghidra_value2 = 0, ghidra_value3 = 0, ghidra_value4 = 0; uint8_t ghidra_flag = 0; bool has_ghidra_data = false; };
struct DnaExtractor { std::vector<uint32_t> ghidra_values; bool has_ghidra_data = false; };
struct Howler { uint8_t ghidra_value1 = 0, ghidra_value2 = 0; uint32_t ghidra_value3 = 0; bool has_ghidra_data = false; };
struct AdventureBegins { uint8_t ghidra_flag = 0; uint32_t ghidra_value = 0; std::string ghidra_text; bool has_ghidra_data = false; };
struct TombRobber { std::string ghidra_text1, ghidra_text2; uint8_t ghidra_flag = 0; bool has_ghidra_data = false; };

struct SpiritStorageUnit {
    uint32_t ghost_jar_count;
};

struct GuildWeatherMachine {
    uint32_t unknown_1;
    uint32_t gravity;
    uint8_t flags;
};

struct GuildItem {};

struct Growscan {
    uint8_t unknown_1;
};

struct ContainmentFieldPowerNode{
    uint32_t ghost_jar_count;
    vector<uint32_t> unknown_1;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_value2 = false;
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_layout=false;
};

struct SpiritBoard {
    uint32_t unknown_1;
    uint32_t unknown_2;
    uint32_t unknown_3;
    std::string ghidra_text1, ghidra_text2;
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_layout = false;
};

struct StormyCloud {
    uint32_t sting_duration;
    uint32_t is_solid;
    uint32_t non_solid_duration;
};

struct TemporaryPlatform {
    uint32_t unknown_1;
};

struct SafeVault { std::string ghidra_text1, ghidra_text2, ghidra_text3; bool has_ghidra_data = false; };

struct AngelicCountingCloud {
    uint32_t is_raffling;
    uint16_t unknown_1;
    uint8_t ascii_code;
    std::string ghidra_text;
    bool has_ghidra_layout = false;
};

struct PineappleGuzzler { uint32_t ghidra_value = 0; bool has_ghidra_value = false; };

// Dedicated structs for layouts added from added.md. Field names intentionally
// stay neutral where the reverse-engineered meaning is unknown.
struct UnknownType13 { std::string text1, text2, text3; uint8_t value = 0; };
struct UnknownType22 {};
struct UnknownType29 {};
struct UnknownType64 { std::string text; };
struct UnknownType70 { uint32_t value1 = 0, value2 = 0, value3 = 0; bool has_value4 = false; uint32_t value4 = 0; };
struct UnknownType78 { uint32_t value = 0; };
struct UnknownType71 { uint32_t value1=0,value2=0,value3=0,version_value=0; std::array<uint32_t,2> nested_values{}; std::array<uint8_t,2> nested_flags{}; uint32_t tail1=0,tail2=0; bool has_version=false,has_nested=false; };
struct UnknownType76 { std::array<TrainingPort::Record,3> records{}; };
using TileType = variant<Basic, Door, Sign, Lock, Seed, Mailbox, Bulletin, Dice, ChemicalSource, AchievementBlock, HearthMonitor, DonationBox, Mannequin, BunnyEgg, GamePack, GameGenerator, XenoniteCrystal, PhoneBooth, Crystal, CrimeInProgress, DisplayBlock, VendingMachine, GivingTree, CountryFlag, WeatherMachine, DataBedrock, Spotlight, FishTankPort, SolarCollector, Forge, SteamOrgan, SilkWorm, SewingMachine, LobsterTrap, PaintingEasel, PetBattleCage, PetTrainer, SteamEngine, LockBot, SpiritStorageUnit, Shelf, VipEntrance, ChallangeTimer, FishWallMount, Portrait, GuildWeatherMachine, FossilPrepStation, 
    DnaExtractor, Howler, ChemsynthTank, StorageBlock, CyBotCommandData, CookingOven, AudioRack, GeigerCharger, AdventureBegins, TombRobber, BalloonOMatic, TrainingPort, ItemSucker, CyBot, GuildItem, Growscan, ContainmentFieldPowerNode, SpiritBoard, StormyCloud, TemporaryPlatform, SafeVault, AngelicCountingCloud, InfinityWeatherMachine, PineappleGuzzler, KrakenGalaticBlock, FriendsEntrance, CookingOvenIngredientInfo, TesseractManipulator, UnknownType13, UnknownType22, UnknownType29, UnknownType64, UnknownType70, UnknownType71, UnknownType76, UnknownType78>;

inline std::string TileTypeToString(const TileType& tileType) {
    static constexpr const char* names[] = {
        "Basic", "Door", "Sign", "Lock", "Seed", "Mailbox", "Bulletin", "Dice",
        "ChemicalSource", "AchievementBlock", "HearthMonitor", "DonationBox", "Mannequin",
        "BunnyEgg", "GamePack", "GameGenerator", "XenoniteCrystal", "PhoneBooth", "Crystal",
        "CrimeInProgress", "DisplayBlock", "VendingMachine", "GivingTree", "CountryFlag",
        "WeatherMachine", "DataBedrock", "Spotlight", "FishTankPort", "SolarCollector", "Forge",
        "SteamOrgan", "SilkWorm", "SewingMachine", "LobsterTrap", "PaintingEasel", "PetBattleCage",
        "PetTrainer", "SteamEngine", "LockBot", "SpiritStorageUnit", "Shelf", "VipEntrance",
        "ChallangeTimer", "FishWallMount", "Portrait", "GuildWeatherMachine", "FossilPrepStation",
        "DnaExtractor", "Howler", "ChemsynthTank", "StorageBlock", "CyBotCommandData", "CookingOven",
        "AudioRack", "GeigerCharger", "AdventureBegins", "TombRobber", "BalloonOMatic", "TrainingPort",
        "ItemSucker", "CyBot", "GuildItem", "Growscan", "ContainmentFieldPowerNode", "SpiritBoard",
        "StormyCloud", "TemporaryPlatform", "SafeVault", "AngelicCountingCloud", "InfinityWeatherMachine",
        "PineappleGuzzler", "KrakenGalaticBlock", "FriendsEntrance", "CookingOvenIngredientInfo",
        "TesseractManipulator", "UnknownType13", "UnknownType22", "UnknownType29", "UnknownType64",
        "UnknownType70", "UnknownType71", "UnknownType76", "UnknownType78"
    };
    const size_t index = tileType.index();
    return index < sizeof(names) / sizeof(names[0]) ? names[index] : "Unknown";
}

struct DroppedItem {
    uint16_t id;
    float x;
    float y;
    uint8_t count;
    uint8_t flags;
    uint32_t uid;
};

struct Dropped {
    uint32_t items_count;
    uint32_t last_dropped_item_uid;
    std::vector<DroppedItem> items;
};

struct Tile {
    uint16_t foreground_item_id;
    uint16_t background_item_id;
    uint16_t parent_block_index;
    TileFlags flags;
    uint16_t flags_number;
    TileType tile_type;
    uint32_t x;
    uint32_t y;
    uint8_t extra_type = 0;
    // Rust stores decoded CBOR. Keep its exact encoded bytes here so this
    // header does not depend on a separate CBOR library.
    std::vector<uint8_t> cbor_data;
    std::vector<uint8_t> ghidra_common_tail;
    // Exact bytes consumed by the per-type extra decoder, excluding the type
    // byte itself and excluding the common tail and CBOR payload.
    std::vector<uint8_t> extra_data_raw;
};

class World {
public:
    std::string name = "EXIT";
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t tile_count = 0;
    std::vector<Tile> tiles;
    Dropped dropped;
    uint16_t base_weather = 0;
    uint16_t current_weather = 0;
    uint16_t version = 0;
    uint32_t flags = 0;

    void reset();
    void parse(uint8_t* data, size_t extData);
    struct ParseOptions {
        // Decode the libgrowtopia.so/Ghidra layouts by default. Set false to
        // use the older gtworld-r layouts for cases where they differ.
        bool use_ghidra_extensions = true;
        // Common tail requires the caller's native ItemInfo bit mapping.
        // Keep it opt-in when parsing a standalone world.dat file.
        bool decode_ghidra_common_tail = false;
        bool param6_bit0 = true;
        // Ghidra param_8 is separate from the world version at param_5 + 2.
        // It is caller context, so leave it unset unless the caller provides it.
        uint32_t tile_version = 0;
        bool type48_special_values = false;
        bool type48_later_text = false;
        bool type71_nested_object = false;
        bool common_tail_star_selector = false;
        bool type31_nested_available = false;
        // These Ghidra branches depend on per-tile item/state lookups from the
        // caller. The callbacks take precedence over the fixed fallback flags.
        std::function<bool(const Tile&)> type48_special_values_lookup;
        std::function<bool(const Tile&)> type48_later_text_lookup;
        std::function<bool(const Tile&)> type71_nested_object_lookup;
        std::function<bool(const Tile&)> type31_nested_available_lookup;
        std::function<bool(const Tile&)> common_tail_star_selector_lookup;
        std::function<uint32_t(uint16_t)> grow_time_lookup;
        std::function<uint8_t(uint16_t)> item_flags_lookup;
    };
    ParseOptions current_options{};
    size_t active_data_size = 0;
    void parse(uint8_t* data, size_t extData, const ParseOptions& options);
    void get_extra_tile_data(Tile& tile, uint8_t* data, size_t& position, uint8_t extra_tile_type);
    void get_extra_tile_data(Tile& tile, uint8_t* data, size_t& position, uint8_t extra_tile_type, size_t data_size);
    void get_ghidra_common_tail(Tile& tile, uint8_t* data, size_t& position);

    std::string parseStatus = "none";
    std::string parseError;
};

