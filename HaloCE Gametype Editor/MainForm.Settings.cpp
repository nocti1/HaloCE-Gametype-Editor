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
    std::cout << "Succesfully updated iUserTheme in registry key: " << iUserTheme << std::endl;
}

System::Void MainForm::check_debug_changed(System::Object^ sender, System::EventArgs^ e) {
    bDebug = check_debug->Checked;

    if (bDebug) {
        if (!bDebugPrompted) {
            std::cout << "You must restart the application in order for the debug console to appear." << std::endl;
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
        }
    }
    else {
        if (bDebugPrompted) {
            std::cout << "Debug console has been disabled, the console will not open next time the application starts. :)" << std::endl;
            bDebugPrompted = false;
        }
    }

    SettingsStore::SetInt("ShowDebugConsole", bDebug ? 1 : 0);
    std::cout << "Succesfully updated ShowDebugConsole in registry key: " << bDebug << std::endl;
}

System::Void MainForm::check_zeroextrabytes_changed(System::Object^ sender, System::EventArgs^ e) {
    bZeroExtraBytes = check_zeroextrabytes->Checked;
    SettingsStore::SetInt("ZeroExtraBytes", bZeroExtraBytes ? 1 : 0);
    std::cout << "Succesfully updated ZeroExtraBytes in registry key: " << bZeroExtraBytes << std::endl;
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
    std::cout << "Succesfully updated BackupSetting in registry key: " << iBackupIndex << std::endl;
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
