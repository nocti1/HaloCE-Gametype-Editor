#include "DebugLog.h"

#include <Windows.h>

#include <cstdio>
#include <deque>

namespace {

    struct Entry {
        DebugLog::Level level;
        std::string category;
        std::string message;
        SYSTEMTIME time;
    };

    // Lines written before the console opened. Only the newest are kept.
    constexpr std::size_t kMaxPending = 1000;
    std::deque<Entry>& Pending() {
        static std::deque<Entry> pending;
        return pending;
    }

    HANDLE console = INVALID_HANDLE_VALUE;

    constexpr WORD kColourTime = FOREGROUND_INTENSITY;                  // dark grey
    constexpr WORD kColourDefault = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    WORD LevelColour(DebugLog::Level level) {
        switch (level) {
        case DebugLog::Level::Debug:   return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;                        // grey
        case DebugLog::Level::Warning: return FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN;                   // yellow
        case DebugLog::Level::Error:   return FOREGROUND_INTENSITY | FOREGROUND_RED;                                      // red
        default:                       return FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE;                  // cyan
        }
    }

    const char* LevelName(DebugLog::Level level) {
        switch (level) {
        case DebugLog::Level::Debug:   return "DEBUG";
        case DebugLog::Level::Warning: return "WARN ";
        case DebugLog::Level::Error:   return "ERROR";
        default:                       return "INFO ";
        }
    }

    std::wstring ToWide(const std::string& text) {
        if (text.empty()) {
            return std::wstring();
        }
        const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
        std::wstring wide(static_cast<std::size_t>(length > 0 ? length : 0), L'\0');
        if (length > 0) {
            MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), length);
        }
        return wide;
    }

    void WriteColoured(WORD colour, const std::string& text) {
        const std::wstring wide = ToWide(text);
        DWORD written = 0;
        SetConsoleTextAttribute(console, colour);
        WriteConsoleW(console, wide.data(), static_cast<DWORD>(wide.size()), &written, nullptr);
    }

    std::string TimeText(const SYSTEMTIME& time) {
        char text[16];
        std::snprintf(text, sizeof(text), "%02u:%02u:%02u.%03u", static_cast<unsigned>(time.wHour), static_cast<unsigned>(time.wMinute),
                      static_cast<unsigned>(time.wSecond), static_cast<unsigned>(time.wMilliseconds));
        return text;
    }

    std::string CategoryText(const std::string& category) {
        std::string text = category;
        if (text.size() < 8) {
            text.append(8 - text.size(), ' ');
        }
        return text;
    }

    // A message of several lines is written as several lines, each with the full prefix.
    template <typename LineFunction>
    void ForEachLine(const std::string& message, LineFunction function) {
        std::size_t start = 0;
        while (start <= message.size()) {
            std::size_t end = message.find('\n', start);
            if (end == std::string::npos) {
                end = message.size();
            }
            std::string line = message.substr(start, end - start);
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty() || start == 0) {
                function(line);
            }
            start = end + 1;
        }
    }

    void Print(const Entry& entry) {
        if (console == INVALID_HANDLE_VALUE) {
            return;
        }
        const WORD colour = LevelColour(entry.level);
        ForEachLine(entry.message, [&](const std::string& line) {
            WriteColoured(kColourTime, TimeText(entry.time) + "  ");
            WriteColoured(colour, std::string(LevelName(entry.level)) + "  " + CategoryText(entry.category) + "  " + line);
            WriteColoured(kColourDefault, "\n");
        });
    }

}

namespace DebugLog {

void Write(Level level, const char* category, const std::string& message) {
    Entry entry;
    entry.level = level;
    entry.category = (category != nullptr) ? category : "";
    entry.message = message;
    GetLocalTime(&entry.time);

    // Shown by Visual Studio's Output window and by tools such as DebugView,
    // whether or not the console is open.
    ForEachLine(entry.message, [&](const std::string& line) {
        const std::string text = TimeText(entry.time) + "  " + LevelName(entry.level) + "  " + CategoryText(entry.category) + "  " + line + "\n";
        OutputDebugStringW(ToWide(text).c_str());
    });

    if (console != INVALID_HANDLE_VALUE) {
        Print(entry);
        return;
    }

    std::deque<Entry>& pending = Pending();
    pending.push_back(std::move(entry));
    if (pending.size() > kMaxPending) {
        pending.pop_front();
    }
}

void ConsoleOpened() {
    if (console != INVALID_HANDLE_VALUE) {
        return;
    }
    console = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (console == INVALID_HANDLE_VALUE) {
        return;
    }

    std::deque<Entry>& pending = Pending();
    for (const Entry& entry : pending) {
        Print(entry);
    }
    pending.clear();
}

std::string ToUtf8(const std::wstring& text) {
    if (text.empty()) {
        return std::string();
    }
    const int length = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    std::string utf8(static_cast<std::size_t>(length > 0 ? length : 0), '\0');
    if (length > 0) {
        WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), utf8.data(), length, nullptr, nullptr);
    }
    return utf8;
}

std::string Hex(std::uint32_t value) {
    char text[16];
    std::snprintf(text, sizeof(text), "0x%08X", static_cast<unsigned>(value));
    return text;
}

}
