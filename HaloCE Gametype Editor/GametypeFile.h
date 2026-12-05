#pragma once

#include "Structs.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace HaloCEGametypeEditor {

    // Binary gametype file operations. This class has no dependency on the UI.
    class GametypeFile
    {
    public:
        // A blam.lst holds ONE gametype at the start of a fixed-size (8192 byte) file; the rest is padding.
        // Read returns that single gametype and, optionally, the complete file bytes so Write can keep them.
        static bool Read(const std::filesystem::path& filename, std::vector<Gametype>& gametypes,
                         std::vector<unsigned char>* rawFile = nullptr);
        // Writes gametypes[0].
        //  zeroExtraBytes = true : builds a fresh standard-size file (record + zeroed padding); rawFile is ignored.
        //  zeroExtraBytes = false: writes the record over the start of rawFile (as returned by Read) and keeps
        //                        every other byte of the original file exactly as it was.
        static bool Write(const std::filesystem::path& filename, const std::vector<Gametype>& gametypes,
                          const std::vector<unsigned char>& rawFile, bool zeroExtraBytes);
        static bool Backup(const std::filesystem::path& filePath, int backupMode);

        static std::uint32_t CalculateCRC(const Gametype& gametype);
        static std::uint8_t GetVehicleValue(std::uint32_t value, std::uint8_t index);
        static std::uint32_t SetVehicleValue(
            std::uint32_t setting,
            std::uint8_t vehicleSet,
            std::uint8_t hogs,
            std::uint8_t ghosts,
            std::uint8_t tanks,
            std::uint8_t rocketHogs,
            std::uint8_t banshees,
            std::uint8_t turrets);

    private:
        static std::uint32_t Crc32(const void* data, std::size_t size);
    };
}
