// gametype property binding and property-change handlers.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

System::Void MainForm::SetName(System::String^ SName) {
        std::string sName;
        for (int i = 0; i < SName->Length; i++) {
            sName += (char)SName[i];
        }
        text_name->Text = SName;
        label_name->Text = SName;
        list_properties->Items[0]->SubItems[1]->Text = SName;

        SetConsoleTextAttribute(consoleHandle, FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << "Name updated: " << sName << std::endl;
        SetConsoleTextAttribute(consoleHandle, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    }

System::Void MainForm::SetInt(int iIndex, int iInt) {
        std::string sInt;
        System::String^ SiInt = System::Convert::ToString(static_cast<UInt32>(iInt));
        System::Windows::Forms::ComboBox^ SCombo;
        System::Windows::Forms::CheckBox^ SCheck;
        System::Windows::Forms::NumericUpDown^ SNum;
        System::Windows::Forms::ListViewItem::ListViewSubItem^ SSubItem;
        std::string sIndexName;
        std::string sGtMode;
        for (int i = 0; i < SGtMode->Length; i++) {
            sGtMode += (char)SGtMode[i];
        }

        switch (iIndex) {
        case 0:
            sIndexName = "Game Mode";
            SCombo = combo_gamemode;
            SSubItem = list_properties->Items[1]->SubItems[1];
            switch (iInt) {
            case 1:
                sInt = "Capture The Flag";
                break;
            case 2:
                sInt = "Slayer";
                break;
            case 3:
                sInt = "Oddball";
                break;
            case 4:
                sInt = "King Of The Hill";
                break;
            case 5:
                sInt = "Race";
                break;
            default:
                std::stringstream ss;
                ss << iInt;
                sInt = ss.str() + " (unknown)";
                break;
            }
            break;
        case 1:
            sIndexName = "Score Limit";
            SCombo = combo_scorelimit;
            SSubItem = list_properties->Items[2]->SubItems[1];
            if (sGtMode == "Capture The Flag") {
                switch (iInt) {
                case 1:
                    sInt = "1 Capture";
                    break;
                case 3:
                    sInt = "3 Captures";
                    break;
                case 5:
                    sInt = "5 Captures";
                    break;
                case 10:
                    sInt = "10 Captures";
                    break;
                case 15:
                    sInt = "15 Captures";
                    break;
                default:
                    std::stringstream ss;
                    ss << iInt;
                    sInt = ss.str() + " Captures (custom)";
                    break;
                }
            }
            else if (sGtMode == "Slayer") {
                switch (iInt) {
                case 5:
                    sInt = "5 Kills";
                    break;
                case 10:
                    sInt = "10 Kills";
                    break;
                case 15:
                    sInt = "15 Kills";
                    break;
                case 25:
                    sInt = "25 Kills";
                    break;
                case 50:
                    sInt = "50 Kills";
                    break;
                default:
                    std::stringstream ss;
                    ss << iInt;
                    sInt = ss.str() + " Kills (custom)";
                    break;
                }
            }
            else if (sGtMode == "Oddball" || sGtMode == "King Of The Hill") {
                switch (iInt) {
                case 1:
                    sInt = "1 Minute";
                    break;
                case 2:
                    sInt = "2 Minutes";
                    break;
                case 3:
                    sInt = "3 Minutes";
                    break;
                case 5:
                    sInt = "5 Minutes";
                    break;
                case 10:
                    sInt = "10 Minutes";
                    break;
                case 15:
                    sInt = "15 Minutes";
                    break;
                default:
                    std::stringstream ss;
                    ss << iInt;
                    sInt = ss.str() + " Minutes (custom)";
                    break;
                }
            }
            else if (sGtMode == "Race") {
                switch (iInt) {
                case 1:
                    sInt = "1 Lap";
                    break;
                case 3:
                    sInt = "3 Laps";
                    break;
                case 5:
                    sInt = "5 Laps";
                    break;
                case 10:
                    sInt = "10 Laps";
                    break;
                case 15:
                    sInt = "15 Laps";
                    break;
                case 25:
                    sInt = "25 Laps";
                    break;
                default:
                    std::stringstream ss;
                    ss << iInt;
                    sInt = ss.str() + " Laps (custom)";
                    break;
                }
            }
            break;
        case 2:
            sIndexName = "Time Limit";
            SCombo = combo_timelimit;
            SSubItem = list_properties->Items[3]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "None";
                break;
            case 18000:
                sInt = "10 Minutes";
                break;
            case 27000:
                sInt = "15 Minutes";
                break;
            case 36000:
                sInt = "20 Minutes";
                break;
            case 45000:
                sInt = "25 Minutes";
                break;
            case 54000:
                sInt = "30 Minutes";
                break;
            case 81000:
                sInt = "45 Minutes";
                break;
            default:
                std::stringstream ss;
                std::string sMessage;
                if (iInt < 1800) {
                    ss << (iInt / 30);
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Second (custom)";
                    }
                    else {
                        sInt = ss.str() + " Seconds (custom)";
                    }
                }
                else {
                    ss << (iInt / 30) / 60;
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Minute (custom)";
                    }
                    else {
                        sInt = ss.str() + " Minutes (custom)";
                    }
                }
                break;
            }
            break;
        case 3:
            sIndexName = "Modifier 1";
            SCheck = check_gtmod1;
            SSubItem = list_properties->Items[4]->SubItems[1];
            break;
        case 4:
            sIndexName = "Modifier 2";
            SCheck = check_gtmod2;
            SSubItem = list_properties->Items[5]->SubItems[1];
            break;
        case 5:
            sIndexName = "Modifier 3";
            SCheck = check_gtmod3;
            SSubItem = list_properties->Items[6]->SubItems[1];
            break;
        case 6:
            sIndexName = "Modifier 4";
            SCheck = check_gtmod4;
            SSubItem = list_properties->Items[7]->SubItems[1];
            break;
        case 7:
            sIndexName = "Modifier 5";
            SCombo = combo_gtmod5;
            SSubItem = list_properties->Items[8]->SubItems[1];
            if (sGtMode == "Capture The Flag") {
                switch (iInt) {
                case 0:
                    sInt = "Off";
                    break;
                case 1800:
                    sInt = "1 Minute";
                    break;
                case 3600:
                    sInt = "2 Minutes";
                    break;
                case 5400:
                    sInt = "3 Minutes";
                    break;
                case 9000:
                    sInt = "5 Minutes";
                    break;
                case 18000:
                    sInt = "10 Minutes";
                    break;
                }
            }
            else if (sGtMode == "Oddball") {
                switch (iInt) {
                case 0:
                    sInt = "Slow";
                    break;
                case 1:
                    sInt = "Normal";
                    break;
                case 2:
                    sInt = "Fast";
                    break;
                }
            }
            else if (sGtMode == "Race") {
                switch (iInt) {
                case 0:
                    sInt = "Minimum";
                    break;
                case 1:
                    sInt = "Maximum";
                    break;
                case 2:
                    sInt = "Sum";
                    break;
                }
            }
            break;
        case 8:
            sIndexName = "Team Play";
            SCheck = check_teamplay;
            SSubItem = list_properties->Items[9]->SubItems[1];
            break;
        case 9:
            sIndexName = "Auto team balance";
            SCheck = check_teambalance;
            SSubItem = list_properties->Items[10]->SubItems[1];
            break;
        case 10:
            sIndexName = "Friendly fire";
            SCombo = combo_friendlyfire;
            SSubItem = list_properties->Items[11]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Off";
                break;
            case 1:
                sInt = "On";
                break;
            case 2:
                sInt = "Shields Only";
                break;
            case 3:
                sInt = "Explosives Only";
                break;
            }
            break;
        case 11:
            sIndexName = "Friendly fire penalty";
            SCombo = combo_friendlyfirepenalty;
            SSubItem = list_properties->Items[12]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "None";
                break;
            case 150:
                sInt = "5 Seconds";
                break;
            case 300:
                sInt = "10 Seconds";
                break;
            case 450:
                sInt = "15 Seconds";
                break;
            default:
                std::stringstream ss;
                std::string sMessage;
                if (iInt < 1800) {
                    ss << (iInt / 30);
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Second (custom)";
                    }
                    else {
                        sInt = ss.str() + " Seconds (custom)";
                    }
                }
                else {
                    ss << (iInt / 30) / 60;
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Minute (custom)";
                    }
                    else {
                        sInt = ss.str() + " Minutes (custom)";
                    }
                }
            }
            break;
        case 12:
            sIndexName = "Number of lives";
            SCombo = combo_lives;
            SSubItem = list_properties->Items[13]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Infinite";
                break;
            case 1:
                sInt = "1";
                break;
            case 3:
                sInt = "3";
                break;
            case 5:
                sInt = "5";
                break;
            default:
                std::stringstream ss;
                ss << iInt;
                sInt = ss.str() + " (custom)";
                break;
            }
            break;
        case 13:
            sIndexName = "Respawn time";
            SCombo = combo_respawntime;
            SSubItem = list_properties->Items[14]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Instant";
                break;
            case 150:
                sInt = "5 Seconds";
                break;
            case 300:
                sInt = "10 Seconds";
                break;
            case 450:
                sInt = "15 Seconds";
                break;
            default:
                std::stringstream ss;
                std::string sMessage;
                if (iInt < 1800) {
                    ss << (iInt / 30);
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Second (custom)";
                    }
                    else {
                        sInt = ss.str() + " Seconds (custom)";
                    }
                }
                else {
                    ss << (iInt / 30) / 60;
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Minute (custom)";
                    }
                    else {
                        sInt = ss.str() + " Minutes (custom)";
                    }
                }
            }
            break;
        case 14:
            sIndexName = "Respawn time growth";
            SCombo = combo_respawntimegrowth;
            SSubItem = list_properties->Items[15]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "None";
                break;
            case 150:
                sInt = "5 Seconds";
                break;
            case 300:
                sInt = "10 Seconds";
                break;
            case 450:
                sInt = "15 Seconds";
                break;
            default:
                std::stringstream ss;
                std::string sMessage;
                if (iInt < 1800) {
                    ss << (iInt / 30);
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Second (custom)";
                    }
                    else {
                        sInt = ss.str() + " Seconds (custom)";
                    }
                }
                else {
                    ss << (iInt / 30) / 60;
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Minute (custom)";
                    }
                    else {
                        sInt = ss.str() + " Minutes (custom)";
                    }
                }
            }
            break;
        case 15:
            sIndexName = "Suicide penalty";
            SCombo = combo_suicidepenalty;
            SSubItem = list_properties->Items[16]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "None";
                break;
            case 150:
                sInt = "5 Seconds";
                break;
            case 300:
                sInt = "10 Seconds";
                break;
            case 450:
                sInt = "15 Seconds";
                break;
            default:
                std::stringstream ss;
                std::string sMessage;
                if (iInt < 1800) {
                    ss << (iInt / 30);
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Second (custom)";
                    }
                    else {
                        sInt = ss.str() + " Seconds (custom)";
                    }
                }
                else {
                    ss << (iInt / 30) / 60;
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Minute (custom)";
                    }
                    else {
                        sInt = ss.str() + " Minutes (custom)";
                    }
                }
            }
            break;
        case 16:
            sIndexName = "Shields";
            SCheck = check_shields;
            SSubItem = list_properties->Items[18]->SubItems[1];
            break;
        case 17:
            sIndexName = "Odd man out";
            SCheck = check_oddmanout;
            SSubItem = list_properties->Items[19]->SubItems[1];
            break;
        case 18:
            sIndexName = "Invisible players";
            SCheck = check_invisible;
            SSubItem = list_properties->Items[20]->SubItems[1];
            break;
        case 19:
            sIndexName = "Weapon set";
            SCombo = combo_weaponset;
            SSubItem = list_properties->Items[21]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Normal";
                break;
            case 1:
                sInt = "Pistols";
                break;
            case 2:
                sInt = "Rifles";
                break;
            case 3:
                sInt = "Plasma";
                break;
            case 4:
                sInt = "Snipers";
                break;
            case 5:
                sInt = "No Sniping";
                break;
            case 6:
                sInt = "Rockets";
                break;
            case 7:
                sInt = "Shotguns";
                break;
            case 8:
                sInt = "Short range";
                break;
            case 9:
                sInt = "Human";
                break;
            case 10:
                sInt = "Covenant";
                break;
            case 11:
                sInt = "Classic";
                break;
            case 12:
                sInt = "Heavy";
                break;
            default:
                sInt = std::to_string(iInt) + " (unknown)";
                break;
            }
            break;
        case 20:
            sIndexName = "Starting equipment";
            SCombo = combo_startingequipment;
            SSubItem = list_properties->Items[22]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Generic";
                break;
            case 1:
                sInt = "Custom";
                break;
            default:
                sInt = std::to_string(iInt) + " (unknown)";
                break;
            }
            break;
        case 21:
            sIndexName = "Infinite grenades";
            SCheck = check_infgrenades;
            SSubItem = list_properties->Items[23]->SubItems[1];
            break;
        case 22:
            sIndexName = "Vehicle respawn time";
            SCombo = combo_vehiclerespawntime;
            SSubItem = list_properties->Items[24]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Never";
                break;
            case 900:
                sInt = "30 Seconds";
                break;
            case 1800:
                sInt = "60 Seconds";
                break;
            case 2700:
                sInt = "90 Seconds";
                break;
            case 3600:
                sInt = "2 Minutes";
                break;
            case 5400:
                sInt = "3 Minutes";
                break;
            case 9000:
                sInt = "5 Minutes";
                break;
            default:
                std::stringstream ss;
                std::string sMessage;
                if (iInt < 1800) {
                    ss << (iInt / 30);
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Second (custom)";
                    }
                    else {
                        sInt = ss.str() + " Seconds (custom)";
                    }
                }
                else {
                    ss << (iInt / 30) / 60;
                    sMessage = ss.str();
                    if (sMessage == "1") {
                        sInt = ss.str() + " Minute (custom)";
                    }
                    else {
                        sInt = ss.str() + " Minutes (custom)";
                    }
                }
            }
            break;
        case 23:
            sIndexName = "Team0 vehicle set";
            SCombo = combo_redteam_vehicleset;
            SSubItem = list_properties->Items[25]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Default";
                num_redteam_warthog->Value = 4;
                num_redteam_ghost->Value = 4;
                num_redteam_scorpion->Value = 4;
                num_redteam_rockethog->Value = 4;
                num_redteam_banshee->Value = 4;
                num_redteam_gunturret->Value = 4;
                list_properties->Items[26]->SubItems[1]->Text = "4";
                list_properties->Items[27]->SubItems[1]->Text = "4";
                list_properties->Items[28]->SubItems[1]->Text = "4";
                list_properties->Items[29]->SubItems[1]->Text = "4";
                list_properties->Items[30]->SubItems[1]->Text = "4";
                list_properties->Items[31]->SubItems[1]->Text = "4";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 1:
                sInt = "None";
                num_redteam_warthog->Value = 0;
                num_redteam_ghost->Value = 0;
                num_redteam_scorpion->Value = 0;
                num_redteam_rockethog->Value = 0;
                num_redteam_banshee->Value = 0;
                num_redteam_gunturret->Value = 0;
                list_properties->Items[26]->SubItems[1]->Text = "0";
                list_properties->Items[27]->SubItems[1]->Text = "0";
                list_properties->Items[28]->SubItems[1]->Text = "0";
                list_properties->Items[29]->SubItems[1]->Text = "0";
                list_properties->Items[30]->SubItems[1]->Text = "0";
                list_properties->Items[31]->SubItems[1]->Text = "0";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 2:
                sInt = "Warthogs";
                num_redteam_warthog->Value = 4;
                num_redteam_ghost->Value = 0;
                num_redteam_scorpion->Value = 0;
                num_redteam_rockethog->Value = 0;
                num_redteam_banshee->Value = 0;
                num_redteam_gunturret->Value = 0;
                list_properties->Items[26]->SubItems[1]->Text = "4";
                list_properties->Items[27]->SubItems[1]->Text = "0";
                list_properties->Items[28]->SubItems[1]->Text = "0";
                list_properties->Items[29]->SubItems[1]->Text = "0";
                list_properties->Items[30]->SubItems[1]->Text = "0";
                list_properties->Items[31]->SubItems[1]->Text = "0";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 3:
                sInt = "Ghosts";
                num_redteam_warthog->Value = 0;
                num_redteam_ghost->Value = 4;
                num_redteam_scorpion->Value = 0;
                num_redteam_rockethog->Value = 0;
                num_redteam_banshee->Value = 0;
                num_redteam_gunturret->Value = 0;
                list_properties->Items[26]->SubItems[1]->Text = "0";
                list_properties->Items[27]->SubItems[1]->Text = "4";
                list_properties->Items[28]->SubItems[1]->Text = "0";
                list_properties->Items[29]->SubItems[1]->Text = "0";
                list_properties->Items[30]->SubItems[1]->Text = "0";
                list_properties->Items[31]->SubItems[1]->Text = "0";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 4:
                sInt = "Scorpions";
                num_redteam_warthog->Value = 0;
                num_redteam_ghost->Value = 0;
                num_redteam_scorpion->Value = 4;
                num_redteam_rockethog->Value = 0;
                num_redteam_banshee->Value = 0;
                num_redteam_gunturret->Value = 0;
                list_properties->Items[26]->SubItems[1]->Text = "0";
                list_properties->Items[27]->SubItems[1]->Text = "0";
                list_properties->Items[28]->SubItems[1]->Text = "4";
                list_properties->Items[29]->SubItems[1]->Text = "0";
                list_properties->Items[30]->SubItems[1]->Text = "0";
                list_properties->Items[31]->SubItems[1]->Text = "0";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 5:
                sInt = "Rocket Warthogs";
                num_redteam_warthog->Value = 0;
                num_redteam_ghost->Value = 0;
                num_redteam_scorpion->Value = 0;
                num_redteam_rockethog->Value = 4;
                num_redteam_banshee->Value = 0;
                num_redteam_gunturret->Value = 0;
                list_properties->Items[26]->SubItems[1]->Text = "0";
                list_properties->Items[27]->SubItems[1]->Text = "0";
                list_properties->Items[28]->SubItems[1]->Text = "0";
                list_properties->Items[29]->SubItems[1]->Text = "4";
                list_properties->Items[30]->SubItems[1]->Text = "0";
                list_properties->Items[31]->SubItems[1]->Text = "0";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 6:
                sInt = "Banshees";
                num_redteam_warthog->Value = 0;
                num_redteam_ghost->Value = 0;
                num_redteam_scorpion->Value = 0;
                num_redteam_rockethog->Value = 0;
                num_redteam_banshee->Value = 4;
                num_redteam_gunturret->Value = 0;
                list_properties->Items[26]->SubItems[1]->Text = "0";
                list_properties->Items[27]->SubItems[1]->Text = "0";
                list_properties->Items[28]->SubItems[1]->Text = "0";
                list_properties->Items[29]->SubItems[1]->Text = "0";
                list_properties->Items[30]->SubItems[1]->Text = "4";
                list_properties->Items[31]->SubItems[1]->Text = "0";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 7:
                sInt = "Gun Turrets";
                num_redteam_warthog->Value = 0;
                num_redteam_ghost->Value = 0;
                num_redteam_scorpion->Value = 0;
                num_redteam_rockethog->Value = 0;
                num_redteam_banshee->Value = 0;
                num_redteam_gunturret->Value = 4;
                list_properties->Items[26]->SubItems[1]->Text = "0";
                list_properties->Items[27]->SubItems[1]->Text = "0";
                list_properties->Items[28]->SubItems[1]->Text = "0";
                list_properties->Items[29]->SubItems[1]->Text = "0";
                list_properties->Items[30]->SubItems[1]->Text = "0";
                list_properties->Items[31]->SubItems[1]->Text = "4";
                num_redteam_warthog->Enabled = false;
                num_redteam_ghost->Enabled = false;
                num_redteam_scorpion->Enabled = false;
                num_redteam_rockethog->Enabled = false;
                num_redteam_banshee->Enabled = false;
                num_redteam_gunturret->Enabled = false;
                break;
            case 8:
                sInt = "Custom";
                num_redteam_warthog->Enabled = true;
                num_redteam_ghost->Enabled = true;
                num_redteam_scorpion->Enabled = true;
                num_redteam_rockethog->Enabled = true;
                num_redteam_banshee->Enabled = true;
                num_redteam_gunturret->Enabled = true;
                break;
            default:
                sInt = std::to_string(iInt) + " (unknown)";
                break;
            }
            break;
        case 24:
            sIndexName = "Team0 Warthogs";
            SNum = num_redteam_warthog;
            SSubItem = list_properties->Items[26]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 25:
            sIndexName = "Team0 Ghosts";
            SNum = num_redteam_ghost;
            SSubItem = list_properties->Items[27]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 26:
            sIndexName = "Team0 Scorpions";
            SNum = num_redteam_scorpion;
            SSubItem = list_properties->Items[28]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 27:
            sIndexName = "Team0 Rocket Warthogs";
            SNum = num_redteam_rockethog;
            SSubItem = list_properties->Items[29]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 28:
            sIndexName = "Team0 Banshees";
            SNum = num_redteam_banshee;
            SSubItem = list_properties->Items[30]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 29:
            sIndexName = "Team0 Gun Turrets";
            SNum = num_redteam_gunturret;
            SSubItem = list_properties->Items[31]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 30:
            sIndexName = "Team1 vehicle set";
            SCombo = combo_blueteam_vehicleset;
            SSubItem = list_properties->Items[32]->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Default";
                num_blueteam_warthog->Value = 4;
                num_blueteam_ghost->Value = 4;
                num_blueteam_scorpion->Value = 4;
                num_blueteam_rockethog->Value = 4;
                num_blueteam_banshee->Value = 4;
                num_blueteam_gunturret->Value = 4;
                list_properties->Items[33]->SubItems[1]->Text = "4";
                list_properties->Items[34]->SubItems[1]->Text = "4";
                list_properties->Items[35]->SubItems[1]->Text = "4";
                list_properties->Items[36]->SubItems[1]->Text = "4";
                list_properties->Items[37]->SubItems[1]->Text = "4";
                list_properties->Items[38]->SubItems[1]->Text = "4";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 1:
                sInt = "None";
                num_blueteam_warthog->Value = 0;
                num_blueteam_ghost->Value = 0;
                num_blueteam_scorpion->Value = 0;
                num_blueteam_rockethog->Value = 0;
                num_blueteam_banshee->Value = 0;
                num_blueteam_gunturret->Value = 0;
                list_properties->Items[33]->SubItems[1]->Text = "0";
                list_properties->Items[34]->SubItems[1]->Text = "0";
                list_properties->Items[35]->SubItems[1]->Text = "0";
                list_properties->Items[36]->SubItems[1]->Text = "0";
                list_properties->Items[37]->SubItems[1]->Text = "0";
                list_properties->Items[38]->SubItems[1]->Text = "0";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 2:
                sInt = "Warthogs";
                num_blueteam_warthog->Value = 4;
                num_blueteam_ghost->Value = 0;
                num_blueteam_scorpion->Value = 0;
                num_blueteam_rockethog->Value = 0;
                num_blueteam_banshee->Value = 0;
                num_blueteam_gunturret->Value = 0;
                list_properties->Items[33]->SubItems[1]->Text = "4";
                list_properties->Items[34]->SubItems[1]->Text = "0";
                list_properties->Items[35]->SubItems[1]->Text = "0";
                list_properties->Items[36]->SubItems[1]->Text = "0";
                list_properties->Items[37]->SubItems[1]->Text = "0";
                list_properties->Items[38]->SubItems[1]->Text = "0";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 3:
                sInt = "Ghosts";
                num_blueteam_warthog->Value = 0;
                num_blueteam_ghost->Value = 4;
                num_blueteam_scorpion->Value = 0;
                num_blueteam_rockethog->Value = 0;
                num_blueteam_banshee->Value = 0;
                num_blueteam_gunturret->Value = 0;
                list_properties->Items[33]->SubItems[1]->Text = "0";
                list_properties->Items[34]->SubItems[1]->Text = "4";
                list_properties->Items[35]->SubItems[1]->Text = "0";
                list_properties->Items[36]->SubItems[1]->Text = "0";
                list_properties->Items[37]->SubItems[1]->Text = "0";
                list_properties->Items[38]->SubItems[1]->Text = "0";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 4:
                sInt = "Scorpions";
                num_blueteam_warthog->Value = 0;
                num_blueteam_ghost->Value = 0;
                num_blueteam_scorpion->Value = 4;
                num_blueteam_rockethog->Value = 0;
                num_blueteam_banshee->Value = 0;
                num_blueteam_gunturret->Value = 0;
                list_properties->Items[33]->SubItems[1]->Text = "0";
                list_properties->Items[34]->SubItems[1]->Text = "0";
                list_properties->Items[35]->SubItems[1]->Text = "4";
                list_properties->Items[36]->SubItems[1]->Text = "0";
                list_properties->Items[37]->SubItems[1]->Text = "0";
                list_properties->Items[38]->SubItems[1]->Text = "0";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 5:
                sInt = "Rocket Warthogs";
                num_blueteam_warthog->Value = 0;
                num_blueteam_ghost->Value = 0;
                num_blueteam_scorpion->Value = 0;
                num_blueteam_rockethog->Value = 4;
                num_blueteam_banshee->Value = 0;
                num_blueteam_gunturret->Value = 0;
                list_properties->Items[33]->SubItems[1]->Text = "0";
                list_properties->Items[34]->SubItems[1]->Text = "0";
                list_properties->Items[35]->SubItems[1]->Text = "0";
                list_properties->Items[36]->SubItems[1]->Text = "4";
                list_properties->Items[37]->SubItems[1]->Text = "0";
                list_properties->Items[38]->SubItems[1]->Text = "0";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 6:
                sInt = "Banshees";
                num_blueteam_warthog->Value = 0;
                num_blueteam_ghost->Value = 0;
                num_blueteam_scorpion->Value = 0;
                num_blueteam_rockethog->Value = 0;
                num_blueteam_banshee->Value = 4;
                num_blueteam_gunturret->Value = 0;
                list_properties->Items[33]->SubItems[1]->Text = "0";
                list_properties->Items[34]->SubItems[1]->Text = "0";
                list_properties->Items[35]->SubItems[1]->Text = "0";
                list_properties->Items[36]->SubItems[1]->Text = "0";
                list_properties->Items[37]->SubItems[1]->Text = "4";
                list_properties->Items[38]->SubItems[1]->Text = "0";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 7:
                sInt = "Gun Turrets";
                num_blueteam_warthog->Value = 0;
                num_blueteam_ghost->Value = 0;
                num_blueteam_scorpion->Value = 0;
                num_blueteam_rockethog->Value = 0;
                num_blueteam_banshee->Value = 0;
                num_blueteam_gunturret->Value = 4;
                list_properties->Items[33]->SubItems[1]->Text = "0";
                list_properties->Items[34]->SubItems[1]->Text = "0";
                list_properties->Items[35]->SubItems[1]->Text = "0";
                list_properties->Items[36]->SubItems[1]->Text = "0";
                list_properties->Items[37]->SubItems[1]->Text = "0";
                list_properties->Items[38]->SubItems[1]->Text = "4";
                num_blueteam_warthog->Enabled = false;
                num_blueteam_ghost->Enabled = false;
                num_blueteam_scorpion->Enabled = false;
                num_blueteam_rockethog->Enabled = false;
                num_blueteam_banshee->Enabled = false;
                num_blueteam_gunturret->Enabled = false;
                break;
            case 8:
                sInt = "Custom";
                num_blueteam_warthog->Enabled = true;
                num_blueteam_ghost->Enabled = true;
                num_blueteam_scorpion->Enabled = true;
                num_blueteam_rockethog->Enabled = true;
                num_blueteam_banshee->Enabled = true;
                num_blueteam_gunturret->Enabled = true;
                break;
            default:
                sInt = std::to_string(iInt) + " (unknown)";
                break;
            }
            break;
        case 31:
            sIndexName = "Team1 Warthogs";
            SNum = num_blueteam_warthog;
            SSubItem = list_properties->Items[33]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 32:
            sIndexName = "Team1 Ghosts";
            SNum = num_blueteam_ghost;
            SSubItem = list_properties->Items[34]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 33:
            sIndexName = "Team1 Scorpions";
            SNum = num_blueteam_scorpion;
            SSubItem = list_properties->Items[35]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 34:
            sIndexName = "Team1 Rocket Warthogs";
            SNum = num_blueteam_rockethog;
            SSubItem = list_properties->Items[36]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 35:
            sIndexName = "Team1 Banshees";
            SNum = num_blueteam_banshee;
            SSubItem = list_properties->Items[37]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 36:
            sIndexName = "Team1 Gun Turrets";
            SNum = num_blueteam_gunturret;
            SSubItem = list_properties->Items[38]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 37:
            sIndexName = "Objectives indicator";
            SCombo = combo_objectives;
            SSubItem = list_properties->Items[39]->SubItems[1];
            sInt = std::to_string(iInt);
            switch (iInt) {
            case 0:
                sInt = "Motion Tracker";
                break;
            case 1:
                sInt = "Nav Points";
                break;
            case 2:
                sInt = "None";
                break;
            }
            break;
        case 38:
            sIndexName = "Enable motion tracker";
            SCombo = combo_radar;
            SSubItem = list_properties->Items[40]->SubItems[1];
            if (iInt == 0) {
                sInt = "No";
            } else if (iInt == 1 && list_properties->Items[41]->SubItems[1]->Text == "0") {
                sInt = "Friends";
            } else if (iInt == 1 && list_properties->Items[41]->SubItems[1]->Text == "1") {
                sInt = "All";
            }
            break;
        case 39:
            sIndexName = "All players on radar";
            SSubItem = list_properties->Items[41]->SubItems[1];
            switch (iInt) {
            case 0:
                SCombo = combo_radar;
                sInt = "Friends";
                break;
            case 1:
                SCombo = combo_radar;
                sInt = "All";
                break;
            }
            if (list_properties->Items[40]->SubItems[1]->Text == "0") {
                list_properties->Items[40]->SubItems[1]->Text = "1";
            }
            break;
        case 40:
            sIndexName = "Friendly indicators on screen";
            SCheck = check_friendindicators;
            SSubItem = list_properties->Items[42]->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        }
        System::String^ SsInt = gcnew System::String(sInt.c_str());
        if (iIndex == 0) { SGtMode = SsInt; }
        if (SCombo) { SCombo->Text = SsInt; }
        if (SCheck) { SCheck->Checked = iInt; }
        if (SNum) { SNum->Value = iInt; }
        SSubItem->Text = SiInt;

        SetConsoleTextAttribute(consoleHandle, FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE);
        std::cout << "Integer " << sIndexName << " updated: " << iInt << " (" << sInt << ") " << std::endl;
        SetConsoleTextAttribute(consoleHandle, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    }

System::Void MainForm::SetFloat(int iIndex, std::string sFloat) {
        // Convert std::string to float
        float fFloat = 0.0f;
        try {
            fFloat = std::stof(sFloat);
        }
        catch (const std::invalid_argument&) {
            std::cerr << "Error converting to float! " << sFloat << std::endl;
            return;
        }

        // Format the float value as a string
        System::String^ SfFloat = String::Format("{0:F1}", fFloat);
        System::String^ SsFloat;

        // Variables for UI controls
        System::Windows::Forms::ComboBox^ SCombo = nullptr;
        System::Windows::Forms::ListViewItem::ListViewSubItem^ SSubItem = nullptr;
        std::string sIndexName;

        switch (iIndex) {
        case 0:
            sIndexName = "Health";
            SCombo = combo_health;
            SSubItem = list_properties->Items[17]->SubItems[1];
            if (sFloat.find("0.5") == 0) {
                SsFloat = "50%";
            } else if (sFloat.find("1") == 0) {
                SsFloat = "100%";
            } else if (sFloat.find("1.5") == 0) {
                SsFloat = "150%";
            } else if (sFloat.find("2") == 0) {
                SsFloat = "200%";
            } else if (sFloat.find("3") == 0) {
                SsFloat = "300%";
            } else if (sFloat.find("4") == 0) {
                SsFloat = "400%";
            } else {
                bool isInteger = std::abs(std::fmod(fFloat, 1.0)) < 0.01;
                std::ostringstream ssHealth;
                ssHealth << std::fixed << std::setprecision(0) << (fFloat * 100) << "% (custom)";
                std::string percentageString = ssHealth.str();
                SsFloat = gcnew System::String(percentageString.c_str());
            }
            break;
        }

        // Update UI controls
        if (SCombo) { SCombo->Text = SsFloat; }
        if (SSubItem) { SSubItem->Text = SfFloat; }

        // Set console text color
        HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(consoleHandle, FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE);

        // Output to console
        std::cout << "Float " << sIndexName << " updated: " << fFloat << " (" << sFloat << ") " << std::endl;

        // Reset console text color
        SetConsoleTextAttribute(consoleHandle, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    }

System::Void MainForm::text_name_changed(System::Object^ sender, System::EventArgs^ e) {
        SetName(text_name->Text);
	}

System::Void MainForm::label_name_click(System::Object ^ sender, System::EventArgs ^ e) {
        text_name->Focus();
        text_name->DeselectAll();
        text_name->SelectionStart = text_name->Text->Length;
    }

System::Void MainForm::label_name_enterfocus(System::Object^ sender, System::EventArgs^ e) {
        timer_caret->Start();
    }

System::Void MainForm::label_name_leavefocus(System::Object^ sender, System::EventArgs^ e) {
        timer_caret->Stop();
        if (label_name->Text->EndsWith("|")) {
            label_name->Text = label_name->Text->Substring(0, label_name->Text->Length - 1);
        }
    }

System::Void MainForm::combo_gamemode_changed(System::Object^ sender, System::EventArgs^ e) {
        if (combo_gamemode->Text == "Slayer") {
            //combo_scorelimit->Text = "";
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("5 Kills");
            combo_scorelimit->Items->Add("10 Kills");
            combo_scorelimit->Items->Add("15 Kills");
            combo_scorelimit->Items->Add("25 Kills");
            combo_scorelimit->Items->Add("50 Kills");
            check_gtmod1->Text = "Death bonus";
            check_gtmod2->Text = "Kill penalty";
            check_gtmod3->Text = "Kill in order";
            check_gtmod4->Text = "Modifier 4";
            label_gtmod5->Text = "Modifier 5:";
            combo_gtmod5->Text = "";
            combo_gtmod5->Items->Clear();
            check_gtmod1->Enabled = true;
            check_gtmod2->Enabled = true;
            check_gtmod3->Enabled = true;
            check_gtmod4->Enabled = false;            
            label_gtmod5->Enabled = false;
            combo_gtmod5->Enabled = false;
            banner->Image = LoadPngResource(IDB_GT2);
        } else if (combo_gamemode->Text == "Capture The Flag") {
            //combo_scorelimit->Text = "";
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Capture");
            combo_scorelimit->Items->Add("3 Captures");
            combo_scorelimit->Items->Add("5 Captures");
            combo_scorelimit->Items->Add("10 Captures");
            combo_scorelimit->Items->Add("15 Captures");
            check_gtmod1->Text = "Assault";
            check_gtmod2->Text = "Modifier 2";
            check_gtmod3->Text = "Flag must reset";
            check_gtmod4->Text = "Flag at home to score";
            label_gtmod5->Text = "Single flag:";
            combo_gtmod5->Items->Clear();
            combo_gtmod5->Items->Add("Off");
            combo_gtmod5->Items->Add("1 Minute");
            combo_gtmod5->Items->Add("2 Minutes");
            combo_gtmod5->Items->Add("3 Minutes");
            combo_gtmod5->Items->Add("5 Minutes");
            combo_gtmod5->Items->Add("10 Minutes");
            check_gtmod1->Enabled = true;
            check_gtmod2->Enabled = false;
            check_gtmod3->Enabled = true;
            check_gtmod4->Enabled = true;
            label_gtmod5->Enabled = true;
            combo_gtmod5->Enabled = true;
            banner->Image = LoadPngResource(IDB_GT1);
        } else if (combo_gamemode->Text == "King Of The Hill") {
            //combo_scorelimit->Text = "";
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Minute");
            combo_scorelimit->Items->Add("2 Minutes");
            combo_scorelimit->Items->Add("3 Minutes");
            combo_scorelimit->Items->Add("5 Minutes");
            combo_scorelimit->Items->Add("10 Minutes");
            combo_scorelimit->Items->Add("15 Minutes");
            check_gtmod1->Text = "Moving hill";
            check_gtmod2->Text = "Modifier 2";
            check_gtmod3->Text = "Modifier 3";
            check_gtmod4->Text = "Modifier 4";
            label_gtmod5->Text = "Modifier 5:";
            combo_gtmod5->Text = "";
            combo_gtmod5->Items->Clear();
            check_gtmod1->Enabled = true;
            check_gtmod2->Enabled = false;
            check_gtmod3->Enabled = false;
            check_gtmod4->Enabled = false;
            label_gtmod5->Enabled = false;
            combo_gtmod5->Enabled = false;
            banner->Image = LoadPngResource(IDB_GT4);
        } else if (combo_gamemode->Text == "Oddball") {
            //combo_scorelimit->Text = "";
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Minute");
            combo_scorelimit->Items->Add("2 Minutes");
            combo_scorelimit->Items->Add("3 Minutes");
            combo_scorelimit->Items->Add("5 Minutes");
            combo_scorelimit->Items->Add("10 Minutes");
            combo_scorelimit->Items->Add("15 Minutes");
            check_gtmod1->Text = "Random ball start";
            check_gtmod2->Text = "Modifier 2";
            check_gtmod3->Text = "Modifier 3";
            check_gtmod4->Text = "Modifier 4";
            label_gtmod5->Text = "Speed with ball:";
            combo_gtmod5->Items->Clear();
            combo_gtmod5->Items->Add("Slow");
            combo_gtmod5->Items->Add("Normal");
            combo_gtmod5->Items->Add("Fast");
            check_gtmod1->Enabled = true;
            check_gtmod2->Enabled = false;
            check_gtmod3->Enabled = false;
            check_gtmod4->Enabled = false;
            label_gtmod5->Enabled = true;
            combo_gtmod5->Enabled = true;
            banner->Image = LoadPngResource(IDB_GT3);
        } else if (combo_gamemode->Text == "Race") {
            //combo_scorelimit->Text = "";
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Lap");
            combo_scorelimit->Items->Add("3 Laps");
            combo_scorelimit->Items->Add("5 Laps");
            combo_scorelimit->Items->Add("10 Laps");
            combo_scorelimit->Items->Add("15 Laps");
            combo_scorelimit->Items->Add("25 Laps");
            check_gtmod1->Text = "Modifier 1";
            check_gtmod2->Text = "Modifier 2";
            check_gtmod3->Text = "Modifier 3";
            check_gtmod4->Text = "Modifier 4";
            label_gtmod5->Text = "Team scoring:";
            combo_gtmod5->Items->Clear();
            combo_gtmod5->Items->Add("Minimum");
            combo_gtmod5->Items->Add("Maximum");
            combo_gtmod5->Items->Add("Sum");
            check_gtmod1->Enabled = false;
            check_gtmod2->Enabled = false;
            check_gtmod3->Enabled = false;
            check_gtmod4->Enabled = false;
            label_gtmod5->Enabled = true;
            combo_gtmod5->Enabled = true;
            banner->Image = LoadPngResource(IDB_GT5);
        } else {
            //combo_scorelimit->Text = "";
            check_gtmod1->Text = "Modifier 1";
            check_gtmod2->Text = "Modifier 2";
            check_gtmod3->Text = "Modifier 3";
            check_gtmod4->Text = "Modifier 4";
            label_gtmod5->Text = "Modifier 5:";
            combo_gtmod5->Text = "";
            check_gtmod1->Enabled = false;
            check_gtmod2->Enabled = false;
            check_gtmod3->Enabled = false;
            check_gtmod4->Enabled = false;
            label_gtmod5->Enabled = false;
            combo_gtmod5->Enabled = false;
            banner->Image = LoadPngResource(IDB_GT0);
        }
        combo_scorelimit_changed(sender, e);
        SGtMode = combo_gamemode->Text;
        SetInt(0, combo_gamemode->SelectedIndex + 1);
	}

System::Void MainForm::check_team_changed(System::Object^ sender, System::EventArgs^ e) {
        SetInt(8, check_teamplay->Checked);
        if (check_teamplay->Checked == 1) {
            group_redteam->Text = "Red team";
            group_blueteam->Text = "Blue team";
            //combo_blueteam_vehicleset->Text = "";
            combo_blueteam_vehicleset->Enabled = true;
            num_blueteam_warthog->Enabled = true;
            num_blueteam_ghost->Enabled = true;
            num_blueteam_scorpion->Enabled = true;
            num_blueteam_rockethog->Enabled = true;
            num_blueteam_banshee->Enabled = true;
            num_blueteam_gunturret->Enabled = true;
        }
        else {
            group_redteam->Text = "Free for all";
            group_blueteam->Text = "Unused";
            //combo_blueteam_vehicleset->Text = "";
            combo_blueteam_vehicleset->Enabled = false;
            num_blueteam_warthog->Enabled = false;
            num_blueteam_ghost->Enabled = false;
            num_blueteam_scorpion->Enabled = false;
            num_blueteam_rockethog->Enabled = false;
            num_blueteam_banshee->Enabled = false;
            num_blueteam_gunturret->Enabled = false;
        }
	}

System::Void MainForm::check_oddmanout_changed(System::Object^ sender, System::EventArgs^ e) {
        SetInt(17, check_oddmanout->Checked);
	}

System::Void MainForm::check_gtmod1_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(3, check_gtmod1->Checked);
}

System::Void MainForm::check_gtmod2_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(4, check_gtmod2->Checked);
}

System::Void MainForm::check_gtmod3_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(5, check_gtmod3->Checked);
}

System::Void MainForm::check_gtmod4_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(6, check_gtmod4->Checked);
}

System::Void MainForm::combo_scorelimit_changed(System::Object^ sender, System::EventArgs^ e) {
    if (combo_gamemode->Text == "Capture The Flag") {
        switch (combo_scorelimit->SelectedIndex) {
        case 0:
            SetInt(1, 1);
            break;
        case 1:
            SetInt(1, 3);
            break;
        case 2:
            SetInt(1, 5);
            break;
        case 3:
            SetInt(1, 10);
            break;
        case 4:
            SetInt(1, 15);
            break;
        }
    } else if(combo_gamemode->Text == "Slayer") {
        switch (combo_scorelimit->SelectedIndex) {
        case 0:
            SetInt(1, 5);
            break;
        case 1:
            SetInt(1, 10);
            break;
        case 2:
            SetInt(1, 15);
            break;
        case 3:
            SetInt(1, 25);
            break;
        case 4:
            SetInt(1, 50);
            break;
        }
    }
    else if (combo_gamemode->Text == "Oddball" || combo_gamemode->Text == "King Of The Hill") {
        switch (combo_scorelimit->SelectedIndex) {
        case 0:
            SetInt(1, 1);
            break;
        case 1:
            SetInt(1, 2);
            break;
        case 2:
            SetInt(1, 3);
            break;
        case 3:
            SetInt(1, 5);
            break;
        case 4:
            SetInt(1, 10);
            break;
        case 5:
            SetInt(1, 15);
            break;
        }
    }
    else if (combo_gamemode->Text == "Race"){
        switch (combo_scorelimit->SelectedIndex) {
        case 0:
            SetInt(1, 1);
            break;
        case 1:
            SetInt(1, 3);
            break;
        case 2:
            SetInt(1, 5);
            break;
        case 3:
            SetInt(1, 10);
            break;
        case 4:
            SetInt(1, 15);
            break;
        case 5:
            SetInt(1, 25);
            break;
        }
    }
}

System::Void MainForm::combo_timelimit_changed(System::Object^ sender, System::EventArgs^ e) {
    switch (combo_timelimit->SelectedIndex) {
    case 0:
        SetInt(2, 0);
        break;
    case 1:
        SetInt(2, 18000);
        break;
    case 2:
        SetInt(2, 27000);
        break;
    case 3:
        SetInt(2, 36000);
        break;
    case 4:
        SetInt(2, 45000);
        break;
    case 5:
        SetInt(2, 54000);
        break;
    case 6:
        SetInt(2, 81000);
        break;
    }
}

System::Void MainForm::combo_gtmod5_changed(System::Object^ sender, System::EventArgs^ e) {
    if (combo_gamemode->Text == "Capture The Flag") {
        switch (combo_gtmod5->SelectedIndex) {
        case 0:
            SetInt(7, 0);
            break;
        case 1:
            SetInt(7, 1800);
            break;
        case 2:
            SetInt(7, 3600);
            break;
        case 3:
            SetInt(7, 5400);
            break;
        case 4:
            SetInt(7, 9000);
            break;
        case 5:
            SetInt(7, 18000);
            break;;
        }
    }
    else if (combo_gamemode->Text == "Oddball" || combo_gamemode->Text == "Race") {
        switch (combo_gtmod5->SelectedIndex) {
        case 0:
            SetInt(7, 0);
            break;
        case 1:
            SetInt(7, 1);
            break;
        case 2:
            SetInt(7, 2);
            break;
        }
    }
    else {
        SetInt(7, 0);
    }
}

System::Void MainForm::check_autoteambalance_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(9, check_teambalance->Checked);
}

System::Void MainForm::combo_friendlyfire_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(10, combo_friendlyfire->SelectedIndex);
}

System::Void MainForm::combo_friendlyfirepenalty_changed(System::Object^ sender, System::EventArgs^ e) {
    int ifriendlyfirepenalty_ticks;
    switch (combo_friendlyfirepenalty->SelectedIndex) {
    case 0:
        ifriendlyfirepenalty_ticks = 0;
        break;
    case 1:
        ifriendlyfirepenalty_ticks = 150;
        break;
    case 2:
        ifriendlyfirepenalty_ticks = 300;
        break;
    case 3:
        ifriendlyfirepenalty_ticks = 450;
        break;
    }

    SetInt(11, ifriendlyfirepenalty_ticks);
}

System::Void MainForm::combo_lives_changed(System::Object^ sender, System::EventArgs^ e) {
    int iLives;
    switch (combo_lives->SelectedIndex) {
    case 0:
        iLives = 0;
        break;
    case 1:
        iLives = 1;
        break;
    case 2:
        iLives = 3;
        break;
    case 3:
        iLives = 5;
        break;
    }
    SetInt(12, iLives);
}

System::Void MainForm::combo_respawntime_changed(System::Object^ sender, System::EventArgs^ e) {
    int iRespawnTimeTicks;
    switch (combo_respawntime->SelectedIndex) {
    case 0:
        iRespawnTimeTicks = 0;
        break;
    case 1:
        iRespawnTimeTicks = 150;
        break;
    case 2:
        iRespawnTimeTicks = 300;
        break;
    case 3:
        iRespawnTimeTicks = 450;
        break;
    }
    SetInt(13, iRespawnTimeTicks);
}

System::Void MainForm::combo_respawntimegrowth_changed(System::Object^ sender, System::EventArgs^ e) {
    int iRespawnTimeGrowthTicks;
    switch (combo_respawntimegrowth->SelectedIndex) {
    case 0:
        iRespawnTimeGrowthTicks = 0;
        break;
    case 1:
        iRespawnTimeGrowthTicks = 150;
        break;
    case 2:
        iRespawnTimeGrowthTicks = 300;
        break;
    case 3:
        iRespawnTimeGrowthTicks = 450;
        break;
    }
    SetInt(14, iRespawnTimeGrowthTicks);
}

System::Void MainForm::combo_suicidepenalty_changed(System::Object^ sender, System::EventArgs^ e) {
    int iSuicidePenalty;
    switch (combo_suicidepenalty->SelectedIndex) {
    case 0:
        iSuicidePenalty = 0;
        break;
    case 1:
        iSuicidePenalty = 150;
        break;
    case 2:
        iSuicidePenalty = 300;
        break;
    case 3:
        iSuicidePenalty = 450;
        break;
    }
    SetInt(15, iSuicidePenalty);
}

System::Void MainForm::combo_health_changed(System::Object^ sender, System::EventArgs^ e) {
    float fHealth;
    switch (combo_health->SelectedIndex) {
    case 0:
        fHealth = 0.5;
        break;
    case 1:
        fHealth = 1.0;
        break;
    case 2:
        fHealth = 1.5;
        break;
    case 3:
        fHealth = 2.0;
        break;
    case 4:
        fHealth = 3.0;
        break;
    case 5:
        fHealth = 4.0;
        break;
    }
    SetFloat(0, std::to_string(fHealth));
}

System::Void MainForm::check_shields_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(16, check_shields->Checked);
}

System::Void MainForm::check_invisible_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(18, check_invisible->Checked);
}

System::Void MainForm::combo_weaponset_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(19, combo_weaponset->SelectedIndex);
}

System::Void MainForm::combo_startingequipment_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(20, combo_startingequipment->SelectedIndex);
}

System::Void MainForm::check_infgrenades_change(System::Object^ sender, System::EventArgs^ e) {
    SetInt(21, check_infgrenades->Checked);
}

System::Void MainForm::combo_vehiclerespawntime_changed(System::Object^ sender, System::EventArgs^ e) {
    int iVehicleRespawnTime;
    switch (combo_vehiclerespawntime->SelectedIndex) {
    case 0:
        iVehicleRespawnTime = 0;
        break;
    case 1:
        iVehicleRespawnTime = 900;
        break;
    case 2:
        iVehicleRespawnTime = 1800;
        break;
    case 3:
        iVehicleRespawnTime = 2700;
        break;
    case 4:
        iVehicleRespawnTime = 3600;
        break;
    case 5:
        iVehicleRespawnTime = 5400;
        break;
    case 6:
        iVehicleRespawnTime = 9000;
        break;
    }
    SetInt(22, iVehicleRespawnTime);
}

System::Void MainForm::combo_redteam_vehicleset_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(23, combo_redteam_vehicleset->SelectedIndex);
}

System::Void MainForm::num_redteam_warthog_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(24, System::Decimal::ToInt32(num_redteam_warthog->Value));
}

System::Void MainForm::num_redteam_ghost_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(25, System::Decimal::ToInt32(num_redteam_ghost->Value));
}

System::Void MainForm::num_redteam_scorpion_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(26, System::Decimal::ToInt32(num_redteam_scorpion->Value));
}

System::Void MainForm::num_redteam_rockethog_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(27, System::Decimal::ToInt32(num_redteam_rockethog->Value));
}

System::Void MainForm::num_redteam_banshee_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(28, System::Decimal::ToInt32(num_redteam_banshee->Value));
}

System::Void MainForm::num_redteam_gunturret_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(29, System::Decimal::ToInt32(num_redteam_gunturret->Value));
}

System::Void MainForm::combo_blueteam_vehicleset_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(30, combo_blueteam_vehicleset->SelectedIndex);
}

System::Void MainForm::num_blueteam_warthog_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(31, System::Decimal::ToInt32(num_blueteam_warthog->Value));
}

System::Void MainForm::num_blueteam_ghost_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(32, System::Decimal::ToInt32(num_blueteam_ghost->Value));
}

System::Void MainForm::num_blueteam_scorpion_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(33, System::Decimal::ToInt32(num_blueteam_scorpion->Value));
}

System::Void MainForm::num_blueteam_rockethog_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(34, System::Decimal::ToInt32(num_blueteam_rockethog->Value));
}

System::Void MainForm::num_blueteam_banshee_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(35, System::Decimal::ToInt32(num_blueteam_banshee->Value));
}

System::Void MainForm::num_blueteam_gunturret_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(36, System::Decimal::ToInt32(num_blueteam_gunturret->Value));
}

System::Void MainForm::combo_objectives_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(37, combo_objectives->SelectedIndex);
}

System::Void MainForm::check_friendindicators_changed(System::Object^ sender, System::EventArgs^ e) {
    SetInt(40, check_friendindicators->Checked);
}

System::Void MainForm::combo_radar_changed(System::Object^ sender, System::EventArgs^ e) {
    switch (combo_radar->SelectedIndex) {
    case 0:
        SetInt(39, 1);
        break;
    case 1:
        SetInt(39, 0);
        break;
    case 2:
        SetInt(38, 0);
        break;
    }
}

}
