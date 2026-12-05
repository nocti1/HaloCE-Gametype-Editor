// update checking and details browser logic.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

System::Void MainForm::timer_updatecheck_tick(System::Object^ sender, System::EventArgs^ e) {
        std::cout << "Checking for updates..." << std::endl;
        timer_updatecheck->Stop();
        CheckForUpdateResponse();

        if (bUpdateNotify && bUpdateAvailable) {
            std::cout << "Notifying user a new update is available." << std::endl;
            const int storedNotifyCount = SettingsStore::IncrementInt("UpdateNotifyCount");
            iUpdateNotifyCount = (storedNotifyCount > 0) ? storedNotifyCount : iUpdateNotifyCount + 1;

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
                }
            }
        }
    }

System::Void MainForm::timer_browser_tick(System::Object^ sender, System::EventArgs^ e) {
        if (bBrowserReady) {
            std::string htmlCode = UpdateService::FetchDetailsPage(iDetailsPage);
            size_t pos = 0;
            const std::string oldString = "style.css";
            const std::string newString = GetTempFilePath() + "\\style.css";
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

    UpdateService::CheckResult result = UpdateService::Check(ConvertSystemStringToStdString(SCurrentVersion), bDebug);

    if (!result.succeeded) {
        label_update->Image = LoadPngResource(IDB_IUF);
    }
    else {
        SLatestVersion = ConvertStdStringToSystemString(result.latestVersion);

        if (result.updateAvailable) {
            label_update->Image = LoadPngResource(IDB_IUA);
            bUpdateAvailable = true;
        }
        else {
            label_update->Image = LoadPngResource(IDB_IUU);
        }

        bGitHubReachable = true;

        // Only replace the cached style sheet when the download actually produced content.
        const std::string sCSS = UpdateService::FetchStyleSheet();
        const std::filesystem::path tempDirectory = GetTempDirectoryPath();
        if (sCSS.empty()) {
            std::cerr << "Style sheet download returned nothing; keeping the existing one." << std::endl;
        }
        else if (tempDirectory.empty()) {
            std::cerr << "Error saving updated style sheet: no temp directory." << std::endl;
        }
        else {
            std::ofstream outFile(tempDirectory / L"style.css", std::ios::binary | std::ios::trunc);
            if (outFile.is_open()) {
                outFile << sCSS;
                outFile.close();
                std::cout << "Saved updated style sheet." << std::endl;
            }
            else {
                std::cerr << "Error saving updated style sheet!" << std::endl;
            }
        }
    }

    bUpdatesChecked = true;
}

System::Void MainForm::tab_main_indexchanged(System::Object^ sender, System::EventArgs^ e) {
    UpdateBanner();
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
                iDetailsPage = 1337;
                bBrowserReady = true;
            }
            else {
                // Access the embedded resource
                System::IO::Stream^ htmlStream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream("details__.html");

                // Check if the stream is not null
                if (htmlStream != nullptr) {
                    // Read the content of the stream
                    StreamReader^ reader = gcnew StreamReader(htmlStream);
                    String^ ShtmlContent = reader->ReadToEnd();

                    std::string shtmlContent = ConvertSystemStringToStdString(ShtmlContent);
                    size_t pos = 0;
                    const std::string oldString = "style.css";
                    const std::string newString = GetTempFilePath() + "\\style.css";
                    while ((pos = shtmlContent.find(oldString, pos)) != std::string::npos) {
                        shtmlContent.replace(pos, oldString.length(), newString);
                        pos += newString.length();
                    }
                    // Load the HTML content into the WebBrowser control
                    browser_details->DocumentText = ConvertStdStringToSystemString(shtmlContent);
                }
                else {
                    // Handle the case where the resource stream is null
                    std::cout << "Failed to load embedded HTML resource." << std::endl;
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
