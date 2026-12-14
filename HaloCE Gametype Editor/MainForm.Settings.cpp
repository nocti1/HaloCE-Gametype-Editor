// settings, theme, registry and update-link handlers.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

System::Void MainForm::UpdateBanner() {
        switch (iUserTheme) {
        case 0: {
            label_name->Image = LoadPngResource(IDB_BT1);
            banner->BackgroundImage = LoadPngResource(IDB_BB1);
            label_info->Image = LoadPngResource(IDB_BI1);
            break;
            }
        case 1:
            label_name->Image = LoadPngResource(IDB_BT2);
            banner->BackgroundImage = LoadPngResource(IDB_BB2);
            label_info->Image = LoadPngResource(IDB_BI2);
            break;
        case 2:
            label_name->Image = LoadPngResource(IDB_BT3);
            banner->BackgroundImage = LoadPngResource(IDB_BB3);
            label_info->Image = LoadPngResource(IDB_BI3);
            break;
        case 3:
            label_name->Image = LoadPngResource(IDB_BT4);
            banner->BackgroundImage = LoadPngResource(IDB_BB4);
            label_info->Image = LoadPngResource(IDB_BI4);
            break;
        case 4:
            label_name->Image = LoadPngResource(IDB_BT5);
            banner->BackgroundImage = LoadPngResource(IDB_BB5);
            label_info->Image = LoadPngResource(IDB_BI5);
            break;
        case 5:
            label_name->Image = LoadPngResource(IDB_BT6);
            banner->BackgroundImage = LoadPngResource(IDB_BB6);
            label_info->Image = LoadPngResource(IDB_BI6);
            break;
        case 6:
            label_name->Image = LoadPngResource(IDB_BT7);
            banner->BackgroundImage = LoadPngResource(IDB_BB7);
            label_info->Image = LoadPngResource(IDB_BI7);
            break;
        }
    }

System::Void MainForm::combo_theme_indexchanged(System::Object^ sender, System::EventArgs^ e) {
    iUserTheme = combo_theme->SelectedIndex;
    UpdateBanner();
    SettingsStore::SetInt("UserTheme", iUserTheme);
    DebugLog::Info("Settings") << "Theme set to " << iUserTheme << " (" << Utf8(combo_theme->Text) << ").";
}

System::Void MainForm::check_debug_changed(System::Object^ sender, System::EventArgs^ e) {
    bDebug = check_debug->Checked;

    if (bDebug) {
        if (!bDebugPrompted) {
            DebugLog::Info("Settings") << "Debug console turned on. It will open the next time the program starts.";
            using namespace InfoBox;
            CustomInfoBox^ infoBox = gcnew CustomInfoBox();
            infoBox->StartPosition = FormStartPosition::CenterParent; // Center the dialog
            infoBox->Owner = this; // Set the owner to your main form
            using namespace System;
            using namespace System::Collections::Generic;
            using namespace System::Windows::Forms;
            infoBox->SetTitle("Debug console");
            infoBox->SetMessage("The debug console has been enabled, it will appear next time the application starts.");
            infoBox->SetWidth(352);
            infoBox->SetIcon("Information");
            if (infoBox->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
            }
            bDebugPrompted = true;
        }
        else {
            ShowConsole();
            DebugLog::Info("Settings") << "Debug console turned on.";
        }
    }
    else {
        if (bDebugPrompted) {
            DebugLog::Info("Settings") << "Debug console turned off. This window stays open for now, and will not open the next time the program starts.";
            bDebugPrompted = false;
        }
    }

    SettingsStore::SetInt("ShowDebugConsole", bDebug ? 1 : 0);
}

System::Void MainForm::check_zeroextrabytes_changed(System::Object^ sender, System::EventArgs^ e) {
    bZeroExtraBytes = check_zeroextrabytes->Checked;
    SettingsStore::SetInt("ZeroExtraBytes", bZeroExtraBytes ? 1 : 0);
    DebugLog::Info("Settings") << "Zero extra bytes turned " << (bZeroExtraBytes ? "on: a saved file is the gametype followed by zeros." : "off: a saved file keeps the bytes it already had after the gametype.");
}

System::Void MainForm::combo_backup_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
    switch (combo_backup->SelectedIndex) {
    case 0:
        iBackupIndex = 1;
        break;
    case 1:
        iBackupIndex = 2;
        break;
    case 2:
        iBackupIndex = 0;
        break;
    }

    SettingsStore::SetInt("BackupSetting", iBackupIndex);
    DebugLog::Info("Settings") << "Backup setting set to " << iBackupIndex << " (" << Utf8(combo_backup->Text) << ").";
}

namespace {
    System::String^ GameName(int iGame) {
        return (iGame == 1) ? "Halo Combat Evolved" : "Halo Custom Edition";
    }
}

// Creates the "Game" dropdown above the Advanced list. A gametype is for Halo
// Custom Edition until one is opened or the dropdown is changed.
System::Void MainForm::CreateGameControls() {
    if (combo_gametypegame != nullptr) {
        return;
    }
    iGametypeGame = 0;
    bUpdatingGame = true;

    // Make room above the Advanced list for the gametype's own game.
    const int iRowHeight = 27;
    label_gametypegame = gcnew System::Windows::Forms::Label();
    label_gametypegame->AutoSize = true;
    label_gametypegame->Text = "Game:";
    label_gametypegame->Location = System::Drawing::Point(list_properties->Left - 3, list_properties->Top + 4);
    combo_gametypegame = gcnew System::Windows::Forms::ComboBox();
    combo_gametypegame->Location = System::Drawing::Point(list_properties->Left + 40, list_properties->Top);
    combo_gametypegame->Size = System::Drawing::Size(150, 21);
    combo_gametypegame->Items->AddRange(gcnew cli::array<System::Object^>(2) { GameName(0), GameName(1) });
    combo_gametypegame->SelectedIndex = iGametypeGame;
    combo_gametypegame->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_gametypegame_changed);
    list_properties->Top += iRowHeight;
    list_properties->Height -= iRowHeight;
    list_properties->Parent->Controls->Add(label_gametypegame);
    list_properties->Parent->Controls->Add(combo_gametypegame);

    bUpdatingGame = false;
}

// Sets which game the gametype being edited is saved for. The settings themselves
// are the same for both games; what changes is where they are stored in the file,
// so the Offset column is refreshed and the next save writes that game's layout.
System::Void MainForm::SetGametypeGame(int iGame) {
    iGametypeGame = (iGame == 1) ? 1 : 0;
    if (combo_gametypegame != nullptr && combo_gametypegame->SelectedIndex != iGametypeGame) {
        bUpdatingGame = true;
        combo_gametypegame->SelectedIndex = iGametypeGame;
        bUpdatingGame = false;
    }
    if (list_properties->Columns->Count > 4) {
        UpdateOffsetColumn();
    }
    DebugLog::Info("File") << "Gametype is for " << Utf8(GameName(iGametypeGame)) << "; it will be saved in that game's layout.";
}

System::Void MainForm::combo_gametypegame_changed(System::Object^ sender, System::EventArgs^ e) {
    if (!bUpdatingGame && combo_gametypegame->SelectedIndex >= 0) {
        SetGametypeGame(combo_gametypegame->SelectedIndex);
    }
}

System::Void MainForm::label_update_click(System::Object^ sender, System::EventArgs^ e) {
    if (bUpdateAvailable) {
        System::Diagnostics::Process::Start("https://github.com/nocti1/HaloCE-Gametype-Editor/releases/latest");
    }
    else {
        System::Diagnostics::Process::Start("https://github.com/nocti1/HaloCE-Gametype-Editor");
    }
}

}
