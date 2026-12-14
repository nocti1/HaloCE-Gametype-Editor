#pragma once

#include <cstdint>
#include <filesystem>
#include <ios>
#include <sstream>
#include <string>

// The debug console. Every line has the same layout and colours:
//
//   12:34:56.789  INFO   File      Wrote 8192 bytes to C:\...\blam.lst
//
// The time is dark grey; the level, category and message take the colour of
// the level: DEBUG grey, INFO cyan, WARN yellow, ERROR red.
//
// Lines are written like a stream and end when the statement does:
//
//   DebugLog::Info("File") << "Wrote " << size << " bytes to " << path;
//
// Lines written before the console window exists are kept and shown when it
// opens. Every line also goes to the debugger's output window.
// std::string is taken to hold UTF-8, as it does everywhere in this project.
namespace DebugLog {

    enum class Level {
        Debug,   // detail that is only useful when following what the program did
        Info,    // something happened
        Warning, // something is wrong but the program carries on as normal
        Error,   // something failed
    };

    void Write(Level level, const char* category, const std::string& message);

    // Call once the console window exists. Shows the lines written so far.
    void ConsoleOpened();

    std::string ToUtf8(const std::wstring& text);
    // "0x0000BEEF"
    std::string Hex(std::uint32_t value);

    class Line {
    public:
        Line(Level level, const char* category) : level_(level), category_(category) {
            stream_ << std::boolalpha; // bool is written as true or false
        }
        Line(const Line&) = delete;
        Line& operator=(const Line&) = delete;
        ~Line() { Write(level_, category_, stream_.str()); }

        // By value, so that a field of a managed class (which cannot be passed by
        // native reference) can be written directly.
        template <typename T>
        Line& operator<<(T value) { stream_ << value; return *this; }
        Line& operator<<(const std::string& value) { stream_ << value; return *this; }
        Line& operator<<(const char* value) { stream_ << (value != nullptr ? value : "(null)"); return *this; }
        Line& operator<<(const std::wstring& value) { stream_ << ToUtf8(value); return *this; }
        Line& operator<<(const std::filesystem::path& value) { stream_ << ToUtf8(value.wstring()); return *this; }

    private:
        Level level_;
        const char* category_;
        std::ostringstream stream_;
    };

    inline Line Debug(const char* category) { return Line(Level::Debug, category); }
    inline Line Info(const char* category) { return Line(Level::Info, category); }
    inline Line Warning(const char* category) { return Line(Level::Warning, category); }
    inline Line Error(const char* category) { return Line(Level::Error, category); }
}
