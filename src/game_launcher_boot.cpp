// Generic GBARecomp/recomp-ui seam; no game logic or ROM-derived source.
#include "launcher_seam.h"
#include "sha1.h"

int game_launcher_preboot(std::vector<std::string>& args, const gbarecomp::RunOptions& options) {
    return gbarecomp_launcher_preboot(args, options);
}

// The generic runtime permits warn-and-try BIOS dumps. This game's translated
// retail BIOS requires the exact identity even for explicit/headless CLI runs.
int game_validate_inputs(std::vector<std::string>& args, const gbarecomp::RunOptions& options) {
    std::string path, rom_path;
    for (std::size_t i = 1; i < args.size(); ++i) {
        if (args[i] == "--help" || args[i] == "-h") return 0;
        if (args[i] == "--bios" && i + 1 < args.size()) path = args[++i];
        else if (args[i] == "--rom" && i + 1 < args.size()) rom_path = args[++i];
    }
    if (path.empty()) {
        path = gbarecomp_seam::read_single_line(
            (std::filesystem::path(gbarecomp_seam::exe_dir(args)) / "bios.cfg").string());
    }
    if (path.empty()) {
        std::fprintf(stderr, "[klonoa_heroes] Retail BIOS required: select it in the launcher or pass --bios.\n");
        return 1;
    }
    gba::GbaBios bios;
    std::string error;
    if (!bios.load_from_file(path, gba::GbaBios::kExpectedSha1, &error)) {
        std::fprintf(stderr, "[klonoa_heroes] BIOS identity rejected: %s\n", error.c_str());
        return 1;
    }
    if (rom_path.empty()) {
        rom_path = gbarecomp_seam::read_single_line(
            (std::filesystem::path(gbarecomp_seam::exe_dir(args)) / "rom.cfg").string());
    }
    constexpr std::size_t kExpectedRomSize = 16777216;
    std::ifstream rom(rom_path, std::ios::binary | std::ios::ate);
    if (!rom || rom.tellg() != static_cast<std::streamoff>(kExpectedRomSize)) {
        std::fprintf(stderr, "[klonoa_heroes] Expected the 16 MiB Japan AK7J ROM; select it in the launcher or pass --rom.\n");
        return 1;
    }
    std::vector<std::uint8_t> bytes(kExpectedRomSize);
    rom.seekg(0);
    rom.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    if (!rom || gba::sha1(bytes.data(), bytes.size()).hex() != options.builtin_rom_sha1) {
        std::fprintf(stderr, "[klonoa_heroes] ROM SHA-1 mismatch; expected %s.\n", options.builtin_rom_sha1);
        return 1;
    }
    args.emplace_back("--rom");
    args.emplace_back(rom_path);
    args.emplace_back("--bios");
    args.emplace_back(path);
    args.emplace_back("--rom-sha1");
    args.emplace_back(options.builtin_rom_sha1);
    return 0;
}
