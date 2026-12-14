// update checking and details browser logic.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

System::Void MainForm::timer_updatecheck_tick(System::Object^ sender, System::EventArgs^ e) {
        timer_updatecheck->Stop();
        CheckForUpdateResponse();

        if (bUpdateAvailable && !bUpdateNotify) {
            DebugLog::Info("Update") << "Not showing the update message: it has been turned off (UpdateNotify = 0).";
        }
        if (bUpdateNotify && bUpdateAvailable) {
            const int storedNotifyCount = SettingsStore::IncrementInt("UpdateNotifyCount");
            iUpdateNotifyCount = (storedNotifyCount > 0) ? storedNotifyCount : iUpdateNotifyCount + 1;
            DebugLog::Info("Update") << "Showing the update message (shown " << iUpdateNotifyCount << (iUpdateNotifyCount == 1 ? " time" : " times") << " so far).";

            tab_main->SelectedIndex = 2;
            using namespace InfoBox;
            CustomInfoBox^ infoBox = gcnew CustomInfoBox();
            infoBox->StartPosition = FormStartPosition::CenterParent; // Center the dialog
            infoBox->Owner = this; // Set the owner to your main form
            infoBox->SetTitle("Update available!");
            infoBox->SetMessage("A new update is available!\nClick the update banner to be taken the download page.");
            infoBox->SetWidth(376);
            infoBox->SetIcon("Update");
            infoBox->SetDontShowAgainVisible(iUpdateNotifyCount >= 2);
            if (infoBox->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                if (infoBox->GetDontShowAgainChecked()) {
                    bUpdateNotify = false;
                    SettingsStore::SetInt("UpdateNotify", 0);
                    DebugLog::Info("Update") << "\"Don't show again\" was ticked: the update message will not be shown again.";
                }
            }
        }
    }

System::Void MainForm::timer_browser_tick(System::Object^ sender, System::EventArgs^ e) {
        if (bBrowserReady) {
            std::string htmlCode = UpdateService::FetchDetailsPage(iDetailsPage);
            if (htmlCode.empty()) {
                DebugLog::Warning("Details") << "Nothing to show for \"" << DetailsPageName(iDetailsPage) << "\"!!!";
            }
            size_t pos = 0;
            const std::string oldString = "Style.css";
            const std::string newString = GetTempFilePath() + "\\Style.css";
            while ((pos = htmlCode.find(oldString, pos)) != std::string::npos) {
                htmlCode.replace(pos, oldString.length(), newString);
                pos += newString.length();
            }
            browser_details->DocumentText = ConvertStdStringToSystemString(htmlCode);
            bBrowserReady = false;
        }
    }

void MainForm::CheckForUpdateResponse() {
    if (bUpdatesChecked) {
        return;
    }

    DebugLog::Info("Update") << "Checking for updates...";
    UpdateService::CheckResult result = UpdateService::Check(ConvertSystemStringToStdString(SCurrentVersion), bDebug);

    if (!result.succeeded) {
        label_update->Image = LoadPngResource(IDB_IUF);
        DebugLog::Warning("Update") << "Update check failed: " << result.error;
        DebugLog::Warning("Update") << "We won't try again until the program is restarted.";
    }
    else {
        SLatestVersion = ConvertStdStringToSystemString(result.latestVersion);

        if (result.updateAvailable) {
            label_update->Image = LoadPngResource(IDB_IUA);
            bUpdateAvailable = true;
            DebugLog::Info("Update") << "Update available: the latest release is " << result.latestVersion << " and this is v" << Utf8(SCurrentVersion) << ".";
        }
        else {
            label_update->Image = LoadPngResource(IDB_IUU);
            DebugLog::Info("Update") << "Up to date: the latest release is " << result.latestVersion << " and this is v" << Utf8(SCurrentVersion) << ".";
        }

        bGitHubReachable = true;

        // Only replace the cached style sheet when the download actually produced content.
        const std::string sCSS = UpdateService::FetchStyleSheet();
        const std::filesystem::path tempDirectory = GetTempDirectoryPath();
        if (sCSS.empty()) {
            DebugLog::Warning("Details") << "Faling back to built-in style sheet.";
        }
        else if (tempDirectory.empty()) {
            DebugLog::Error("Details") << "Unable to save the downloaded style sheet beacause the data folder is missing.";
        }
        else {
            const std::filesystem::path styleSheetPath = tempDirectory / L"Style.css";
            std::ofstream outFile(styleSheetPath, std::ios::binary | std::ios::trunc);
            if (outFile.is_open()) {
                outFile << sCSS;
                outFile.close();
                DebugLog::Info("Details") << "Saved the downloaded style sheet to " << styleSheetPath << " (" << sCSS.size() << " bytes).";
            }
            else {
                DebugLog::Error("Details") << "Unable to open " << styleSheetPath << " to save the downloaded style sheet; keeping the copy built into the program.";
            }
        }
    }

    bUpdatesChecked = true;
}

System::Void MainForm::tab_main_indexchanged(System::Object^ sender, System::EventArgs^ e) {
    UpdateBanner();
    if (tab_main->SelectedTab != nullptr) {
        DebugLog::Debug("App") << "Tab shown: " << Utf8(tab_main->SelectedTab->Text) << ".";
    }
    switch (tab_main->SelectedIndex) {
    case 0:
        label_name->Visible = true;
        timer_browser->Stop();
        break;
    case 1: {
        label_name->Visible = true;
        timer_browser->Start();
        if (!bBrowserLoaded) {
            if (bGitHubReachable) {
                iDetailsPage = kDetailsIntroPage;
                bBrowserReady = true;
            }
            else {
                // Access the embedded resource
                System::IO::Stream^ htmlStream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream(gcnew String(DetailsPageName(kDetailsIntroPage)) + ".html");

                // Check if the stream is not null
                if (htmlStream != nullptr) {
                    // Read the content of the stream
                    StreamReader^ reader = gcnew StreamReader(htmlStream);
                    String^ ShtmlContent = reader->ReadToEnd();

                    std::string shtmlContent = ConvertSystemStringToStdString(ShtmlContent);
                    size_t pos = 0;
                    const std::string oldString = "Style.css";
                    const std::string newString = GetTempFilePath() + "\\Style.css";
                    while ((pos = shtmlContent.find(oldString, pos)) != std::string::npos) {
                        shtmlContent.replace(pos, oldString.length(), newString);
                        pos += newString.length();
                    }
                    // Load the HTML content into the WebBrowser control
                    browser_details->DocumentText = ConvertStdStringToSystemString(shtmlContent);
                }
                else {
                    // Handle the case where the resource stream is null
                    DebugLog::Error("Details") << "The built-in details page \"" << DetailsPageName(kDetailsIntroPage) << "\" is missing from the program.";
                }
            }
            bBrowserLoaded = true;
        }
        break;
    }
    case 2:
        label_name->Visible = false;
        CheckForUpdateResponse();
        timer_browser->Stop();
        break;
    }
}

}
