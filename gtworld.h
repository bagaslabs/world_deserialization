#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "item_decoder/item_decoder.h"

namespace gtworld {

class ParseError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class TileFlags {
public:
    static constexpr uint16_t HAS_EXTRA_DATA = 0x01;
    static constexpr uint16_t HAS_PARENT = 0x02;
    static constexpr uint16_t WAS_SPLICED = 0x04;
    static constexpr uint16_t WILL_SPAWN_SEEDS_TOO = 0x08;
    static constexpr uint16_t IS_SEEDLING = 0x10;
    static constexpr uint16_t FLIPPED_X = 0x20;
    static constexpr uint16_t IS_ON = 0x40;
    static constexpr uint16_t IS_OPEN_TO_PUBLIC = 0x80;
    static constexpr uint16_t BG_IS_ON = 0x100;
    static constexpr uint16_t FG_ALT_MODE = 0x200;
    static constexpr uint16_t IS_WET = 0x400;
    static constexpr uint16_t GLUED = 0x800;
    static constexpr uint16_t ON_FIRE = 0x1000;
    static constexpr uint16_t PAINTED_RED = 0x2000;
    static constexpr uint16_t PAINTED_GREEN = 0x4000;
    static constexpr uint16_t PAINTED_BLUE = 0x8000;

    // Public fields match the Ghidra world_struct.h layout.
    bool has_extra_data = false;
    bool has_parent = false;
    bool was_spliced = false;
    bool will_spawn_seeds_too = false;
    bool is_seedling = false;
    bool flipped_x = false;
    bool is_on = false;
    bool is_open_to_public = false;
    bool bg_is_on = false;
    bool fg_alt_mode = false;
    bool is_wet = false;
    bool glued = false;
    bool on_fire = false;
    bool painted_red = false;
    bool painted_green = false;
    bool painted_blue = false;

    TileFlags() = default;
    explicit TileFlags(uint16_t bits) { assign(bits); }

    static TileFlags empty() { return TileFlags(0); }
    static TileFlags from_bits_truncate(uint16_t bits) { return TileFlags(bits); }
    static TileFlags from_u16(uint16_t bits) { return TileFlags(bits); }

    bool contains(uint16_t flag) const { return (to_u16() & flag) == flag; }
    bool is_empty() const { return to_u16() == 0; }
    uint16_t bits() const { return to_u16(); }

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

private:
    void assign(uint16_t value) {
        has_extra_data = (value & 0x01) != 0;
        has_parent = (value & 0x02) != 0;
        was_spliced = (value & 0x04) != 0;
        will_spawn_seeds_too = (value & 0x08) != 0;
        is_seedling = (value & 0x10) != 0;
        flipped_x = (value & 0x20) != 0;
        is_on = (value & 0x40) != 0;
        is_open_to_public = (value & 0x80) != 0;
        bg_is_on = (value & 0x100) != 0;
        fg_alt_mode = (value & 0x200) != 0;
        is_wet = (value & 0x400) != 0;
        glued = (value & 0x800) != 0;
        on_fire = (value & 0x1000) != 0;
        painted_red = (value & 0x2000) != 0;
        painted_green = (value & 0x4000) != 0;
        painted_blue = (value & 0x8000) != 0;
    }
};

enum class WeatherType : uint16_t {
    Default = 0,
    Sunset,
    Night,
    Desert,
    Sunny,
    RainyCity,
    Harvest,
    Mars,
    Spooky,
    Maw,
    Blank,
    Snowy,
    Growch,
    GrowchHappy,
    Undersea,
    Warp,
    Comet,
    Comet2,
    Party,
    Pineapple,
    SnowyNight,
    Spring,
    Wolf,
    NotInitialized,
    PurpleHaze,
    FireHaze,
    GreenHaze,
    AquaHaze,
    CustomHaze,
    CustomItems,
    Pagoda,
    Apocalypse,
    Jungle,
    BalloonWarz,
    Background,
    Autumn,
    Hearth,
    StPatricks,
    IceAge,
    Volcano,
    FloatingIslands,
    Mascot,
    DigitalRain,
    MonoChrome,
    Treasure,
    Surgery,
    Bountiful,
    Meteor,
    Stars,
    Ascended,
    Destroyed,
    GrowtopiaSign,
    Dungeon,
    LegendaryCity,
    BloodDragon,
    PopCity,
    Anzu,
    TmntCity,
    RadCity,
    Plaze,
    Nebula,
    ProtoStar,
    DarkMountains,
    Ac15,
    MountGrowMore,
    CrackInReality,
    LnyNian,
    RaymanLock,
    Steampunk,
    RealmOfSpirits,
    Blackhole,
    Gems,
    HolidayHaven,
    FenyxLock,
    EnchantedLock,
    RoyalEnchantedLock,
    NeptunesAtlantis,
    PinuskiPetalPerfectHaven,
    Candyland
};

WeatherType weather_type_from_u16(uint16_t value);

// ---------------------------------------------------------------------------
// Tile extra type structs (Ghidra layout + legacy gtworld-r compatibility
// fields where the two layouts historically carried different field names).
// ---------------------------------------------------------------------------

struct Basic {};

struct Door {
    std::string text;
    uint32_t owner_uid = 0;
};

struct Sign {
    std::string text;
    std::string text2;
    std::string text3;
    uint8_t flags = 0;
};

struct Lock {
    uint8_t settings = 0;
    uint32_t owner_uid = 0;
    uint32_t access_count = 0;
    std::vector<uint32_t> access_uids;
    uint8_t minimum_level = 0;
    uint32_t unknown_version_value1 = 0;
    uint32_t unknown_version_value2 = 0;
    bool has_unknown_version_value1 = false;
    bool has_unknown_version_value2 = false;
};

struct Seed {
    uint32_t time_passed = 0;
    uint8_t item_on_tree = 0;
    uint16_t seedID = 0;
    uint32_t grow_time = 0;
    bool has_grow_time = false;

    // Legacy gtworld-r fields used by Tile::harvestable().
    bool ready_to_harvest = false;
    std::chrono::seconds elapsed{0};
};

struct Mailbox {
    std::string unknown_1;
    std::string unknown_2;
    std::string unknown_3;
    uint8_t unknown_4 = 0;
};

struct Bulletin {
    std::string unknown_1;
    std::string unknown_2;
    std::string unknown_3;
    uint8_t unknown_4 = 0;
};

struct Dice {
    uint8_t symbol = 0;
};

struct ChemicalSource {
    uint32_t time_passed = 0;
    bool ready_to_harvest = false;
    std::chrono::seconds elapsed{0};
    uint32_t ghidra_item_value = 0;
    bool has_ghidra_item_value = false;
};

struct AchievementBlock {
    uint32_t unknown_1 = 0;
    uint8_t tile_type = 0;
};

struct HearthMonitor {
    uint32_t unknown_1 = 0;
    std::string player_name;
};

struct DonationBox {
    std::string unknown_1;
    std::string unknown_2;
    std::string unknown_3;
    uint8_t unknown_4 = 0;
};

struct Mannequin {
    std::string text;
    uint8_t unknown_1 = 0;
    uint32_t clothing_1 = 0;
    uint16_t clothing_2 = 0;
    uint16_t clothing_3 = 0;
    uint16_t clothing_4 = 0;
    uint16_t clothing_5 = 0;
    uint16_t clothing_6 = 0;
    uint16_t clothing_7 = 0;
    uint16_t clothing_8 = 0;
    uint16_t clothing_9 = 0;
    uint16_t clothing_10 = 0;
    uint32_t special_value1 = 0;
    uint32_t special_value2 = 0;
    bool has_special_values = false;
};

struct BunnyEgg {
    uint32_t egg_placed = 0;
};

struct GamePack {
    uint8_t team = 0;
};

struct GameGenerator {};

struct XenoniteCrystal {
    uint8_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
};

struct PhoneBooth {
    std::array<uint16_t, 9> clothing{};
    // Legacy named fields.
    uint16_t clothing_1 = 0;
    uint16_t clothing_2 = 0;
    uint16_t clothing_3 = 0;
    uint16_t clothing_4 = 0;
    uint16_t clothing_5 = 0;
    uint16_t clothing_6 = 0;
    uint16_t clothing_7 = 0;
    uint16_t clothing_8 = 0;
    uint16_t clothing_9 = 0;
};

struct Crystal {
    std::string unknown_1;
    uint32_t ghidra_count = 0;
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_values = false;
};

struct CrimeInProgress {
    std::string unknown_1;
    uint32_t unknown_2 = 0;
    uint8_t unknown_3 = 0;
};

struct DisplayBlock {
    uint32_t item_id = 0;
};

struct VendingMachine {
    uint32_t item_id = 0;
    int32_t price = 0;
    uint32_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_values = false;
};

struct GivingTree {
    uint8_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
    uint8_t unknown_3 = 0;
};

struct CountryFlag {
    std::string country;
    uint32_t ghidra_value = 0;
    bool has_ghidra_payload = false;
};

struct WeatherMachine {
    uint32_t settings = 0;
};

struct DataBedrock {
    uint8_t initial_flag = 0;
    std::vector<uint8_t> tile_flags;
    std::vector<uint32_t> tile_values;
    std::vector<uint32_t> world_values;
    std::vector<uint32_t> world_tail;
    uint32_t tile_value4 = 0;
    bool has_tile_value4 = false;
};

struct Spotlight {};

struct FishInfo {
    uint32_t fish_item_id = 0;
    uint32_t lbs = 0;
};

struct FishTankPort {
    uint8_t flags = 0;
    std::vector<FishInfo> fishes;
    std::string ghidra_text;
    uint32_t ghidra_count = 0;
    uint32_t ghidra_value = 0;
    std::vector<uint32_t> ghidra_values;
    std::string ghidra_optional_text;
    bool has_ghidra_layout = false;
    bool has_ghidra_optional_text = false;
};

struct SolarCollector {
    std::array<uint8_t, 5> unknown_1{};
    uint8_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_values = false;
};

struct Forge {
    uint32_t temperature = 0;
};

struct SteamOrgan {
    uint8_t instrument_type = 0;
    uint32_t note = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_value2 = false;
};

struct SilkWormColor {
    uint8_t a = 0;
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
};

struct SilkWorm {
    uint8_t type_ = 0;
    std::string name;
    uint32_t age = 0;
    uint32_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
    uint8_t can_be_fed = 0;
    uint32_t food_saturation = 0;
    uint32_t water_saturation = 0;
    SilkWormColor color;
    uint32_t sick_duration = 0;
    uint8_t ghidra_unknown1 = 0;
    std::array<uint32_t, 4> ghidra_nested_values{};
    bool has_ghidra_nested_values = false;
    bool has_ghidra_layout = false;
};

struct SewingMachine {
    std::vector<uint32_t> bolt_id_list;
};

struct LobsterTrap {
    uint32_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_values = false;
};

struct PaintingEasel {
    uint32_t item_id = 0;
    std::string label;
};

struct PetBattleCage {
    std::string label;
    uint32_t base_pet = 0;
    uint32_t combined_pet_1 = 0;
    uint32_t combined_pet_2 = 0;
    std::array<uint8_t, 12> unknown_1{};
};

struct PetTrainer {
    std::string name;
    uint32_t pet_total_count = 0;
    uint32_t unknown_1 = 0;
    std::vector<uint32_t> pets_id;
    std::string ghidra_optional_text;
    bool has_ghidra_optional_text = false;
};

struct SteamEngine {
    uint32_t temperature = 0;
};

struct LockBot {
    uint32_t time_passed = 0;
};

struct SpiritStorageUnit {
    uint32_t ghost_jar_count = 0;
};

struct Shelf {
    uint32_t top_left_item_id = 0;
    uint32_t top_right_item_id = 0;
    uint32_t bottom_left_item_id = 0;
    uint32_t bottom_right_item_id = 0;
};

struct VipEntrance {
    uint8_t unknown_1 = 0;
    uint32_t owner_uid = 0;
    std::vector<uint32_t> access_uids;
};

struct ChallangeTimer {
    std::string ghidra_text;
    uint32_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
    uint32_t ghidra_value3 = 0;
    uint32_t ghidra_value4 = 0;
    uint8_t ghidra_flag = 0;
    bool has_ghidra_data = false;
};

struct FishWallMount {
    std::string label;
    uint32_t item_id = 0;
    uint8_t lb = 0;
};

struct Portrait {
    std::string label;
    uint32_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
    uint32_t unknown_3 = 0;
    uint32_t unknown_4 = 0;
    uint32_t face = 0;
    uint32_t hat = 0;
    uint32_t hair = 0;
    uint16_t unknown_5 = 0;
    uint16_t unknown_6 = 0;
    std::array<uint32_t, 2> ghidra_special_values{};
    std::array<uint16_t, 3> ghidra_item_values{};
    uint32_t ghidra_later_value = 0;
    std::string ghidra_later_text;
    bool has_ghidra_special_values = false;
    bool has_ghidra_later_value = false;
    bool has_ghidra_later_text = false;
};

struct GuildWeatherMachine {
    uint32_t unknown_1 = 0;
    uint32_t gravity = 0;
    uint8_t flags = 0;
};

struct FossilPrepStation {
    uint32_t unknown_1 = 0;
};

struct DnaExtractor {
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_data = false;
};

struct Howler {
    uint8_t ghidra_value1 = 0;
    uint8_t ghidra_value2 = 0;
    uint32_t ghidra_value3 = 0;
    bool has_ghidra_data = false;
};

struct ChemsynthTank {
    uint32_t current_chem = 0;
    uint32_t target_chem = 0;
};

struct StorageBlockItemInfo {
    uint32_t id = 0;
    uint32_t amount = 0;
};

struct StorageBlock {
    std::vector<StorageBlockItemInfo> items;
    std::string ghidra_text;
    bool has_ghidra_layout = false;
};

struct CyBotCommandData {
    uint32_t command_id = 0;
    uint32_t is_command_used = 0;
    uint8_t ghidra_flag = 0;
    uint32_t ghidra_value2 = 0;
    uint32_t ghidra_value3 = 0;
    std::array<uint8_t, 4> ghidra_unknown{};
    std::string ghidra_text;
    bool has_ghidra_layout = false;
};

struct CookingOvenIngredientInfo {
    uint32_t item_id = 0;
    uint32_t time_added = 0;
};

struct CookingOven {
    uint32_t temperature_level = 0;
    std::vector<CookingOvenIngredientInfo> ingredients;
    uint32_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
    uint32_t unknown_3 = 0;
    std::vector<uint32_t> ghidra_values;
    uint64_t ghidra_optional_value = 0;
    bool has_ghidra_layout = false;
    bool has_ghidra_optional_value = false;
};

struct AudioRack {
    std::string note;
    uint32_t volume = 0;
};

struct GeigerCharger {
    uint32_t seconds_from_start = 0;
    uint32_t seconds_to_complete = 0;
    uint32_t charging_percent = 0;
    uint32_t minutes_from_start = 0;
    uint32_t minutes_to_complete = 0;
    uint32_t unknown_1 = 0;
};

struct AdventureBegins {
    uint8_t ghidra_flag = 0;
    uint32_t ghidra_value = 0;
    std::string ghidra_text;
    bool has_ghidra_data = false;
};

struct TombRobber {
    std::string ghidra_text1;
    std::string ghidra_text2;
    uint8_t ghidra_flag = 0;
    bool has_ghidra_data = false;
};

struct BalloonOMatic {
    uint32_t total_rarity = 0;
    uint8_t team_type = 0;
};

struct TrainingPort {
    struct Record {
        std::array<uint32_t, 24> values{};
        uint32_t count = 0;
        std::vector<std::array<uint32_t, 2>> pairs;
    };

    uint32_t fish_lb = 0;
    uint16_t fish_status = 0;
    uint32_t fish_id = 0;
    uint32_t fish_total_exp = 0;
    uint32_t fish_level = 0;
    uint32_t unknown_2 = 0;
    std::array<Record, 3> ghidra_records{};
    bool has_ghidra_records = false;
};

struct ItemSucker {
    uint32_t item_id_to_suck = 0;
    uint32_t item_amount = 0;
    uint16_t flags = 0;
    uint32_t limit = 0;
    uint8_t ghidra_flag1 = 0;
    uint8_t ghidra_flag2 = 0;
    uint32_t ghidra_tail = 0;
    bool has_ghidra_layout = false;
};

struct CyBot {
    uint32_t sync_timer = 0;
    uint32_t activated = 0;
    std::vector<CyBotCommandData> command_datas;
    std::vector<uint32_t> ghidra_tail;
    bool has_ghidra_layout = false;
    std::vector<CyBotCommandData> ghidra_commands;
    uint32_t ghidra_value1 = 0;
    uint32_t ghidra_value2 = 0;
};

struct GuildItem {};

struct Growscan {
    uint8_t unknown_1 = 0;
};

struct ContainmentFieldPowerNode {
    uint32_t ghost_jar_count = 0;
    std::vector<uint32_t> unknown_1;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_value2 = false;
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_layout = false;
};

struct SpiritBoard {
    uint32_t unknown_1 = 0;
    uint32_t unknown_2 = 0;
    uint32_t unknown_3 = 0;
    std::string ghidra_text1;
    std::string ghidra_text2;
    std::vector<uint32_t> ghidra_values;
    bool has_ghidra_layout = false;
};

struct StormyCloud {
    uint32_t sting_duration = 0;
    uint32_t is_solid = 0;
    uint32_t non_solid_duration = 0;
};

struct TemporaryPlatform {
    uint32_t unknown_1 = 0;
};

struct SafeVault {
    std::string ghidra_text1;
    std::string ghidra_text2;
    std::string ghidra_text3;
    bool has_ghidra_data = false;
};

struct AngelicCountingCloud {
    uint32_t is_raffling = 0;
    uint16_t unknown_1 = 0;
    uint8_t ascii_code = 0;
    std::string ghidra_text;
    bool has_ghidra_layout = false;
};

struct InfinityWeatherMachine {
    uint32_t interval_minutes = 0;
    std::vector<uint32_t> weather_machine_list;
};

struct PineappleGuzzler {
    uint32_t ghidra_value = 0;
    bool has_ghidra_value = false;
};

struct KrakenGalaticBlock {
    uint8_t pattern_index = 0;
    uint32_t unknown_1 = 0;
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    std::array<uint32_t, 3> ghidra_values{};
    bool has_ghidra_layout = false;
};

struct FriendsEntrance {
    uint32_t owner_user_id = 0;
    uint16_t unknown_1 = 0;
    uint16_t unknown_2 = 0;
    uint32_t ghidra_value2 = 0;
    bool has_ghidra_layout = false;
};

struct TesseractManipulator {
    uint32_t gems = 0;
    uint32_t unknown_2 = 0;
    uint32_t item_id = 0;
    uint32_t unknown_4 = 0;
    bool has_fourth_value = false;
};

// Dedicated structs for layouts added from added.md.
struct UnknownType13 {
    std::string text1;
    std::string text2;
    std::string text3;
    uint8_t value = 0;
};

struct UnknownType22 {};

struct UnknownType29 {};

struct UnknownType64 {
    std::string text;
};

struct UnknownType70 {
    uint32_t value1 = 0;
    uint32_t value2 = 0;
    uint32_t value3 = 0;
    bool has_value4 = false;
    uint32_t value4 = 0;
};

struct UnknownType71 {
    uint32_t value1 = 0;
    uint32_t value2 = 0;
    uint32_t value3 = 0;
    uint32_t version_value = 0;
    std::array<uint32_t, 2> nested_values{};
    std::array<uint8_t, 2> nested_flags{};
    uint32_t tail1 = 0;
    uint32_t tail2 = 0;
    bool has_version = false;
    bool has_nested = false;
};

struct UnknownType76 {
    std::array<TrainingPort::Record, 3> records{};
};

struct UnknownType78 {
    uint32_t value = 0;
};

using TileType = std::variant<
    Basic,
    Door,
    Sign,
    Lock,
    Seed,
    Mailbox,
    Bulletin,
    Dice,
    ChemicalSource,
    AchievementBlock,
    HearthMonitor,
    DonationBox,
    Mannequin,
    BunnyEgg,
    GamePack,
    GameGenerator,
    XenoniteCrystal,
    PhoneBooth,
    Crystal,
    CrimeInProgress,
    DisplayBlock,
    VendingMachine,
    GivingTree,
    CountryFlag,
    WeatherMachine,
    DataBedrock,
    Spotlight,
    FishTankPort,
    SolarCollector,
    Forge,
    SteamOrgan,
    SilkWorm,
    SewingMachine,
    LobsterTrap,
    PaintingEasel,
    PetBattleCage,
    PetTrainer,
    SteamEngine,
    LockBot,
    SpiritStorageUnit,
    Shelf,
    VipEntrance,
    ChallangeTimer,
    FishWallMount,
    Portrait,
    GuildWeatherMachine,
    FossilPrepStation,
    DnaExtractor,
    Howler,
    ChemsynthTank,
    StorageBlock,
    CyBotCommandData,
    CookingOven,
    AudioRack,
    GeigerCharger,
    AdventureBegins,
    TombRobber,
    BalloonOMatic,
    TrainingPort,
    ItemSucker,
    CyBot,
    GuildItem,
    Growscan,
    ContainmentFieldPowerNode,
    SpiritBoard,
    StormyCloud,
    TemporaryPlatform,
    SafeVault,
    AngelicCountingCloud,
    InfinityWeatherMachine,
    PineappleGuzzler,
    KrakenGalaticBlock,
    FriendsEntrance,
    CookingOvenIngredientInfo,
    TesseractManipulator,
    UnknownType13,
    UnknownType22,
    UnknownType29,
    UnknownType64,
    UnknownType70,
    UnknownType71,
    UnknownType76,
    UnknownType78>;

std::string TileTypeToString(const TileType& tile_type);
std::string tile_type_to_string(const TileType& tile_type);

class ByteReader {
public:
    ByteReader(const uint8_t* data, size_t size);
    explicit ByteReader(const std::vector<uint8_t>& data);

    uint8_t read_u8();
    uint16_t read_u16();
    uint32_t read_u32();
    uint64_t read_u64();
    int32_t read_i32();
    float read_f32();

    void read_exact(uint8_t* output, size_t count);
    std::vector<uint8_t> read_bytes(size_t count);
    std::string read_string(size_t count);
    std::string read_u16_string();
    void skip(size_t count);

    // Throws before a count is used for reserve/loop when it cannot fit.
    void require_count(uint32_t count, size_t stride) const;

    size_t position() const { return position_; }
    size_t size() const { return size_; }
    size_t remaining() const { return size_ - position_; }
    const uint8_t* data() const { return data_; }

private:
    void require(size_t count) const;

    const uint8_t* data_ = nullptr;
    size_t size_ = 0;
    size_t position_ = 0;
};

// Typed representation of a decoded CBOR value (equivalent to ciborium::Value).
struct CborValue {
    enum class Kind : uint8_t {
        Null,
        Bool,
        Integer,
        Unsigned,
        Float,
        String,
        Bytes,
        Array,
        Map
    };

    using Array = std::vector<CborValue>;
    using MapEntry = std::pair<CborValue, CborValue>;
    using Map = std::vector<MapEntry>;

    Kind kind = Kind::Null;
    bool boolean = false;
    int64_t integer = 0;
    uint64_t unsigned_integer = 0;
    double floating = 0.0;
    std::string string;
    std::vector<uint8_t> bytes;
    Array array;
    Map map;

    static CborValue null();
    static CborValue from_bool(bool value);
    static CborValue from_integer(int64_t value);
    static CborValue from_unsigned(uint64_t value);
    static CborValue from_float(double value);
    static CborValue from_string(std::string value);
    static CborValue from_bytes(std::vector<uint8_t> value);
    static CborValue from_array(Array value);
    static CborValue from_map(Map value);

    bool is_null() const { return kind == Kind::Null; }
    bool is_bool() const { return kind == Kind::Bool; }
    bool is_integer() const { return kind == Kind::Integer; }
    bool is_unsigned() const { return kind == Kind::Unsigned; }
    bool is_float() const { return kind == Kind::Float; }
    bool is_string() const { return kind == Kind::String; }
    bool is_bytes() const { return kind == Kind::Bytes; }
    bool is_array() const { return kind == Kind::Array; }
    bool is_map() const { return kind == Kind::Map; }

    const CborValue* find(const std::string& key) const;
    std::string to_json() const;
};

CborValue cbor_decode(const std::vector<uint8_t>& bytes);
std::string cbor_to_json(const std::vector<uint8_t>& bytes);

struct Tile {
    uint16_t foreground_item_id = 0;
    uint16_t background_item_id = 0;
    uint16_t parent_block_index = 0;
    uint16_t flags_number = 0;
    TileFlags flags;

    uint32_t x = 0;
    uint32_t y = 0;

    TileType tile_type = Basic{};
    uint8_t extra_type = 0;
    std::vector<uint8_t> extra_data_raw;
    std::vector<uint8_t> ghidra_common_tail;
    std::vector<uint8_t> cbor_data;
    // Typed CBOR payload for the special foreground items handled by gtworld-r.
    std::optional<CborValue> cbor;

    Tile() = default;
    Tile(uint16_t foreground_item_id,
         uint16_t background_item_id,
         uint16_t parent_block_index,
         TileFlags flags,
         uint16_t flags_number,
         uint32_t x,
         uint32_t y);

    bool harvestable(const std::vector<Item>& item_database) const;
};

struct DroppedItem {
    uint16_t id = 0;
    uint8_t count = 0;
    uint8_t flags = 0;
    uint32_t uid = 0;
    float x = 0.0f;
    float y = 0.0f;
};

struct Dropped {
    uint32_t items_count = 0;
    uint32_t last_dropped_item_uid = 0;
    std::vector<DroppedItem> items;

    static Dropped with_capacity(size_t capacity);
    void clear();
};

// Native ItemInfo+0x65 bit 1 (mask 0x02) is bit 9 of the 32-bit field loaded
// from the item's 80-byte extra block in items.dat at offset +8 (u32 index 2).
// Pass that word here to build the value returned by item_flags_lookup.
inline uint8_t ghidra_item_flags_from_extra_block_word2(uint32_t word2) {
    return (word2 & 0x200u) != 0 ? 0x02u : 0x00u;
}

class World {
public:
    struct ParseOptions {
        // Decode the libgrowtopia.so/Ghidra layouts by default. Set false to
        // use the older gtworld-r layouts for cases where they differ.
        bool use_ghidra_extensions = true;
        // Common tail requires the caller's native ItemInfo bit mapping.
        // item_flags_lookup returns the byte at ItemInfo+0x65: bit 0x02 maps
        // to (items.dat extra block word at +8 & 0x200) != 0.
        bool decode_ghidra_common_tail = false;
        bool param6_bit0 = true;
        // Ghidra param_8 is separate from the world version at param_5 + 2.
        uint32_t tile_version = 0;
        bool type48_special_values = false;
        bool type48_later_text = false;
        bool type71_nested_object = false;
        bool type31_nested_available = false;
        // With common tail enabled, native parsing selects the 8-byte '*' tail
        // when tile.extra_type == 0x2a. A lookup overrides this; when no lookup
        // is set, true forces the selector on and false keeps the native default.
        bool common_tail_star_selector = false;
        std::function<bool(const Tile&)> type48_special_values_lookup;
        std::function<bool(const Tile&)> type48_later_text_lookup;
        std::function<bool(const Tile&)> type71_nested_object_lookup;
        std::function<bool(const Tile&)> type31_nested_available_lookup;
        std::function<bool(const Tile&)> common_tail_star_selector_lookup;
        std::function<uint32_t(uint16_t)> grow_time_lookup;
        // Returns ItemInfo+0x65 bits used by the common-tail gate (0x02).
        std::function<uint8_t(uint16_t)> item_flags_lookup;
    };

    std::string name = "EXIT";
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t tile_count = 0;
    std::vector<Tile> tiles;
    Dropped dropped;
    WeatherType base_weather = WeatherType::Default;
    WeatherType current_weather = WeatherType::Default;
    bool is_error = false;
    uint16_t version = 0;
    uint32_t flags = 0;
    ParseOptions current_options{};
    size_t active_data_size = 0;
    std::string parseStatus = "none";
    std::string parseError;

    World() = default;

    void reset();

    Tile* get_tile_mut(uint32_t x, uint32_t y);
    const Tile* get_tile(uint32_t x, uint32_t y) const;
    std::optional<size_t> tile_index(uint32_t x, uint32_t y) const;

    bool is_tile_harvestable(const Tile& tile,
                             const std::vector<Item>& item_database) const;
    bool is_harvestable(uint32_t x,
                        uint32_t y,
                        const std::vector<Item>& item_database) const;
    std::vector<bool> are_harvestable(
        const std::vector<std::pair<uint32_t, uint32_t>>& positions,
        const std::vector<Item>& item_database) const;
    std::vector<std::pair<uint32_t, uint32_t>> get_harvestable_positions(
        const std::vector<Item>& item_database) const;

    bool is_valid() const;
    uint32_t total_tiles() const;

    void update_tile(Tile tile,
                     ByteReader& data,
                     bool replace,
                     const std::vector<Item>& item_database);

    // Ghidra-style parsing (no item database validation).
    void parse(const uint8_t* data, size_t size);
    void parse(const uint8_t* data,
               size_t size,
               const ParseOptions& options);
    void parse(const std::vector<uint8_t>& data);
    void parse(const std::vector<uint8_t>& data,
               const ParseOptions& options);

    // Legacy gtworld-r-style parsing with item database validation/grow times.
    void parse(const uint8_t* data,
               size_t size,
               const std::vector<Item>& item_database);
    void parse(const uint8_t* data,
               size_t size,
               const std::vector<Item>& item_database,
               const ParseOptions& options);
    void parse(const std::vector<uint8_t>& data,
               const std::vector<Item>& item_database);
    void parse(const std::vector<uint8_t>& data,
               const std::vector<Item>& item_database,
               const ParseOptions& options);

private:
    void parse_impl(const uint8_t* data,
                    size_t size,
                    const ParseOptions& options,
                    const std::vector<Item>* item_database);
    void update_tile_impl(Tile tile,
                          ByteReader& data,
                          bool replace,
                          const std::vector<Item>* item_database);
    void get_extra_tile_data(Tile& tile,
                             ByteReader& data,
                             uint8_t item_type,
                             const std::vector<Item>* item_database);
    void get_ghidra_common_tail(Tile& tile, ByteReader& data);
};

class WorldBuilder {
public:
    WorldBuilder();

    WorldBuilder& name(std::string value);
    WorldBuilder& dimensions(uint32_t width, uint32_t height);
    WorldBuilder& weather(WeatherType base, WeatherType current);
    World build() const;

private:
    std::string name_ = "EXIT";
    uint32_t width_ = 0;
    uint32_t height_ = 0;
    WeatherType base_weather_ = WeatherType::Default;
    WeatherType current_weather_ = WeatherType::Default;
};

} // namespace gtworld
