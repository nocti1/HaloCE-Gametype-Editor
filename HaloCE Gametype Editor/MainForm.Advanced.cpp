// Advanced tab list view handlers.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

System::Void MainForm::list_properties_indexchanged(System::Object^ sender, System::EventArgs^ e) {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    // Create a list to store the selected indices
    List<int>^ selectedIndices = gcnew List<int>();

    // Iterate through the selected indices and add them to the list
    for each (int index in list_properties->SelectedIndices) {
        // Make sure the index is within the valid range
        if (index >= 0 && index < list_properties->Items->Count) {
            // Set focus to the second column of the selected row
            iDetailsPage = index;
            if (bGitHubReachable) {
                bBrowserReady = true;
            }
            else {
                // Access the embedded resource
                System::IO::Stream^ htmlStream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream("details_" + index + ".html");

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
                    MessageBox::Show("Failed to load embedded HTML resource.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
        break;
    }
}

System::Void MainForm::list_properties_doubleclick(System::Object^ sender, System::EventArgs^ e) {
    using namespace InputForm;
    CustomInputDialogForm^ inputDialog = gcnew CustomInputDialogForm();

    inputDialog->StartPosition = FormStartPosition::CenterParent; // Center the dialog
    inputDialog->Owner = this; // Set the owner to your main form
    // Create a list to store the selected indices
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    List<int>^ selectedIndices = gcnew List<int>();
    for each (int index in list_properties->SelectedIndices) {
        inputDialog->SetTitle("Update property: " + list_properties->Items[index]->SubItems[0]->Text);
        inputDialog->SetPrompt(list_properties->Items[index]->SubItems[3]->Text);
        inputDialog->SetInputValue(list_properties->Items[index]->SubItems[1]->Text);
        break;
    }   

    if (inputDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
        String^ newValue = inputDialog->InputValue;

        // Do something with the entered value
        if (!String::IsNullOrEmpty(newValue)) {
            // Create a list to store the selected indices
            List<int>^ selectedIndices = gcnew List<int>();
            
            // Iterate through the selected indices and add them to the list
            for each (int index in list_properties->SelectedIndices) {
                // Make sure the index is within the valid range
                if (index >= 0 && index < list_properties->Items->Count) {
                    if (list_properties->Items->Count > index) {
                        Gametype g = {};
                        switch (index) {
                        case 0:
                            SetName(newValue);
                            break;
                        case 1: {
                            std::string sGameMode;
                            for (int i = 0; i < newValue->Length; i++) {
                                sGameMode += (char)newValue[i];
                            }

                            SetInt(0, std::stoi(sGameMode));
                            break;
                        }
                        case 2: {
                            std::string sScoreLimit;
                            for (int i = 0; i < newValue->Length; i++) {
                                sScoreLimit += (char)newValue[i];
                            }

                            SetInt(1, std::stoi(sScoreLimit));
                            break;
                        }
                        case 3: {
                            std::string sTimeLimit;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTimeLimit += (char)newValue[i];
                            }

                            SetInt(2, std::stoi(sTimeLimit));
                            break;
                        }
                        case 4: {
                            std::string sModifier1;
                            for (int i = 0; i < newValue->Length; i++) {
                                sModifier1 += (char)newValue[i];
                            }

                            SetInt(3, std::stoi(sModifier1));
                            break;
                        }
                        case 5: {
                            std::string sModifier2;
                            for (int i = 0; i < newValue->Length; i++) {
                                sModifier2 += (char)newValue[i];
                            }

                            SetInt(4, std::stoi(sModifier2));
                            break;
                        }
                        case 6: {
                            std::string sModifier3;
                            for (int i = 0; i < newValue->Length; i++) {
                                sModifier3 += (char)newValue[i];
                            }

                            SetInt(5, std::stoi(sModifier3));
                            break;
                        }
                        case 7: {
                            std::string sModifier4;
                            for (int i = 0; i < newValue->Length; i++) {
                                sModifier4 += (char)newValue[i];
                            }

                            SetInt(6, std::stoi(sModifier4));
                            break;
                        }
                        case 8: {
                            std::string sModifier5;
                            for (int i = 0; i < newValue->Length; i++) {
                                sModifier5 += (char)newValue[i];
                            }

                            SetInt(7, std::stoi(sModifier5));
                            break;
                        }
                        case 9: {
                            std::string sTeamPlay;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeamPlay += (char)newValue[i];
                            }

                            SetInt(8, std::stoi(sTeamPlay));
                            break;
                        }
                        case 10: {
                            std::string sAutoTeamBalance;
                            for (int i = 0; i < newValue->Length; i++) {
                                sAutoTeamBalance += (char)newValue[i];
                            }

                            SetInt(9, std::stoi(sAutoTeamBalance));
                            break;
                        }
                        case 11: {
                            std::string sFriendlyFire;
                            for (int i = 0; i < newValue->Length; i++) {
                                sFriendlyFire += (char)newValue[i];
                            }

                            SetInt(10, std::stoi(sFriendlyFire));
                            break;
                        }
                        case 12: {
                            std::string sFriendlyFirePenalty;
                            for (int i = 0; i < newValue->Length; i++) {
                                sFriendlyFirePenalty += (char)newValue[i];
                            }

                            SetInt(11, std::stoi(sFriendlyFirePenalty));
                            break;
                        }
                        case 13: {
                            std::string sNumberOfLives;
                            for (int i = 0; i < newValue->Length; i++) {
                                sNumberOfLives += (char)newValue[i];
                            }

                            SetInt(12, std::stoi(sNumberOfLives));
                            break;
                        }
                        case 14: {
                            std::string sRespawnTime;
                            for (int i = 0; i < newValue->Length; i++) {
                                sRespawnTime += (char)newValue[i];
                            }

                            SetInt(13, std::stoi(sRespawnTime));
                            break;
                        }
                        case 15: {
                            std::string sRespawnTimeGrowth;
                            for (int i = 0; i < newValue->Length; i++) {
                                sRespawnTimeGrowth += (char)newValue[i];
                            }

                            SetInt(14, std::stoi(sRespawnTimeGrowth));
                            break;
                        }
                        case 16: {
                            std::string sSuicidePenalty;
                            for (int i = 0; i < newValue->Length; i++) {
                                sSuicidePenalty += (char)newValue[i];
                            }

                            SetInt(15, std::stoi(sSuicidePenalty));
                            break;
                        }
                        case 17: {
                            std::string sHealth;
                            for (int i = 0; i < newValue->Length; i++) {
                                sHealth += (char)newValue[i];
                            }

                            SetFloat(0, sHealth);
                            break;
                        }
                        case 18: {
                            std::string sShields;
                            for (int i = 0; i < newValue->Length; i++) {
                                sShields += (char)newValue[i];
                            }

                            SetInt(16, std::stoi(sShields));
                            break;
                        }
                        case 19: {
                            std::string sOddManOut;
                            for (int i = 0; i < newValue->Length; i++) {
                                sOddManOut += (char)newValue[i];
                            }

                            SetInt(17, std::stoi(sOddManOut));
                            break;
                        }
                        case 20: {
                            std::string sInvisible;
                            for (int i = 0; i < newValue->Length; i++) {
                                sInvisible += (char)newValue[i];
                            }

                            SetInt(18, std::stoi(sInvisible));
                            break;
                        }
                        case 21: {
                            std::string sWeaponSet;
                            for (int i = 0; i < newValue->Length; i++) {
                                sWeaponSet += (char)newValue[i];
                            }

                            SetInt(19, std::stoi(sWeaponSet));
                            break;
                        }
                        case 22: {
                            std::string sStartingEquipment;
                            for (int i = 0; i < newValue->Length; i++) {
                                sStartingEquipment += (char)newValue[i];
                            }

                            SetInt(20, std::stoi(sStartingEquipment));
                            break;
                        }
                        case 23: {
                            std::string sInfiniteGrenades;
                            for (int i = 0; i < newValue->Length; i++) {
                                sInfiniteGrenades += (char)newValue[i];
                            }

                            SetInt(21, std::stoi(sInfiniteGrenades));
                            break;
                        }
                        case 24: {
                            std::string sVehicleRespawnTime;
                            for (int i = 0; i < newValue->Length; i++) {
                                sVehicleRespawnTime += (char)newValue[i];
                            }

                            SetInt(22, std::stoi(sVehicleRespawnTime));
                            break;
                        }
                        case 25: {
                            std::string sTeam0VehicleSet;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0VehicleSet += (char)newValue[i];
                            }

                            SetInt(23, std::stoi(sTeam0VehicleSet));
                            break;
                        }
                        case 26: {
                            std::string sTeam0Warthogs;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0Warthogs += (char)newValue[i];
                            }

                            SetInt(24, std::stoi(sTeam0Warthogs));
                            break;
                        }
                        case 27: {
                            std::string sTeam0Ghosts;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0Ghosts += (char)newValue[i];
                            }

                            SetInt(25, std::stoi(sTeam0Ghosts));
                            break;
                        }
                        case 28: {
                            std::string sTeam0Scorpions;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0Scorpions += (char)newValue[i];
                            }

                            SetInt(26, std::stoi(sTeam0Scorpions));
                            break;
                        }
                        case 29: {
                            std::string sTeam0RocketHogs;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0RocketHogs += (char)newValue[i];
                            }

                            SetInt(27, std::stoi(sTeam0RocketHogs));
                            break;
                        }
                        case 30: {
                            std::string sTeam0Banshees;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0Banshees += (char)newValue[i];
                            }

                            SetInt(28, std::stoi(sTeam0Banshees));
                            break;
                        }
                        case 31: {
                            std::string sTeam0GunTurrets;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam0GunTurrets += (char)newValue[i];
                            }

                            SetInt(29, std::stoi(sTeam0GunTurrets));
                            break;
                        }
                        case 32: {
                            std::string sTeam1VehicleSet;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1VehicleSet += (char)newValue[i];
                            }

                            SetInt(30, std::stoi(sTeam1VehicleSet));
                            break;
                        }
                        case 33: {
                            std::string sTeam1Warthogs;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1Warthogs += (char)newValue[i];
                            }

                            SetInt(31, std::stoi(sTeam1Warthogs));
                            break;
                        }
                        case 34: {
                            std::string sTeam1Ghosts;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1Ghosts += (char)newValue[i];
                            }

                            SetInt(32, std::stoi(sTeam1Ghosts));
                            break;
                        }
                        case 35: {
                            std::string sTeam1Scorpions;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1Scorpions += (char)newValue[i];
                            }

                            SetInt(33, std::stoi(sTeam1Scorpions));
                            break;
                        }
                        case 36: {
                            std::string sTeam1RocketHogs;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1RocketHogs += (char)newValue[i];
                            }

                            SetInt(34, std::stoi(sTeam1RocketHogs));
                            break;
                        }
                        case 37: {
                            std::string sTeam1Banshees;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1Banshees += (char)newValue[i];
                            }

                            SetInt(35, std::stoi(sTeam1Banshees));
                            break;
                        }
                        case 38: {
                            std::string sTeam1GunTurrets;
                            for (int i = 0; i < newValue->Length; i++) {
                                sTeam1GunTurrets += (char)newValue[i];
                            }

                            SetInt(36, std::stoi(sTeam1GunTurrets));
                            break;
                        }
                        case 39: {
                            std::string sObjectivesIndicator;
                            for (int i = 0; i < newValue->Length; i++) {
                                sObjectivesIndicator += (char)newValue[i];
                            }

                            SetInt(37, std::stoi(sObjectivesIndicator));
                            break;
                        }
                        case 40: {
                            std::string sMotionTracker;
                            for (int i = 0; i < newValue->Length; i++) {
                                sMotionTracker += (char)newValue[i];
                            }

                            SetInt(38, std::stoi(sMotionTracker));
                            break;
                        }
                        case 41: {
                            std::string sPlayersOnTracker;
                            for (int i = 0; i < newValue->Length; i++) {
                                sPlayersOnTracker += (char)newValue[i];
                            }

                            SetInt(39, std::stoi(sPlayersOnTracker));
                            break;
                        }
                        case 42: {
                            std::string sFriendIndicators;
                            for (int i = 0; i < newValue->Length; i++) {
                                sFriendIndicators += (char)newValue[i];
                            }

                            SetInt(40, std::stoi(sFriendIndicators));
                            break;
                        }
                        }
                    }
                }
                break;
            }
        }
    }
}

System::Void MainForm::list_properties_keydown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
    if (e->KeyCode == Keys::Enter) {
        list_properties_doubleclick(sender, e);
    }
}

}
