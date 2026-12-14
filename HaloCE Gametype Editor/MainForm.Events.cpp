// miscellaneous form and UI event handlers.
#include "MainForm.h"
#include "PropertyOffsets.h"

#pragma comment(lib, "gdi32.lib") // AddFontResourceExW

namespace HaloCEGametypeEditor {

void MainForm::ShowConsole() {
        AllocConsole();
        AttachConsole(GetCurrentProcessId());
        freopen("CON", "w", stdout);
        freopen("CON", "w", stderr);
        SetConsoleTitle(L"Debug console");
        DebugLog::ConsoleOpened(); // shows everything written since the program started
    }

// The first lines of the debug console: what is running and where it keeps its files.
// Worth including when reporting a problem.
void MainForm::LogStartupInformation() {
        DebugLog::Info("App") << "HaloCE Gametype Editor v" << Utf8(SCurrentVersion);
        try {
            DebugLog::Debug("App") << "Program: " << Utf8(System::Reflection::Assembly::GetExecutingAssembly()->Location);
            // Environment::OSVersion reports Windows 8 for a program without a
            // Windows 10 manifest, so the build number comes from the registry.
            System::Object^ build = Microsoft::Win32::Registry::GetValue("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "CurrentBuild", nullptr);
            DebugLog::Debug("App") << "Windows build " << (build != nullptr ? Utf8(build->ToString()) : std::string("unknown"))
                                   << (System::Environment::Is64BitOperatingSystem ? " (64-bit)" : " (32-bit)") << ", .NET runtime " << Utf8(System::Environment::Version->ToString()) << ".";
        }
        catch (Exception^ ex) {
            DebugLog::Warning("App") << "Unable to read the program or Windows details: " << Utf8(ex->Message);
        }
        DebugLog::Debug("App") << "Network library: " << curl_version();
        DebugLog::Debug("App") << "Data folder: " << GetTempDirectoryPath();
        DebugLog::Debug("App") << "Settings: HKCU\\" << Utf8(SettingsStore::RegistryPath());
    }

void MainForm::HideConsole() {
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
        //FreeConsole();
    }

System::Void MainForm::timer_caret_tick(System::Object^ sender, System::EventArgs^ e) {
        if (label_name->Text->EndsWith("|")) {
            label_name->Text = label_name->Text->Substring(0, label_name->Text->Length - 1);
        } else {
            label_name->Text = label_name->Text + "|";
        }
    }

System::Void MainForm::button_close_Click(System::Object^ sender, System::EventArgs^ e) {
		System::Windows::Forms::Application::Exit();
	}

System::Void MainForm::groupBox1_Enter(System::Object^ sender, System::EventArgs^ e) {
}

System::Void MainForm::MainForm_Load(System::Object^ sender, System::EventArgs^ e) {
    if (bDebug) {
        ShowConsole();
    } else {
        HideConsole();
    }
    tab_file->SelectedIndex = -1;
    CreateGameOptionControls();
    WireTypedValueBoxes();
    CreateGameControls();
    
    UpdateBanner();
    label_info->Text = "HaloCE Gametype Editor\nv" + SCurrentVersion + "\n\nmade by noctilucent";

    if (!bUpdatesThread) {
        bUpdatesThread = true;
        timer_updatecheck->Start();
    }

    // Offset column of the Advanced list: where each property is stored in blam.lst.
    // It is added last so the existing sub item indexes stay the same, and is
    // shown as the first column.
    // A property that only uses part of a field shows its bits in brackets,
    // e.g. "0x60 (0-3)" is bits 0 to 3 of the field at 0x60.
    System::Windows::Forms::ColumnHeader^ offsetColumn = list_properties->Columns->Add("Offset", 72);
    offsetColumn->DisplayIndex = 0;
    UpdateOffsetColumn();
    SortPropertyRows();

    System::String^ SFontPath = SaveResource("Interstate-Bold.ttf", sFontInterstateBold);

    // Put the built-in style sheet for the details pages, and the two images it
    // uses, in the program's data folder, so the pages are styled by this build's
    // own copies. A newer style sheet downloaded from GitHub replaces the built-in
    // one later (see CheckForUpdateResponse).
    cli::array<System::String^>^ detailsFiles = gcnew cli::array<System::String^>(3) { "Style.css", "BarLeft.png", "BarRight.png" };
    System::String^ SDataDirectory = gcnew System::String(GetTempDirectoryPath().c_str());
    for each (System::String^ SDetailsFile in detailsFiles) {
        try {
            System::IO::Stream^ resourceStream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream(SDetailsFile);
            if (resourceStream != nullptr && !String::IsNullOrEmpty(SDataDirectory)) {
                System::IO::FileStream^ file = System::IO::File::Create(System::IO::Path::Combine(SDataDirectory, SDetailsFile));
                resourceStream->CopyTo(file);
                file->Close();
                resourceStream->Close();
                DebugLog::Debug("Details") << "Copied the built-in " << Utf8(SDetailsFile) << " to the data folder.";
            }
            else if (resourceStream == nullptr) {
                DebugLog::Error("Details") << "The built-in " << Utf8(SDetailsFile) << " is missing from the program; the details pages may not look right.";
            }
            else {
                DebugLog::Error("Details") << "Unable to copy the built-in " << Utf8(SDetailsFile) << ": there is no data folder.";
            }
        }
        catch (Exception^ ex) {
            DebugLog::Error("Details") << "Unable to copy the built-in " << Utf8(SDetailsFile) << " to the data folder: " << Utf8(ex->Message);
        }
    }

    if (!String::IsNullOrEmpty(SFontPath)) {
        pfc->AddFontFile(SFontPath);
        // Also make the font available to this program only, so the details box
        // (which cannot load a .ttf from its style sheet) can use it by name.
        AddFontResourceExW(ConvertSystemStringToWString(SFontPath).c_str(), FR_PRIVATE, nullptr);
    }
    if (pfc->Families->Length == 0) {
        DebugLog::Warning("App") << "The Interstate-Bold font could not be loaded; the default font is used instead.";
    }

    if (pfc->Families->Length > 0) {
        if (label_name->Font->FontFamily->Name != "Interstate-Bold") {
            label_name->Font = gcnew Drawing::Font(pfc->Families[0], 16, FontStyle::Regular);
        }
        if (label_info->Font->FontFamily->Name != "Interstate-Bold") {
            label_info->Font = gcnew Drawing::Font(pfc->Families[0], 20, FontStyle::Regular);
        }
    }
}

}
