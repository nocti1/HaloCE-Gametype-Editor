#pragma once

namespace HaloCEGametypeEditor {

    // All persistent application settings live here. The UI reads and writes
    // values through this class instead of talking to the registry directly.
    public ref class SettingsStore abstract sealed
    {
    public:
        static System::String^ RegistryPath();
        static void EnsureCreated();
        static void BeginSession();

        static int GetInt(System::String^ name, int defaultValue);
        static void SetInt(System::String^ name, int value);

        static System::String^ GetString(System::String^ name, System::String^ defaultValue);
        static void SetString(System::String^ name, System::String^ value);

        static int IncrementInt(System::String^ name);

    private:
        static void UpdateLastRun();
    };
}
