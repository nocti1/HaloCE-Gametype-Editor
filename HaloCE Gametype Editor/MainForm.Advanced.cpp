// Advanced tab list view handlers.
#include "MainForm.h"
#include "PropertyOffsets.h"

namespace HaloCEGametypeEditor {

// The Advanced list is shown in file order (see SortPropertyRows), but the code
// refers to a row by the position it has in the designer. PropertyRow returns the
// row for that original position, wherever it is now shown.
System::Windows::Forms::ListViewItem^ MainForm::PropertyRow(int index) {
    if (propertyRows == nullptr) {
        propertyRows = gcnew cli::array<System::Windows::Forms::ListViewItem^>(list_properties->Items->Count);
        list_properties->Items->CopyTo(propertyRows, 0);
    }
    return propertyRows[index];
}

// The original position of a row; the opposite of PropertyRow.
int MainForm::PropertyIndex(System::Windows::Forms::ListViewItem^ row) {
    PropertyRow(0);
    return System::Array::IndexOf(propertyRows, row);
}

// Fills the Offset column: where each property is stored in blam.lst for the game
// the gametype is saved for. A property that only uses part of a field shows its
// bits in brackets, e.g. "0x60 (0-3)" is bits 0 to 3 of the field at 0x60.
System::Void MainForm::UpdateOffsetColumn() {
    const int iOffsetSubItem = 4; // after name, value, data type and description
    PropertyRow(0);
    for (int row = 0; row < propertyRows->Length; row++) {
        System::String^ SOffset = "";
        PropertyLocation location;
        if (GetPropertyLocation(row, location, iGametypeGame == 1)) {
            SOffset = System::String::Format("0x{0:X2}", location.offset);
            if (location.firstBit >= 0 && location.firstBit == location.lastBit) {
                SOffset += System::String::Format(" ({0})", location.firstBit);
            }
            else if (location.firstBit >= 0) {
                SOffset += System::String::Format(" ({0}-{1})", location.firstBit, location.lastBit);
            }
        }
        if (propertyRows[row]->SubItems->Count > iOffsetSubItem) {
            propertyRows[row]->SubItems[iOffsetSubItem]->Text = SOffset;
        }
        else {
            propertyRows[row]->SubItems->Add(SOffset);
        }
    }
}

// Puts the rows of the Advanced list in the order they are stored in the file:
// by offset, then by bit for properties that share a field. The group headings
// are turned off because they would split that order up.
System::Void MainForm::SortPropertyRows() {
    PropertyRow(0);
    const int iCount = propertyRows->Length;
    cli::array<int>^ keys = gcnew cli::array<int>(iCount);
    cli::array<System::Windows::Forms::ListViewItem^>^ sorted = gcnew cli::array<System::Windows::Forms::ListViewItem^>(iCount);
    for (int row = 0; row < iCount; row++) {
        PropertyLocation location;
        keys[row] = System::Int32::MaxValue; // a row without a location stays at the end
        if (GetPropertyLocation(row, location, iGametypeGame == 1)) {
            keys[row] = location.offset * 64 + (location.firstBit < 0 ? 0 : location.firstBit);
        }
        // Insertion sort, so rows with the same key keep their order.
        int position = row;
        while (position > 0 && keys[PropertyIndex(sorted[position - 1])] > keys[row]) {
            sorted[position] = sorted[position - 1];
            position--;
        }
        sorted[position] = propertyRows[row];
    }

    list_properties->BeginUpdate();
    list_properties->ShowGroups = false;
    list_properties->Items->Clear();
    list_properties->Items->AddRange(sorted);
    list_properties->EndUpdate();
}
System::Void MainForm::list_properties_indexchanged(System::Object^ sender, System::EventArgs^ e) {
    using namespace System;
    using namespace System::Collections::Generic;
    using namespace System::Windows::Forms;
    // Create a list to store the selected indices
    List<int>^ selectedIndices = gcnew List<int>();

    // Iterate through the selected indices and add them to the list
    for each (System::Windows::Forms::ListViewItem^ selectedRow in list_properties->SelectedItems) {
        int index = PropertyIndex(selectedRow); // original row number, not its position on screen
        // Make sure the index is within the valid range
        if (index >= 0 && index < list_properties->Items->Count) {
            // Set focus to the second column of the selected row
            iDetailsPage = index;
            if (bGitHubReachable) {
                bBrowserReady = true;
            }
            else {
                // Access the embedded resource
                System::IO::Stream^ htmlStream = System::Reflection::Assembly::GetExecutingAssembly()->GetManifestResourceStream(gcnew String(DetailsPageName(index)) + ".html");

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
                    DebugLog::Error("Details") << "The built-in details page \"" << DetailsPageName(index) << "\" is missing from the program.";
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
    for each (System::Windows::Forms::ListViewItem^ selectedRow in list_properties->SelectedItems) {
        int index = PropertyIndex(selectedRow); // original row number, not its position on screen
        inputDialog->SetTitle("Update property: " + PropertyRow(index)->SubItems[0]->Text);
        inputDialog->SetPrompt(PropertyRow(index)->SubItems[3]->Text);
        inputDialog->SetInputValue(PropertyRow(index)->SubItems[1]->Text);
        break;
    }   

    if (inputDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
        String^ newValue = inputDialog->InputValue;

        // Do something with the entered value
        if (!String::IsNullOrEmpty(newValue)) {
            // Create a list to store the selected indices
            List<int>^ selectedIndices = gcnew List<int>();
            
            // Iterate through the selected indices and add them to the list
            for each (System::Windows::Forms::ListViewItem^ selectedRow in list_properties->SelectedItems) {
                int index = PropertyIndex(selectedRow); // original row number, not its position on screen
                // Make sure the index is within the valid range
                if (index >= 0 && index < list_properties->Items->Count) {
                    if (list_properties->Items->Count > index) {
                        DebugLog::Debug("Property") << "Advanced list: \"" << Utf8(newValue) << "\" entered for " << Utf8(PropertyRow(index)->SubItems[0]->Text) << ".";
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
                        case 43:   // Trait with ball
                        case 44:   // Trait without ball
                        case 45:   // Ball type
                        case 46: { // Ball spawn count
                            // These rows sit two places after their SetInt index.
                            SetInt(index - 2, std::stoi(ConvertSystemStringToStdString(newValue)));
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
