#pragma once
#include "SysIncludes.h"
#include "DebugLog.h"

#include <array>
#include <cstdint>
#include <iterator>
#include <string_view>

// UTF-8 aware conversions (std::string in this project always holds UTF-8).
inline System::String^ ConvertStdStringToSystemString(const std::string& stdString) {
    if (stdString.empty())
        return System::String::Empty;

    array<System::Byte>^ bytes = gcnew array<System::Byte>(static_cast<int>(stdString.size()));
    pin_ptr<System::Byte> pinned = &bytes[0];
    memcpy(pinned, stdString.data(), stdString.size());
    return System::Text::Encoding::UTF8->GetString(bytes);
}

inline std::string ConvertSystemStringToStdString(System::String^ systemString) {
    if (systemString == nullptr || systemString->Length == 0)
        return "";

    array<System::Byte>^ bytes = System::Text::Encoding::UTF8->GetBytes(systemString);
    if (bytes->Length == 0)
        return "";
    pin_ptr<System::Byte> pinned = &bytes[0];
    return std::string(reinterpret_cast<const char*>(static_cast<System::Byte*>(pinned)), bytes->Length);
}

// Short name for the conversion above, for writing a System::String to the debug console.
inline std::string Utf8(System::String^ systemString) {
    return ConvertSystemStringToStdString(systemString);
}

// Full Unicode conversion for file system paths.
inline std::wstring ConvertSystemStringToWString(System::String^ systemString) {
    if (systemString == nullptr || systemString->Length == 0)
        return std::wstring();

    pin_ptr<const wchar_t> wch = PtrToStringChars(systemString);
    return std::wstring(wch, systemString->Length);
}

// The application's own version (from the executable's version resource).
// The third number is left out when it is zero: "1.1", but "1.1.2".
inline System::String^ GetApplicationVersion() {
    try {
        System::Diagnostics::FileVersionInfo^ info = System::Diagnostics::FileVersionInfo::GetVersionInfo(
            System::Reflection::Assembly::GetExecutingAssembly()->Location);
        if (info->FileBuildPart == 0) {
            return System::String::Format("{0}.{1}", info->FileMajorPart, info->FileMinorPart);
        }
        return System::String::Format("{0}.{1}.{2}", info->FileMajorPart, info->FileMinorPart, info->FileBuildPart);
    }
    catch (System::Exception^) {
        return "0.0.0";
    }
}

// Trim from start (in place)
static inline void ltrim(std::string& s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](int ch) {
        return !std::isspace(ch);
        }));
}

// Trim from end (in place)
static inline void rtrim(std::string& s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](int ch) {
        return !std::isspace(ch);
        }).base(), s.end());
}

// Trim from both ends (in place)
static inline void trim(std::string& s) {
    ltrim(s);
    rtrim(s);
}

inline bool FileExists(const std::string& filePath) {
    return std::filesystem::exists(filePath);
}

// The folder the program keeps its working files in (the details style sheet, its
// images and the font): %LocalAppData%\noctilucent\HaloCE Gametype Editor, created on
// demand. If %LocalAppData% is not set, the same folders under the temp directory
// are used. Empty path on failure.
inline std::filesystem::path GetTempDirectoryPath() {
    std::error_code error;
    std::filesystem::path tempPath;

    wchar_t* localAppData = nullptr;
    size_t length = 0;
    if (_wdupenv_s(&localAppData, &length, L"LOCALAPPDATA") == 0 && localAppData != nullptr && localAppData[0] != L'\0') {
        tempPath = localAppData;
    }
    if (localAppData != nullptr) {
        free(localAppData);
    }

    if (tempPath.empty()) {
        tempPath = std::filesystem::temp_directory_path(error);
        if (error) {
            DebugLog::Error("App") << "Unable to find a data folder: %LocalAppData% is not set and the temp folder is unavailable (" << error.message() << ").";
            return std::filesystem::path();
        }
    }

    tempPath /= L"noctilucent";
    tempPath /= L"HaloCE Gametype Editor";

    std::filesystem::create_directories(tempPath, error); // fine if it already exists
    if (!std::filesystem::is_directory(tempPath, error)) {
        DebugLog::Error("App") << "Unable to create the data folder " << tempPath << ".";
        return std::filesystem::path();
    }

    return tempPath;
}

// UTF-8 form of the temp directory (no trailing slash); empty on failure.
inline std::string GetTempFilePath() {
    const std::filesystem::path tempPath = GetTempDirectoryPath();
    if (tempPath.empty())
        return "";
    return ConvertSystemStringToStdString(gcnew System::String(tempPath.c_str()));
}

// Writes a base64 resource into the temp directory (once) and returns its path, or nullptr on failure.
inline System::String^ SaveResource(std::string sName, std::string sResourceBase64) {
    using namespace System;
    const std::filesystem::path directory = GetTempDirectoryPath();
    if (directory.empty()) {
        DebugLog::Error("App") << "Unable to extract " << sName << ": there is no data folder.";
        return nullptr;
    }

    const std::filesystem::path path = directory / ConvertSystemStringToWString(ConvertStdStringToSystemString(sName));
    System::String^ SPath = gcnew System::String(path.c_str());

    std::error_code error;
    if (!std::filesystem::exists(path, error)) {
        try {
            array<Byte>^ bytes = Convert::FromBase64String(ConvertStdStringToSystemString(sResourceBase64));
            System::IO::File::WriteAllBytes(SPath, bytes);
            DebugLog::Info("App") << "Extracted " << sName << " to " << path << " (" << bytes->Length << " bytes).";
        }
        catch (Exception^ ex) {
            DebugLog::Error("App") << "Unable to extract " << sName << " to " << path << ": " << Utf8(ex->Message);
            return nullptr;
        }
    }
    return SPath;
}

inline System::Drawing::Bitmap^ LoadPngResource(int iResource) {
    // Find the resource
    HRSRC hResource = FindResource(nullptr, MAKEINTRESOURCE(iResource), L"PNG");
    if (hResource == nullptr) {
        // Resource not found
        return nullptr;
    }

    // Load the resource
    DWORD imageSize = SizeofResource(nullptr, hResource);
    HGLOBAL hGlobal = LoadResource(nullptr, hResource);
    LPVOID lpResourceData = LockResource(hGlobal);

    // Copy resource data to managed array
    array<System::Byte>^ managedResourceData = gcnew array<System::Byte>(imageSize);
    pin_ptr<System::Byte> pinnedResourceData = &managedResourceData[0];
    memcpy(pinnedResourceData, lpResourceData, imageSize);

    // Create a MemoryStream from the data
    System::IO::MemoryStream^ memoryStream = gcnew System::IO::MemoryStream(managedResourceData);

    // Create a Bitmap from the MemoryStream
    System::Drawing::Bitmap^ bitmap = gcnew System::Drawing::Bitmap(memoryStream);

    // Clean up resources
    FreeResource(hGlobal);

    return bitmap;
}
