#include "GametypeFile.h"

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
    std::cout << "Reading blam.lst" << std::endl;

    gametypes.clear();
    if (rawFile != nullptr) {
        rawFile->clear();
    }

    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open the binary file." << std::endl;
        return false;
    }

    std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    if (bytes.size() < sizeof(Gametype)) {
        std::cerr << "File is too small to contain a gametype." << std::endl;
        return false;
    }

    Gametype gametype{};
    std::memcpy(&gametype, bytes.data(), sizeof(Gametype));
    gametypes.push_back(gametype);

    std::cout << "File size " << bytes.size() << " bytes; gametype record " << sizeof(Gametype)
              << " bytes (the rest of the file is kept as-is)." << std::endl;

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
        std::cerr << "Failed to open blam.lst for writing." << std::endl;
        return false;
    }

    outputFile.write(reinterpret_cast<const char*>(output.data()), static_cast<std::streamsize>(output.size()));
    outputFile.close();
    return outputFile.good();
}

bool GametypeFile::Backup(const std::filesystem::path& filePath, int backupMode) {
    if (backupMode == 0)
        return true;

    std::filesystem::path backupPath = filePath;
    backupPath += L".bak";
    std::error_code error;

    if (backupMode == 1) {
        if (std::filesystem::exists(backupPath, error)) {
            std::cout << "Not backing up gametype first because a backup already exists." << std::endl;
            return true;
        }
    }
    else if (backupMode == 2) {
        if (std::filesystem::exists(backupPath, error)) {
            std::filesystem::remove(backupPath, error);
            if (error) {
                std::cerr << "Error deleting old backup file: " << error.message() << std::endl;
            }
            else {
                std::cout << "Old backup file deleted successfully." << std::endl;
            }
        }
    }
    else {
        return true;
    }

    std::filesystem::rename(filePath, backupPath, error);
    if (error) {
        std::cerr << "Error backing up gametype: " << error.message() << std::endl;
        return false;
    }

    std::cout << "Gametype backed up." << std::endl;
    return true;
}

std::uint32_t GametypeFile::CalculateCRC(const Gametype& gametype) {
    return Crc32(&gametype, offsetof(Gametype, NewCRC));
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

    setting &= ~7u;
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
