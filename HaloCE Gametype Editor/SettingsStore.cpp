#include "SettingsStore.h"

#include <iostream>

using namespace System;
using namespace Microsoft::Win32;

namespace HaloCEGametypeEditor {

String^ SettingsStore::RegistryPath() {
    return "SOFTWARE\\noctilucent\\HaloCE Gametype Editor";
}

void SettingsStore::EnsureCreated() {
    try {
        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), true);

        if (key == nullptr) {
            key = Registry::CurrentUser->CreateSubKey(RegistryPath());
            if (key == nullptr) {
                std::cerr << "Error creating configuration registry key." << std::endl;
                return;
            }

            String^ now = DateTime::Now.ToString();
            key->SetValue("UserTheme", 0, RegistryValueKind::DWord);
            key->SetValue("BackupSetting", 1, RegistryValueKind::DWord);
            key->SetValue("ZeroExtraBytes", 1, RegistryValueKind::DWord);
            key->SetValue("UpdateNotify", 1, RegistryValueKind::DWord);
            key->SetValue("UpdateNotifyCount", 0, RegistryValueKind::DWord);
            key->SetValue("OpenCount", 1, RegistryValueKind::DWord);
            key->SetValue("SaveCount", 0, RegistryValueKind::DWord);
            key->SetValue("LoadCount", 0, RegistryValueKind::DWord);
            key->SetValue("ShowDebugConsole", 0, RegistryValueKind::DWord);
            key->SetValue("FirstRun", now, RegistryValueKind::String);
            key->SetValue("LastRun", now, RegistryValueKind::String);
            key->SetValue("InformationURL", "https://github.com/nocti1/HaloCE-Gametype-Editor", RegistryValueKind::String);
            key->Close();

            std::cout << "Successfully saved user configuration to registry." << std::endl;
            return;
        }

        // The key exists, but older versions may not have written every value.
        if (key->GetValue("UserTheme") == nullptr)
            key->SetValue("UserTheme", 0, RegistryValueKind::DWord);
        if (key->GetValue("BackupSetting") == nullptr)
            key->SetValue("BackupSetting", 1, RegistryValueKind::DWord);
        if (key->GetValue("ZeroExtraBytes") == nullptr)
            key->SetValue("ZeroExtraBytes", 1, RegistryValueKind::DWord);
        if (key->GetValue("UpdateNotify") == nullptr)
            key->SetValue("UpdateNotify", 1, RegistryValueKind::DWord);
        if (key->GetValue("UpdateNotifyCount") == nullptr)
            key->SetValue("UpdateNotifyCount", 0, RegistryValueKind::DWord);
        if (key->GetValue("OpenCount") == nullptr)
            key->SetValue("OpenCount", 1, RegistryValueKind::DWord);
        if (key->GetValue("SaveCount") == nullptr)
            key->SetValue("SaveCount", 0, RegistryValueKind::DWord);
        if (key->GetValue("LoadCount") == nullptr)
            key->SetValue("LoadCount", 0, RegistryValueKind::DWord);
        if (key->GetValue("ShowDebugConsole") == nullptr)
            key->SetValue("ShowDebugConsole", 0, RegistryValueKind::DWord);
        if (key->GetValue("FirstRun") == nullptr)
            key->SetValue("FirstRun", DateTime::Now.ToString(), RegistryValueKind::String);
        if (key->GetValue("LastRun") == nullptr)
            key->SetValue("LastRun", DateTime::Now.ToString(), RegistryValueKind::String);
        if (key->GetValue("InformationURL") == nullptr)
            key->SetValue("InformationURL", "https://github.com/nocti1/HaloCE-Gametype-Editor", RegistryValueKind::String);

        key->Close();
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while creating configuration registry key." << std::endl;
    }
}

void SettingsStore::BeginSession() {
    EnsureCreated();
    UpdateLastRun();
    IncrementInt("OpenCount");
}

void SettingsStore::UpdateLastRun() {
    try {
        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), true);
        if (key != nullptr) {
            key->SetValue("LastRun", DateTime::Now.ToString(), RegistryValueKind::String);
            key->Close();
        }
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while updating LastRun in the registry." << std::endl;
    }
}

int SettingsStore::GetInt(String^ name, int defaultValue) {
    try {
        EnsureCreated();

        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), false);
        if (key == nullptr)
            return defaultValue;

        Object^ value = key->GetValue(name);
        key->Close();

        if (value != nullptr && value->GetType() == Int32::typeid)
            return safe_cast<int>(value);

        return defaultValue;
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while reading a setting from the registry." << std::endl;
        return defaultValue;
    }
}

void SettingsStore::SetInt(String^ name, int value) {
    try {
        EnsureCreated();

        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), true);
        if (key != nullptr) {
            key->SetValue(name, value, RegistryValueKind::DWord);
            key->Close();
        }
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while writing a setting to the registry." << std::endl;
    }
}

String^ SettingsStore::GetString(String^ name, String^ defaultValue) {
    try {
        EnsureCreated();

        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), false);
        if (key == nullptr)
            return defaultValue;

        Object^ value = key->GetValue(name);
        key->Close();

        if (value != nullptr && value->GetType() == String::typeid)
            return safe_cast<String^>(value);

        return defaultValue;
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while reading a setting from the registry." << std::endl;
        return defaultValue;
    }
}

void SettingsStore::SetString(String^ name, String^ value) {
    try {
        EnsureCreated();

        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), true);
        if (key != nullptr) {
            key->SetValue(name, value, RegistryValueKind::String);
            key->Close();
        }
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while writing a setting to the registry." << std::endl;
    }
}

int SettingsStore::IncrementInt(String^ name) {
    try {
        EnsureCreated();

        RegistryKey^ key = Registry::CurrentUser->OpenSubKey(RegistryPath(), true);
        if (key == nullptr)
            return 1;

        Object^ value = key->GetValue(name);
        int current = 0;
        if (value != nullptr && value->GetType() == Int32::typeid)
            current = safe_cast<int>(value);

        int next = current + 1;
        key->SetValue(name, next, RegistryValueKind::DWord);
        key->Close();
        return next;
    }
    catch (Exception^ ex) {
        std::cerr << "Exception while incrementing a setting in the registry." << std::endl;
        return 0;
    }
}

}
