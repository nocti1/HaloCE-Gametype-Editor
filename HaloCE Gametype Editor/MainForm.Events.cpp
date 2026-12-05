// miscellaneous form and UI event handlers.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

void MainForm::ShowConsole() {
        AllocConsole();
        AttachConsole(GetCurrentProcessId());
        freopen("CON", "w", stdout);
        freopen("CON", "w", stderr);
        SetConsoleTitle(L"Debug Console");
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
    
    UpdateBanner();
    label_info->Text = "HaloCE Gametype Editor\nv" + SCurrentVersion + "\n\nmade by noctilucent";

    if (!bUpdatesThread) {
        bUpdatesThread = true;
        timer_updatecheck->Start();
    }

    System::String^ SFontPath = SaveResource("Interstate-Bold.ttf", sFontInterstateBold);
    System::String^ SBarLeftPath = SaveResource("bar_left.gif", sBarLeft);
    System::String^ SBarRightPath = SaveResource("bar_right.gif", sBarRight);

    if (!String::IsNullOrEmpty(SFontPath)) {
        pfc->AddFontFile(SFontPath);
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
