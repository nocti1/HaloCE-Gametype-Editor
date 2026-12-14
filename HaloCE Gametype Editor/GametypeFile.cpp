#include "GametypeFile.h"
#include "DebugLog.h"

#include <cstdio>
#include <cstring>
#include <iterator>
#include <vector>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {

    constexpr std::array<std::uint32_t, 256> MakeCrcTable() {
        std::array<std::uint32_t, 256> table{};
        for (std::uint32_t n = 0; n < 256; ++n) {
            std::uint32_t c = n;
            for (int k = 0; k < 8; ++k) {
                if (c & 1)
                    c = std::uint32_t{ 0xedb88320 } ^ (c >> 1);
                else
                    c >>= 1;
            }
            table[n] = c;
        }
        return table;
    }

    constexpr auto CrcTable = MakeCrcTable();

    constexpr std::size_t kGametypeFileSize = 8192;

}

namespace HaloCEGametypeEditor {

bool GametypeFile::Read(const std::filesystem::path& filename, std::vector<Gametype>& gametypes,
                        std::vector<unsigned char>* rawFile) {
    gametypes.clear();
    if (rawFile != nullptr) {
        rawFile->clear();
    }

    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        DebugLog::Error("File") << "Unable to open " << filename << " for reading. It may be missing, in use by another application, or not accessible.";
        return false;
    }

    std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (bytes.size() < sizeof(Gametype)) {
        DebugLog::Error("File") << filename << " is " << bytes.size() << " bytes, which is too small to hold a gametype (" << sizeof(Gametype) << " bytes).";
        return false;
    }

    Gametype gametype{};
    std::memcpy(&gametype, bytes.data(), sizeof(Gametype));
    gametypes.push_back(gametype);

    DebugLog::Info("File") << "Read " << filename << ": " << bytes.size() << " bytes, of which the first " << sizeof(Gametype)
                           << " are the gametype" << (bytes.size() == kGametypeFileSize ? "." : " (Halo's own files are 8192 bytes).");

    if (rawFile != nullptr) {
        *rawFile = std::move(bytes);
    }
    return true;
}

bool GametypeFile::Write(const std::filesystem::path& filename, const std::vector<Gametype>& gametypes,
                         const std::vector<unsigned char>& rawFile, bool zeroExtraBytes) {
    if (gametypes.empty()) {
        return false;
    }

    std::vector<unsigned char> output;
    if (zeroExtraBytes) {
        // Halo's own files are exactly 8192 bytes: one gametype followed by unused space. Start from zeros.
        output.assign(kGametypeFileSize, 0);
    }
    else {
        // Keep everything that is already in the file; only the gametype record is replaced.
        output = rawFile;
        if (output.size() < sizeof(Gametype)) {
            output.resize(sizeof(Gametype), 0);
        }
    }
    std::memcpy(output.data(), &gametypes[0], sizeof(Gametype));

    std::ofstream outputFile(filename, std::ios::binary | std::ios::trunc);
    if (!outputFile.is_open()) {
        DebugLog::Error("File") << "Unable to open " << filename << " for writing. It may be in use by another application, or not accessible.";
        return false;
    }

    outputFile.write(reinterpret_cast<const char*>(output.data()), static_cast<std::streamsize>(output.size()));
    outputFile.close();
    if (!outputFile.good()) {
        DebugLog::Error("File") << "Writing " << output.size() << " bytes to " << filename << " failed. The file may be incomplete.";
        return false;
    }

    DebugLog::Info("File") << "Wrote " << output.size() << " bytes to " << filename
                           << (zeroExtraBytes ? " (gametype followed by zeros)." : " (gametype followed by the bytes the file already had).");
    return true;
}

bool GametypeFile::Backup(const std::filesystem::path& filePath, int backupMode) {
    if (backupMode == 0) {
        return true;
    }

    std::filesystem::path backupPath = filePath;
    backupPath += L".bak";
    std::error_code error;

    if (backupMode == 1) {
        if (std::filesystem::exists(backupPath, error)) {
            DebugLog::Info("File") << "Not backing up: " << backupPath << " already exists, and the backup setting keeps the first backup.";
            return true;
        }
    }
    else if (backupMode == 2) {
        if (std::filesystem::exists(backupPath, error)) {
            std::filesystem::remove(backupPath, error);
            if (error) {
                DebugLog::Error("File") << "Unable to delete the old backup " << backupPath << ": " << error.message();
            }
            else {
                DebugLog::Debug("File") << "Deleted the old backup " << backupPath << ".";
            }
        }
    }
    else {
        DebugLog::Warning("File") << "Unknown backup setting " << backupMode << "; not backing up " << filePath << ".";
        return true;
    }

    std::filesystem::rename(filePath, backupPath, error);
    if (error) {
        DebugLog::Error("File") << "Unable to back up " << filePath << " to " << backupPath << ": " << error.message();
        return false;
    }

    DebugLog::Info("File") << "Backed up: renamed " << filePath << " to " << backupPath << ".";
    return true;
}

std::uint32_t GametypeFile::CalculateCRC(const Gametype& gametype) {
    return Crc32(&gametype, offsetof(Gametype, CRC));
}

namespace {
    // The gametype-specific settings: where they start for each game, and how many
    // bytes Combat Evolved has for them (0x7C up to its checksum at 0x98).
    constexpr std::size_t kCombatEvolvedSettings = offsetof(Gametype, CombatEvolvedModeSettings);
    constexpr std::size_t kCombatEvolvedSettingsSize = offsetof(Gametype, CombatEvolvedCRC) - kCombatEvolvedSettings;
    constexpr std::size_t kCustomEditionSettings = offsetof(Gametype, GtMod1);

    bool AnyNonZero(const unsigned char* bytes, std::size_t from, std::size_t to) {
        for (std::size_t i = from; i < to; ++i) {
            if (bytes[i] != 0) {
                return true;
            }
        }
        return false;
    }
}

GameVersion GametypeFile::DetectVersion(const Gametype& record, GameVersion fallback, bool* crcValid) {
    const bool customEditionCrc = Crc32(&record, offsetof(Gametype, CRC)) == record.CRC;
    const bool combatEvolvedCrc = Crc32(&record, offsetof(Gametype, CombatEvolvedCRC)) == record.CombatEvolvedCRC;
    if (crcValid != nullptr) {
        *crcValid = customEditionCrc || combatEvolvedCrc;
    }
    // A Custom Edition checksum that is right and not zero settles it. That also
    // covers files that carry the settings and a checksum for both games.
    if (customEditionCrc && record.CRC != 0) {
        return GameVersion::CustomEdition;
    }
    // Combat Evolved comes before a Custom Edition checksum of zero. With this
    // checksum, a record whose Combat Evolved checksum is right and which is empty
    // after it also passes the Custom Edition check with a stored checksum of zero
    // (the checksum of data followed by its own checksum is zero, and stays zero
    // over the empty bytes).
    if (combatEvolvedCrc) {
        return GameVersion::CombatEvolved;
    }
    if (customEditionCrc) {
        return GameVersion::CustomEdition;
    }

    // Neither checksum is right (an edited or damaged file). Custom Edition leaves
    // 0x7C to 0x9B empty, so data from 0x9C onwards means Custom Edition, and data
    // only in 0x7C to 0x9B means Combat Evolved.
    const auto* bytes = reinterpret_cast<const unsigned char*>(&record);
    if (AnyNonZero(bytes, kCustomEditionSettings, sizeof(Gametype))) {
        return GameVersion::CustomEdition;
    }
    if (AnyNonZero(bytes, kCombatEvolvedSettings, kCustomEditionSettings)) {
        return GameVersion::CombatEvolved;
    }
    return fallback;
}

void GametypeFile::FromCombatEvolved(Gametype& gametype) {
    auto* bytes = reinterpret_cast<unsigned char*>(&gametype);
    std::memset(bytes + kCustomEditionSettings, 0, sizeof(Gametype) - kCustomEditionSettings);
    std::memcpy(bytes + kCustomEditionSettings, bytes + kCombatEvolvedSettings, kCombatEvolvedSettingsSize);
    std::memset(bytes + kCombatEvolvedSettings, 0, kCustomEditionSettings - kCombatEvolvedSettings);
}

void GametypeFile::PrepareForWrite(Gametype& gametype, GameVersion version, const Gametype* original) {
    auto* bytes = reinterpret_cast<unsigned char*>(&gametype);
    if (version == GameVersion::CombatEvolved) {
        std::memcpy(bytes + kCombatEvolvedSettings, bytes + kCustomEditionSettings, kCombatEvolvedSettingsSize);
        gametype.CombatEvolvedCRC = Crc32(&gametype, offsetof(Gametype, CombatEvolvedCRC));
        // Combat Evolved does not use anything after its checksum.
        if (original != nullptr) {
            std::memcpy(bytes + kCustomEditionSettings, reinterpret_cast<const unsigned char*>(original) + kCustomEditionSettings,
                        sizeof(Gametype) - kCustomEditionSettings);
        }
        else {
            std::memset(bytes + kCustomEditionSettings, 0, sizeof(Gametype) - kCustomEditionSettings);
        }
    }
    else {
        // 0x7C to 0x9B is unused by Custom Edition: keep what the file had there.
        if (original != nullptr) {
            std::memcpy(bytes + kCombatEvolvedSettings, reinterpret_cast<const unsigned char*>(original) + kCombatEvolvedSettings,
                        kCustomEditionSettings - kCombatEvolvedSettings);
        }
        gametype.CRC = Crc32(&gametype, offsetof(Gametype, CRC));
    }
}

std::uint32_t GametypeFile::Crc32(const void* data, std::size_t size) {
    const auto* bytes = static_cast<const unsigned char*>(data);
    std::uint32_t crc = 0xFFFFFFFFu;

    for (std::size_t i = 0; i < size; ++i) {
        crc = CrcTable[(crc ^ bytes[i]) & 0xff] ^ (crc >> 8);
    }

    return crc;
}

std::uint8_t GametypeFile::GetVehicleValue(std::uint32_t value, std::uint8_t index) {
    switch (index) {
    case 0: return static_cast<std::uint8_t>(value & 7);
    case 1: return static_cast<std::uint8_t>((value & 14) >> 1);
    case 2: return static_cast<std::uint8_t>((value & 112) >> 4);
    case 3: return static_cast<std::uint8_t>((value & 896) >> 7);
    case 4: return static_cast<std::uint8_t>((value & 7168) >> 10);
    case 5: return static_cast<std::uint8_t>((value & 57344) >> 13);
    case 6: return static_cast<std::uint8_t>((value & 458752) >> 16);
    case 7: return static_cast<std::uint8_t>((value & 3670016) >> 19);
    default: return 0;
    }
}

std::uint32_t GametypeFile::SetVehicleValue(
    std::uint32_t setting,
    std::uint8_t vehicleSet,
    std::uint8_t hogs,
    std::uint8_t ghosts,
    std::uint8_t tanks,
    std::uint8_t rocketHogs,
    std::uint8_t banshees,
    std::uint8_t turrets) {

    // Each value is limited to the bits it has in the field (4 for the vehicle
    // set, 3 for each count), so a value that is too big cannot spill into the next one.
    if (vehicleSet > 15) vehicleSet = 15;
    if (hogs > 7) hogs = 7;
    if (ghosts > 7) ghosts = 7;
    if (tanks > 7) tanks = 7;
    if (rocketHogs > 7) rocketHogs = 7;
    if (banshees > 7) banshees = 7;
    if (turrets > 7) turrets = 7;

    setting &= ~15u;
    setting |= static_cast<std::uint32_t>(vehicleSet);

    setting &= ~112u;
    setting |= static_cast<std::uint32_t>(hogs) << 4;

    setting &= ~896u;
    setting |= static_cast<std::uint32_t>(ghosts) << 7;

    setting &= ~7168u;
    setting |= static_cast<std::uint32_t>(tanks) << 10;

    setting &= ~57344u;
    setting |= static_cast<std::uint32_t>(rocketHogs) << 13;

    setting &= ~458752u;
    setting |= static_cast<std::uint32_t>(banshees) << 16;

    setting &= ~3670016u;
    setting |= static_cast<std::uint32_t>(turrets) << 19;

    return setting;
}

}
