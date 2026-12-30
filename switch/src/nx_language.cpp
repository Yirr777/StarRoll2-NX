// The European ROM's languages, played on the North American recompilation. Mario Party 2 (Europe)
// (En,Fr,De,Es,It) holds the same game with five message banks, English, German, French, Italian and Spanish, each with
// 1833 messages: the North American bank's 1787 in the same order, with 25 more at 673 (its language selection screen)
// and 21 more at 1211 (its European credits). So the European ROM need not be recompiled: with it beside the North
// American one, each of its four other banks is added to the ROM the game reads, past its end (on_init, before the
// game starts), as a bank of the North American one's 1787 messages, each pointing at the European message of the same
// text, and the game's message module is pointed at the chosen one.
//
// The message module (func_80068B80 at boot, func_80068C14 when a scene reads it again) keeps the bank's ROM address
// at 0x800E2060, its count at 0x800E2064 and a copy of its table of offsets (from the bank's start) at the address in
// 0x800E2068; each message is read from the base plus its offset (func_80068C48). Changing the language writes the
// base and the table, from the game's own thread (the input poll), whenever the base is not the chosen bank's: at
// boot, after the module read the North American one, when a scene reads it again and when the setting changes. A
// message on screen keeps its language until it is read again.
//
// General > Language: Auto (the console's language: German, French, Spanish or Italian, otherwise English), English
// (the North American text), Deutsch, Français, Español, Italiano. Shown only with a European ROM in the program's
// folder. The pictures with words (title logos and such) stay in English.
//
// The European languages need the European font's letters with accents and its widths: read here from the European
// ROM (its file system's dir 0, file 52, and its width table), written by nx_glyphs.cpp while one is chosen.

#include <switch.h>

#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <span>
#include <utility>
#include <string>
#include <variant>
#include <vector>

#include "recomp.h"
#include "librecomp/config.hpp"
#include "librecomp/game.hpp"

void nx_glyphs_european_font(std::span<const uint8_t> file, std::span<const uint8_t> widths); // nx_glyphs.cpp
void nx_glyphs_european_letters(bool european);                                              // nx_glyphs.cpp

#ifndef MP_DIR
#define MP_DIR "sdmc:/switch/" NX_APP_ID
#endif

namespace {
    enum class Language : uint32_t { Auto, English, German, French, Spanish, Italian };

    const std::string language_option = "nx_language";
    const std::vector<recomp::config::ConfigOptionEnumOption> language_options = {
        {(uint32_t)Language::Auto, "Auto", "Auto"},
        {(uint32_t)Language::English, "English", "English"},
        {(uint32_t)Language::German, "German", "Deutsch"},
        {(uint32_t)Language::French, "French", "Fran\xc3\xa7" "ais"},
        {(uint32_t)Language::Spanish, "Spanish", "Espa\xc3\xb1ol"},
        {(uint32_t)Language::Italian, "Italian", "Italiano"},
    };

    constexpr uint32_t MessageCount = 1787, EuMessageCount = 1833;
    constexpr uint32_t UsBank = 0x1142DD0;
    // The European ROM's banks after its English one (0x1150B20), and where the data after them starts.
    constexpr uint32_t EuGerman = 0x1172940, EuFrench = 0x11982A0, EuItalian = 0x11B83D0, EuSpanish = 0x11D7A80,
                       EuBanksEnd = 0x11FA900;
    // By language (German, French, Spanish, Italian): its bank in the European ROM and the end of its data.
    constexpr uint32_t BankStart[4] = { EuGerman, EuFrench, EuSpanish, EuItalian };
    constexpr uint32_t BankEnd[4] = { EuFrench, EuItalian, EuBanksEnd, EuSpanish };
    // The European message of each North American one: the same index, past the language screen (25 at 673) and past
    // the credits (21 more at 1211).
    uint32_t eu_index(uint32_t i) {
        return i < 673 ? i : i < 1211 ? i + 25 : i + 46;
    }
    // Where the added banks go in the ROM the game reads: past the North American ROM's 32 MiB.
    constexpr uint32_t AddedAt = 0x02000000;
    // The European ROM's file system, its font (dir 0, file 52) and its width table for the message letters.
    constexpr uint32_t EuMainFs = 0x420E10, EuFontDir = 0, EuFontFile = 52, EuWidths = 0xCDF78, WidthsSize = 0x100;
    const gpr BankBase = (gpr)(int32_t)0x800E2060;
    const gpr BankCount = (gpr)(int32_t)0x800E2064;
    const gpr BankTable = (gpr)(int32_t)0x800E2068;

    std::filesystem::path eu_rom;
    std::atomic<uint32_t> chosen{(uint32_t)Language::Auto};
    // The added banks' ROM addresses by language (German, French, Spanish, Italian), 0 if not added.
    uint32_t added_at[4] = {};
    uint8_t *game_rdram = nullptr;
    u64 last_check = 0;

    uint32_t be32(const std::vector<uint8_t>& b, size_t at) {
        return (uint32_t)b[at] << 24 | (uint32_t)b[at + 1] << 16 | (uint32_t)b[at + 2] << 8 | b[at + 3];
    }

    uint32_t be32(std::span<const uint8_t> b, size_t at) {
        return (uint32_t)b[at] << 24 | (uint32_t)b[at + 1] << 16 | (uint32_t)b[at + 2] << 8 | b[at + 3];
    }

    // A ROM's bytes in .z64 order, whatever order the file has (.v64 swaps halfwords, .n64 words).
    void to_z64(std::vector<uint8_t>& b) {
        if (b.size() < 4)
            return;
        if (b[0] == 0x37) {
            for (size_t i = 0; i + 1 < b.size(); i += 2)
                std::swap(b[i], b[i + 1]);
        } else if (b[0] == 0x40) {
            for (size_t i = 0; i + 3 < b.size(); i += 4) {
                std::swap(b[i], b[i + 3]);
                std::swap(b[i + 1], b[i + 2]);
            }
        }
    }

    // Bytes [from, from + size) of a ROM file, in .z64 order (from and size multiples of 4).
    std::vector<uint8_t> read_rom_range(const std::filesystem::path& path, uint32_t from, uint32_t size) {
        std::vector<uint8_t> out;
        FILE *f = fopen(path.string().c_str(), "rb");
        if (f == nullptr)
            return out;
        uint8_t first = 0;
        if (fread(&first, 1, 1, f) == 1 && fseek(f, from, SEEK_SET) == 0) {
            out.resize(size);
            out.resize(fread(out.data(), 1, size, f));
            if (first == 0x37) {
                for (size_t i = 0; i + 1 < out.size(); i += 2)
                    std::swap(out[i], out[i + 1]);
            } else if (first == 0x40) {
                for (size_t i = 0; i + 3 < out.size(); i += 4) {
                    std::swap(out[i], out[i + 3]);
                    std::swap(out[i + 1], out[i + 2]);
                }
            }
        }
        fclose(f);
        return out;
    }

    std::vector<uint8_t> read_file(const std::filesystem::path& path, size_t limit) {
        std::vector<uint8_t> out;
        FILE *f = fopen(path.string().c_str(), "rb");
        if (f == nullptr)
            return out;
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (size > 0) {
            out.resize(limit != 0 && (size_t)size > limit ? limit : (size_t)size);
            out.resize(fread(out.data(), 1, out.size(), f));
        }
        fclose(f);
        return out;
    }

    // The first ROM in the program's folder whose header is Mario Party 2's European one (NMWP).
    std::filesystem::path find_eu_rom() {
        std::error_code ec;
        for (const auto& entry : std::filesystem::directory_iterator(MP_DIR, ec)) {
            std::string ext = entry.path().extension().string();
            for (char& c : ext)
                c = (char)std::tolower((unsigned char)c);
            if (!entry.is_regular_file(ec) || (ext != ".z64" && ext != ".n64" && ext != ".v64"))
                continue;
            std::vector<uint8_t> h = read_file(entry.path(), 0x40);
            if (h.size() < 0x40)
                continue;
            to_z64(h);
            if (std::memcmp(h.data() + 0x20, "MarioParty2", 11) == 0 && std::memcmp(h.data() + 0x3B, "NMWP", 4) == 0)
                return entry.path();
        }
        return {};
    }

    uint32_t as_enum(const recomp::config::ConfigValueVariant& value, uint32_t fallback) {
        if (const uint32_t *v = std::get_if<uint32_t>(&value))
            return *v;
        return fallback;
    }

    Language console_language() {
        static int cached = -1;
        if (cached < 0) {
            cached = (int)Language::English;
            u64 code = 0;
            SetLanguage lang;
            if (R_SUCCEEDED(setInitialize())) {
                if (R_SUCCEEDED(setGetSystemLanguage(&code)) && R_SUCCEEDED(setMakeLanguage(code, &lang))) {
                    if (lang == SetLanguage_DE)
                        cached = (int)Language::German;
                    else if (lang == SetLanguage_FR || lang == SetLanguage_FRCA)
                        cached = (int)Language::French;
                    else if (lang == SetLanguage_ES || lang == SetLanguage_ES419)
                        cached = (int)Language::Spanish;
                    else if (lang == SetLanguage_IT)
                        cached = (int)Language::Italian;
                }
                setExit();
            }
        }
        return (Language)cached;
    }

    // The bank the game should read now.
    uint32_t wanted_bank() {
        Language lang = (Language)chosen.load();
        if (lang == Language::Auto)
            lang = console_language();
        const int n = lang == Language::German ? 0 : lang == Language::French ? 1 : lang == Language::Spanish ? 2
                    : lang == Language::Italian ? 3 : -1;
        return n >= 0 && added_at[n] != 0 ? added_at[n] : UsBank;
    }

    const char* bank_name(uint32_t bank) {
        static const char* const names[4] = { "German", "French", "Spanish", "Italian" };
        for (int i = 0; i < 4; i++)
            if (added_at[i] != 0 && bank == added_at[i])
                return names[i];
        return "English";
    }
}

void nx_language_add_option(recomp::config::Config& general) {
    eu_rom = find_eu_rom();
    if (eu_rom.empty())
        return;
    printf("[nx] European ROM for its languages: %s\n", eu_rom.string().c_str());
    general.add_enum_option(
        language_option,
        "Language",
        "The language of the game's text, from the European ROM beside the game. <recomp-color primary>Auto"
        "</recomp-color> follows the console's language (German, French, Spanish or Italian, otherwise English). "
        "Pictures with words "
        "in them stay in English.",
        language_options,
        (uint32_t)Language::Auto);
    general.add_option_change_callback(language_option,
        [](recomp::config::ConfigValueVariant cur_value, recomp::config::ConfigValueVariant,
            recomp::config::OptionChangeContext change_context) {
            if (change_context != recomp::config::OptionChangeContext::Temporary)
                chosen.store(as_enum(cur_value, (uint32_t)Language::Auto));
        });
}

// The game's RDRAM, for the other parts of the port that read the game's state (nx_textures.cpp); null until it runs.
uint8_t *nx_game_rdram() {
    return game_rdram;
}

// The game entry's on_init_callback (main.cpp): after the runtime loaded the North American ROM, before the game runs.
void nx_language_on_init(uint8_t *rdram, recomp_context *) {
    game_rdram = rdram;
    // A restart (recomp::restart_game) loads the stored ROM again, without the added banks: add them again.
    for (uint32_t& at : added_at)
        at = 0;
    if (eu_rom.empty())
        return;
    // Only the four banks: the rest of the European ROM is not needed.
    const std::vector<uint8_t> eu = read_rom_range(eu_rom, EuGerman, EuBanksEnd - EuGerman);
    const std::span<const uint8_t> own = recomp::get_rom();
    bool ok = eu.size() == EuBanksEnd - EuGerman && own.size() >= UsBank + 8 && own.size() <= AddedAt
              && be32(own, UsBank) == MessageCount;
    for (uint32_t bank : BankStart)
        ok = ok && be32(eu, bank - EuGerman) == EuMessageCount;
    if (!ok) {
        printf("[nx] European ROM not used: its message banks are not where Mario Party 2 (Europe) has them\n");
        return;
    }
    // Each added bank: the count and a table of offsets in the North American order, now to the European messages,
    // then the European bank as it is (its own count and table left in, unread).
    const uint32_t table_size = 4 + 4 * MessageCount;
    uint32_t sizes[4], total = 0;
    for (int i = 0; i < 4; i++) {
        sizes[i] = (table_size + (BankEnd[i] - BankStart[i]) + 15) & ~15u;
        total += sizes[i];
    }
    std::vector<uint8_t> rom(AddedAt + total, 0);
    std::memcpy(rom.data(), own.data(), own.size());
    auto put = [](uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; };
    uint32_t at = AddedAt;
    for (int i = 0; i < 4; i++) {
        const uint8_t *src = eu.data() + (BankStart[i] - EuGerman);
        uint8_t *dst = rom.data() + at;
        put(dst, MessageCount);
        for (uint32_t m = 0; m < MessageCount; m++) {
            const uint32_t e = eu_index(m);
            const uint32_t off = (uint32_t)src[4 + 4 * e] << 24 | (uint32_t)src[5 + 4 * e] << 16
                                 | (uint32_t)src[6 + 4 * e] << 8 | src[7 + 4 * e];
            put(dst + 4 + 4 * m, table_size + off);
        }
        std::memcpy(dst + table_size, src, BankEnd[i] - BankStart[i]);
        added_at[i] = at;
        at += sizes[i];
    }
    recomp::set_rom_contents(std::move(rom));
    printf("[nx] German, French, Spanish and Italian messages added at 0x%X\n", AddedAt);

    // The font and widths for the European languages. The file's packed size is not stored: up to the next file's start.
    const std::vector<uint8_t> root = read_rom_range(eu_rom, EuMainFs, 8);
    if (root.size() == 8) {
        const uint32_t dir = EuMainFs + be32(root, 4 + 4 * EuFontDir);
        const std::vector<uint8_t> entries = read_rom_range(eu_rom, dir, 4 + 4 * (EuFontFile + 2));
        if (entries.size() == 4 + 4 * (EuFontFile + 2) && be32(entries, 0) > EuFontFile + 1) {
            const uint32_t from = dir + be32(entries, 4 + 4 * EuFontFile);
            const uint32_t to = dir + be32(entries, 4 + 4 * (EuFontFile + 1));
            if (to > from && to - from < 0x10000) {
                // Files are not word-aligned: read from the word before and skip to the file.
                const uint32_t start = from & ~3u, skip = from - start;
                const std::vector<uint8_t> words = read_rom_range(eu_rom, start, (to - start + 3) & ~3u);
                const std::vector<uint8_t> widths = read_rom_range(eu_rom, EuWidths, WidthsSize);
                if (words.size() > skip)
                    nx_glyphs_european_font(std::span<const uint8_t>(words).subspan(skip), widths);
            }
        }
    }
}

// From the input poll, on the game's thread: points the message module at the chosen bank once it has read one.
void nx_language_poll() {
    if (game_rdram == nullptr || added_at[0] == 0)
        return;
    const u64 now = armGetSystemTick();
    if (armTicksToNs(now - last_check) < 100000000ull)
        return;
    last_check = now;
    uint8_t *rdram = game_rdram;
    const uint32_t base = (uint32_t)MEM_W(0, BankBase);
    const uint32_t table = (uint32_t)MEM_W(0, BankTable);
    bool known = base == UsBank;
    for (uint32_t a : added_at)
        known = known || base == a;
    if (!known || (table >> 24) != 0x80 || (uint32_t)MEM_W(0, BankCount) != MessageCount)
        return; // not read yet, or not the module's
    const uint32_t want = wanted_bank();
    nx_glyphs_european_letters(want != UsBank);
    if (base == want)
        return;
    const std::span<const uint8_t> rom = recomp::get_rom();
    for (uint32_t i = 0; i < MessageCount; i++)
        MEM_W(i * 4, (gpr)(int32_t)table) = (int32_t)be32(rom, want + 4 + i * 4);
    MEM_W(0, BankBase) = (int32_t)want;
    printf("[nx] messages: %s\n", bank_name(want));
}

// The menus' language (RecompFrontend's ui_i18n.cpp): the language the game's text is in, 0 English, 1 German,
// 2 French, 3 Spanish, 4 Italian. English until the European ROM's banks are added.
extern "C" int nx_menu_language() {
    const uint32_t bank = wanted_bank();
    for (int i = 0; i < 4; i++)
        if (added_at[i] != 0 && bank == added_at[i])
            return i + 1;
    return 0;
}
