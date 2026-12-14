// gametype property binding and property-change handlers.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

namespace {

    // The game runs at 30 ticks a second, and stores its times in ticks.
    const int kTicksPerSecond = 30;

    // What a time that is not one of a dropdown's choices is shown as, for
    // example "1 Minute 30 Seconds (custom)" for 2700 ticks.
    std::string CustomTimeText(int iTicks) {
        const unsigned int uSeconds = static_cast<unsigned int>(iTicks) / kTicksPerSecond;
        const unsigned int uMinutes = uSeconds / 60;
        const unsigned int uRest = uSeconds % 60;
        std::string sText;
        if (uMinutes > 0) {
            sText = std::to_string(uMinutes) + (uMinutes == 1 ? " Minute" : " Minutes");
        }
        if (uRest > 0 || uMinutes == 0) {
            if (!sText.empty()) { sText += " "; }
            sText += std::to_string(uRest) + (uRest == 1 ? " Second" : " Seconds");
        }
        return sText + " (custom)";
    }

    // How a number typed into a box on the Normal tab is to be read.
    enum class TypedKind {
        Number,  // stored as typed: kills, captures, laps, lives, minutes of score
        Seconds, // a time, in seconds unless a unit is typed; stored in ticks
        Minutes, // a time, in minutes unless a unit is typed; stored in ticks
    };

    // Reads the number typed into a box on the Normal tab. Text after a number
    // is its unit: "5", "5 minutes", "90 s" and "1 minute 30 seconds" are all
    // times, and the result for a time is in seconds. For a plain number the
    // unit is ignored ("25 kills" is 25). False if there is no number to read.
    bool ParseTypedValue(System::String^ SText, TypedKind kind, double& dResult) {
        using namespace System::Text::RegularExpressions;

        System::String^ SNormalised = SText->Replace(',', '.');
        if (Regex::IsMatch(SNormalised, "-\\s*\\d")) {
            return false; // no property takes a negative number
        }
        MatchCollection^ matches = Regex::Matches(SNormalised, "(\\d+(?:\\.\\d+)?)\\s*([A-Za-z]*)");
        if (matches->Count == 0) {
            return false;
        }

        double dTotal = 0.0;
        for each (Match^ match in matches) {
            double dNumber = 0.0;
            if (!System::Double::TryParse(match->Groups[1]->Value, System::Globalization::NumberStyles::Float,
                                          System::Globalization::CultureInfo::InvariantCulture, dNumber)) {
                return false;
            }
            if (kind == TypedKind::Number) {
                dTotal = dNumber;
                break;
            }
            System::String^ SUnit = match->Groups[2]->Value->ToLowerInvariant();
            double dSecondsPerUnit = (kind == TypedKind::Minutes) ? 60.0 : 1.0;
            if (SUnit->StartsWith("s")) { dSecondsPerUnit = 1.0; }
            else if (SUnit->StartsWith("m")) { dSecondsPerUnit = 60.0; }
            else if (SUnit->StartsWith("h")) { dSecondsPerUnit = 3600.0; }
            else if (SUnit->StartsWith("t")) { dSecondsPerUnit = 1.0 / kTicksPerSecond; }
            dTotal += dNumber * dSecondsPerUnit;
        }
        dResult = dTotal;
        return true;
    }

}

// Writes a property update to the debug console, once.
//
// SetName, SetInt and SetFloat put the new value in the property's control, and
// the control's own changed event then calls the same function again with the
// same value, before the first call has finished. The call that actually changes
// the value in the Advanced list is the one that reports it. The other call finds
// the value already there and stays quiet, because iLogCountBefore (the value of
// iPropertyLogCount when it began) shows that something was reported meanwhile.
// A call that changes nothing, with nothing reported meanwhile, is reported as
// unchanged, so that opening a gametype lists every value.
//
// SOld and SNew are the stored value before and after; sMeaning is what the new
// value stands for ("50 Kills"), or empty if it is just a number.
void MainForm::LogPropertyUpdate(const std::string& sName, System::String^ SOld, System::String^ SNew, const std::string& sMeaning, int iLogCountBefore) {
        std::string sValue = Utf8(SNew);
        if (!sMeaning.empty() && sMeaning != sValue) {
            sValue += " (" + sMeaning + ")";
        }

        if (!System::String::Equals(SOld, SNew)) {
            iPropertyLogCount++;
            DebugLog::Info("Property") << sName << ": " << (System::String::IsNullOrEmpty(SOld) ? std::string("(empty)") : Utf8(SOld)) << " -> " << sValue;
        }
        else if (iPropertyLogCount == iLogCountBefore) {
            iPropertyLogCount++;
            DebugLog::Debug("Property") << sName << ": " << sValue << " (unchanged)";
        }
    }

System::Void MainForm::SetName(System::String^ SName) {
        const int iLogCountBefore = iPropertyLogCount;
        text_name->Text = SName;
        label_name->Text = SName;
        System::String^ SPrevious = PropertyRow(0)->SubItems[1]->Text;
        PropertyRow(0)->SubItems[1]->Text = SName;

        LogPropertyUpdate("Name", SPrevious, SName, "", iLogCountBefore);
    }

System::Void MainForm::SetInt(int iIndex, int iInt) {
        // Modifiers 1 to 4 are stored in one byte each, so they cannot hold more than 255.
        if (iIndex >= 3 && iIndex <= 6) {
            if (iInt < 0) { iInt = 0; }
            if (iInt > 255) { iInt = 255; }
        }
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
            sIndexName = "Game mode";
            SCombo = combo_gamemode;
            SSubItem = PropertyRow(1)->SubItems[1];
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
            sIndexName = "Score limit";
            SCombo = combo_scorelimit;
            SSubItem = PropertyRow(2)->SubItems[1];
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
            sIndexName = "Time limit";
            SCombo = combo_timelimit;
            SSubItem = PropertyRow(3)->SubItems[1];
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
                sInt = CustomTimeText(iInt);
                break;
            }
            break;
        case 3:
            sIndexName = "Modifier 1";
            SSubItem = PropertyRow(4)->SubItems[1];
            if (sGtMode == "Race") {
                // Race type has three values, so it uses a dropdown, not the checkbox.
                SCombo = combo_gtmod1;
                switch (iInt) {
                case 0:
                    sInt = "Normal";
                    break;
                case 1:
                    sInt = "Any Order";
                    break;
                case 2:
                    sInt = "Rally";
                    break;
                default:
                    sInt = std::to_string(iInt) + " (unknown)";
                    break;
                }
            } else {
                SCheck = check_gtmod1;
            }
            break;
        case 4:
            sIndexName = "Modifier 2";
            SCheck = check_gtmod2;
            SSubItem = PropertyRow(5)->SubItems[1];
            break;
        case 5:
            sIndexName = "Modifier 3";
            SCheck = check_gtmod3;
            SSubItem = PropertyRow(6)->SubItems[1];
            break;
        case 6:
            sIndexName = "Modifier 4";
            SCheck = check_gtmod4;
            SSubItem = PropertyRow(7)->SubItems[1];
            break;
        case 7:
            sIndexName = "Modifier 5";
            SCombo = combo_gtmod5;
            SSubItem = PropertyRow(8)->SubItems[1];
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
            // A value that is not one of the mode's choices (for example one left over
            // from another game mode) is shown as it is, not as a blank dropdown.
            if (sInt.empty() && (sGtMode == "Capture The Flag" || sGtMode == "Oddball" || sGtMode == "Race")) {
                sInt = std::to_string(iInt) + " (custom)";
            }
            break;
        case 8:
            sIndexName = "Team play";
            SCheck = check_teamplay;
            SSubItem = PropertyRow(9)->SubItems[1];
            break;
        case 9:
            sIndexName = "Auto team balance";
            SCheck = check_teambalance;
            SSubItem = PropertyRow(10)->SubItems[1];
            break;
        case 10:
            sIndexName = "Friendly fire";
            SCombo = combo_friendlyfire;
            SSubItem = PropertyRow(11)->SubItems[1];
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
            SSubItem = PropertyRow(12)->SubItems[1];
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
                sInt = CustomTimeText(iInt);
            }
            break;
        case 12:
            sIndexName = "Number of lives";
            SCombo = combo_lives;
            SSubItem = PropertyRow(13)->SubItems[1];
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
            SSubItem = PropertyRow(14)->SubItems[1];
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
                sInt = CustomTimeText(iInt);
            }
            break;
        case 14:
            sIndexName = "Respawn time growth";
            SCombo = combo_respawntimegrowth;
            SSubItem = PropertyRow(15)->SubItems[1];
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
                sInt = CustomTimeText(iInt);
            }
            break;
        case 15:
            sIndexName = "Suicide penalty";
            SCombo = combo_suicidepenalty;
            SSubItem = PropertyRow(16)->SubItems[1];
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
                sInt = CustomTimeText(iInt);
            }
            break;
        case 16:
            sIndexName = "Shields";
            SCheck = check_shields;
            SSubItem = PropertyRow(18)->SubItems[1];
            break;
        case 17:
            sIndexName = "Odd man out";
            SCheck = check_oddmanout;
            SSubItem = PropertyRow(19)->SubItems[1];
            break;
        case 18:
            sIndexName = "Invisible players";
            SCheck = check_invisible;
            SSubItem = PropertyRow(20)->SubItems[1];
            break;
        case 19:
            sIndexName = "Weapon set";
            SCombo = combo_weaponset;
            SSubItem = PropertyRow(21)->SubItems[1];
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
            SSubItem = PropertyRow(22)->SubItems[1];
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
            SSubItem = PropertyRow(23)->SubItems[1];
            break;
        case 22:
            sIndexName = "Vehicle respawn time";
            SCombo = combo_vehiclerespawntime;
            SSubItem = PropertyRow(24)->SubItems[1];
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
                sInt = CustomTimeText(iInt);
            }
            break;
        case 23:
            sIndexName = "Team0 vehicle set";
            SCombo = combo_redteam_vehicleset;
            SSubItem = PropertyRow(25)->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Default";
                num_redteam_warthog->Value = 4;
                num_redteam_ghost->Value = 4;
                num_redteam_scorpion->Value = 4;
                num_redteam_rockethog->Value = 4;
                num_redteam_banshee->Value = 4;
                num_redteam_gunturret->Value = 4;
                PropertyRow(26)->SubItems[1]->Text = "4";
                PropertyRow(27)->SubItems[1]->Text = "4";
                PropertyRow(28)->SubItems[1]->Text = "4";
                PropertyRow(29)->SubItems[1]->Text = "4";
                PropertyRow(30)->SubItems[1]->Text = "4";
                PropertyRow(31)->SubItems[1]->Text = "4";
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
                PropertyRow(26)->SubItems[1]->Text = "0";
                PropertyRow(27)->SubItems[1]->Text = "0";
                PropertyRow(28)->SubItems[1]->Text = "0";
                PropertyRow(29)->SubItems[1]->Text = "0";
                PropertyRow(30)->SubItems[1]->Text = "0";
                PropertyRow(31)->SubItems[1]->Text = "0";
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
                PropertyRow(26)->SubItems[1]->Text = "4";
                PropertyRow(27)->SubItems[1]->Text = "0";
                PropertyRow(28)->SubItems[1]->Text = "0";
                PropertyRow(29)->SubItems[1]->Text = "0";
                PropertyRow(30)->SubItems[1]->Text = "0";
                PropertyRow(31)->SubItems[1]->Text = "0";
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
                PropertyRow(26)->SubItems[1]->Text = "0";
                PropertyRow(27)->SubItems[1]->Text = "4";
                PropertyRow(28)->SubItems[1]->Text = "0";
                PropertyRow(29)->SubItems[1]->Text = "0";
                PropertyRow(30)->SubItems[1]->Text = "0";
                PropertyRow(31)->SubItems[1]->Text = "0";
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
                PropertyRow(26)->SubItems[1]->Text = "0";
                PropertyRow(27)->SubItems[1]->Text = "0";
                PropertyRow(28)->SubItems[1]->Text = "4";
                PropertyRow(29)->SubItems[1]->Text = "0";
                PropertyRow(30)->SubItems[1]->Text = "0";
                PropertyRow(31)->SubItems[1]->Text = "0";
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
                PropertyRow(26)->SubItems[1]->Text = "0";
                PropertyRow(27)->SubItems[1]->Text = "0";
                PropertyRow(28)->SubItems[1]->Text = "0";
                PropertyRow(29)->SubItems[1]->Text = "4";
                PropertyRow(30)->SubItems[1]->Text = "0";
                PropertyRow(31)->SubItems[1]->Text = "0";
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
                PropertyRow(26)->SubItems[1]->Text = "0";
                PropertyRow(27)->SubItems[1]->Text = "0";
                PropertyRow(28)->SubItems[1]->Text = "0";
                PropertyRow(29)->SubItems[1]->Text = "0";
                PropertyRow(30)->SubItems[1]->Text = "4";
                PropertyRow(31)->SubItems[1]->Text = "0";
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
                PropertyRow(26)->SubItems[1]->Text = "0";
                PropertyRow(27)->SubItems[1]->Text = "0";
                PropertyRow(28)->SubItems[1]->Text = "0";
                PropertyRow(29)->SubItems[1]->Text = "0";
                PropertyRow(30)->SubItems[1]->Text = "0";
                PropertyRow(31)->SubItems[1]->Text = "4";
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
            SSubItem = PropertyRow(26)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 25:
            sIndexName = "Team0 Ghosts";
            SNum = num_redteam_ghost;
            SSubItem = PropertyRow(27)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 26:
            sIndexName = "Team0 Scorpions";
            SNum = num_redteam_scorpion;
            SSubItem = PropertyRow(28)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 27:
            sIndexName = "Team0 Rocket Warthogs";
            SNum = num_redteam_rockethog;
            SSubItem = PropertyRow(29)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 28:
            sIndexName = "Team0 Banshees";
            SNum = num_redteam_banshee;
            SSubItem = PropertyRow(30)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 29:
            sIndexName = "Team0 Gun Turrets";
            SNum = num_redteam_gunturret;
            SSubItem = PropertyRow(31)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 30:
            sIndexName = "Team1 vehicle set";
            SCombo = combo_blueteam_vehicleset;
            SSubItem = PropertyRow(32)->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Default";
                num_blueteam_warthog->Value = 4;
                num_blueteam_ghost->Value = 4;
                num_blueteam_scorpion->Value = 4;
                num_blueteam_rockethog->Value = 4;
                num_blueteam_banshee->Value = 4;
                num_blueteam_gunturret->Value = 4;
                PropertyRow(33)->SubItems[1]->Text = "4";
                PropertyRow(34)->SubItems[1]->Text = "4";
                PropertyRow(35)->SubItems[1]->Text = "4";
                PropertyRow(36)->SubItems[1]->Text = "4";
                PropertyRow(37)->SubItems[1]->Text = "4";
                PropertyRow(38)->SubItems[1]->Text = "4";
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
                PropertyRow(33)->SubItems[1]->Text = "0";
                PropertyRow(34)->SubItems[1]->Text = "0";
                PropertyRow(35)->SubItems[1]->Text = "0";
                PropertyRow(36)->SubItems[1]->Text = "0";
                PropertyRow(37)->SubItems[1]->Text = "0";
                PropertyRow(38)->SubItems[1]->Text = "0";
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
                PropertyRow(33)->SubItems[1]->Text = "4";
                PropertyRow(34)->SubItems[1]->Text = "0";
                PropertyRow(35)->SubItems[1]->Text = "0";
                PropertyRow(36)->SubItems[1]->Text = "0";
                PropertyRow(37)->SubItems[1]->Text = "0";
                PropertyRow(38)->SubItems[1]->Text = "0";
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
                PropertyRow(33)->SubItems[1]->Text = "0";
                PropertyRow(34)->SubItems[1]->Text = "4";
                PropertyRow(35)->SubItems[1]->Text = "0";
                PropertyRow(36)->SubItems[1]->Text = "0";
                PropertyRow(37)->SubItems[1]->Text = "0";
                PropertyRow(38)->SubItems[1]->Text = "0";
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
                PropertyRow(33)->SubItems[1]->Text = "0";
                PropertyRow(34)->SubItems[1]->Text = "0";
                PropertyRow(35)->SubItems[1]->Text = "4";
                PropertyRow(36)->SubItems[1]->Text = "0";
                PropertyRow(37)->SubItems[1]->Text = "0";
                PropertyRow(38)->SubItems[1]->Text = "0";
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
                PropertyRow(33)->SubItems[1]->Text = "0";
                PropertyRow(34)->SubItems[1]->Text = "0";
                PropertyRow(35)->SubItems[1]->Text = "0";
                PropertyRow(36)->SubItems[1]->Text = "4";
                PropertyRow(37)->SubItems[1]->Text = "0";
                PropertyRow(38)->SubItems[1]->Text = "0";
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
                PropertyRow(33)->SubItems[1]->Text = "0";
                PropertyRow(34)->SubItems[1]->Text = "0";
                PropertyRow(35)->SubItems[1]->Text = "0";
                PropertyRow(36)->SubItems[1]->Text = "0";
                PropertyRow(37)->SubItems[1]->Text = "4";
                PropertyRow(38)->SubItems[1]->Text = "0";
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
                PropertyRow(33)->SubItems[1]->Text = "0";
                PropertyRow(34)->SubItems[1]->Text = "0";
                PropertyRow(35)->SubItems[1]->Text = "0";
                PropertyRow(36)->SubItems[1]->Text = "0";
                PropertyRow(37)->SubItems[1]->Text = "0";
                PropertyRow(38)->SubItems[1]->Text = "4";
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
            SSubItem = PropertyRow(33)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 32:
            sIndexName = "Team1 Ghosts";
            SNum = num_blueteam_ghost;
            SSubItem = PropertyRow(34)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 33:
            sIndexName = "Team1 Scorpions";
            SNum = num_blueteam_scorpion;
            SSubItem = PropertyRow(35)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 34:
            sIndexName = "Team1 Rocket Warthogs";
            SNum = num_blueteam_rockethog;
            SSubItem = PropertyRow(36)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 35:
            sIndexName = "Team1 Banshees";
            SNum = num_blueteam_banshee;
            SSubItem = PropertyRow(37)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 36:
            sIndexName = "Team1 Gun Turrets";
            SNum = num_blueteam_gunturret;
            SSubItem = PropertyRow(38)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 37:
            sIndexName = "Objectives indicator";
            SCombo = combo_objectives;
            SSubItem = PropertyRow(39)->SubItems[1];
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
            SSubItem = PropertyRow(40)->SubItems[1];
            if (iInt == 0) {
                sInt = "No";
            } else if (iInt == 1 && PropertyRow(41)->SubItems[1]->Text == "0") {
                sInt = "Friends";
            } else if (iInt == 1 && PropertyRow(41)->SubItems[1]->Text == "1") {
                sInt = "All";
            }
            break;
        case 39:
            sIndexName = "All players on motion tracker";
            SSubItem = PropertyRow(41)->SubItems[1];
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
            if (PropertyRow(40)->SubItems[1]->Text == "0") {
                PropertyRow(40)->SubItems[1]->Text = "1";
                DebugLog::Info("Property") << "Enable motion tracker: 0 -> 1 (turned on because a choice of players on it was made)";
            }
            break;
        case 40:
            sIndexName = "Friendly indicators on screen";
            SCheck = check_friendindicators;
            SSubItem = PropertyRow(42)->SubItems[1];
            sInt = std::to_string(iInt);
            break;
        case 41:
        case 42:
            // The two Oddball traits share one list of values.
            sIndexName = (iIndex == 41) ? "Trait with ball" : "Trait without ball";
            SCombo = (iIndex == 41) ? combo_traitwithball : combo_traitwithoutball;
            SSubItem = PropertyRow(iIndex + 2)->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "None";
                break;
            case 1:
                sInt = "Invisible";
                break;
            case 2:
                sInt = "Extra Damage";
                break;
            case 3:
                sInt = "Damage Resistant";
                break;
            default:
                sInt = std::to_string(iInt) + " (unknown)";
                break;
            }
            break;
        case 43:
            sIndexName = "Ball type";
            SCombo = combo_oddballtype;
            SSubItem = PropertyRow(45)->SubItems[1];
            switch (iInt) {
            case 0:
                sInt = "Normal";
                break;
            case 1:
                sInt = "Reverse Tag";
                break;
            case 2:
                sInt = "Juggernaut";
                break;
            default:
                sInt = std::to_string(iInt) + " (unknown)";
                break;
            }
            break;
        case 44:
            sIndexName = "Ball spawn count";
            SSubItem = PropertyRow(46)->SubItems[1];
            SCombo = combo_ballcount;
            // The Normal tab offers 1 to 16. Any other value (the Advanced tab does
            // not restrict it) is kept and shown as custom.
            sInt = std::to_string(iInt);
            if (iInt < 1 || iInt > 16) {
                sInt += " (custom)";
            }
            break;
        }
        System::String^ SsInt = gcnew System::String(sInt.c_str());
        const int iLogCountBefore = iPropertyLogCount;
        if (iIndex == 0) { SGtMode = SsInt; }
        if (SCombo) {
            ClearStaleSelection(SCombo, SsInt);
            SCombo->Text = SsInt;
        }
        if (SCheck) { SCheck->Checked = iInt; }
        if (SNum) { SNum->Value = iInt; }
        System::String^ SPrevious = SSubItem->Text;
        SSubItem->Text = SiInt;

        // A tick box has no text of its own to show next to the number.
        if (SCheck) { sInt = iInt ? "on" : "off"; }
        // The Oddball settings mean nothing to the other game modes, whatever they hold.
        if (iIndex >= 41 && iIndex <= 44 && sGtMode != "Oddball") { sInt = "N/A"; }
        LogPropertyUpdate(sIndexName, SPrevious, SiInt, sInt, iLogCountBefore);
    }

System::Void MainForm::SetFloat(int iIndex, std::string sFloat) {
        // Convert std::string to float
        float fFloat = 0.0f;
        try {
            fFloat = std::stof(sFloat);
        }
        catch (const std::invalid_argument&) {
            DebugLog::Error("Property") << (iIndex == 0 ? "Health" : "Decimal property") << ": \"" << sFloat << "\" is not a number; the value has not been changed.";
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
            SSubItem = PropertyRow(17)->SubItems[1];
            {
                // Compared as a number, in tenths (the value is stored to one decimal
                // place). Comparing the text matched "1" at the start of "1.5", so
                // 150% was shown as 100%, as were 10 and 1.2.
                const int iTenths = static_cast<int>(std::lround(fFloat * 10.0f));
                switch (iTenths) {
                case 5:  SsFloat = "50%"; break;
                case 10: SsFloat = "100%"; break;
                case 15: SsFloat = "150%"; break;
                case 20: SsFloat = "200%"; break;
                case 30: SsFloat = "300%"; break;
                case 40: SsFloat = "400%"; break;
                default:
                    SsFloat = System::Convert::ToString(iTenths * 10) + "% (custom)";
                    break;
                }
            }
            break;
        }

        // Update UI controls
        const int iLogCountBefore = iPropertyLogCount;
        if (SCombo) {
            ClearStaleSelection(SCombo, SsFloat);
            SCombo->Text = SsFloat;
        }
        if (SSubItem) {
            System::String^ SPrevious = SSubItem->Text;
            SSubItem->Text = SfFloat;
            LogPropertyUpdate(sIndexName, SPrevious, SfFloat, Utf8(SsFloat), iLogCountBefore);
        }
    }

// True for the boxes on the Normal tab that take a typed number.
bool MainForm::IsTypedValueBox(System::Windows::Forms::ComboBox^ combo) {
        return combo == combo_scorelimit || combo == combo_timelimit || combo == combo_gtmod5 || combo == combo_friendlyfirepenalty
            || combo == combo_lives || combo == combo_respawntime || combo == combo_respawntimegrowth || combo == combo_suicidepenalty
            || combo == combo_health || combo == combo_vehiclerespawntime || combo == combo_ballcount;
    }

// A dropdown showing a value that is not one of its choices must have no choice
// selected. Otherwise it keeps the last choice picked, and picking that same
// choice again changes nothing, because the dropdown sees no change.
// Only for the typed-value boxes: their changed handlers ignore "no selection".
System::Void MainForm::ClearStaleSelection(System::Windows::Forms::ComboBox^ combo, System::String^ SText) {
        if (IsTypedValueBox(combo) && !System::String::IsNullOrEmpty(SText) && combo->SelectedIndex >= 0 && combo->FindStringExact(SText) < 0) {
            combo->SelectedIndex = -1;
        }
    }

// Typing in a dropdown does not select anything, so nothing above hears of it.
// These handlers take what was typed when Enter is pressed or the box is left.
System::Void MainForm::WireTypedValueBoxes() {
        cli::array<System::Windows::Forms::ComboBox^>^ boxes = gcnew cli::array<System::Windows::Forms::ComboBox^>(11) {
            combo_scorelimit, combo_timelimit, combo_gtmod5, combo_friendlyfirepenalty, combo_lives, combo_respawntime,
            combo_respawntimegrowth, combo_suicidepenalty, combo_health, combo_vehiclerespawntime, combo_ballcount
        };
        for each (System::Windows::Forms::ComboBox^ box in boxes) {
            box->TextUpdate += gcnew System::EventHandler(this, &MainForm::combo_typed_textupdate);
            box->Leave += gcnew System::EventHandler(this, &MainForm::combo_typed_leave);
            box->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &MainForm::combo_typed_keydown);
        }
    }

// TextUpdate is raised only when the user changes the text, not when the program does.
System::Void MainForm::combo_typed_textupdate(System::Object^ sender, System::EventArgs^ e) {
        comboTyped = safe_cast<System::Windows::Forms::ComboBox^>(sender);
    }

System::Void MainForm::combo_typed_leave(System::Object^ sender, System::EventArgs^ e) {
        if (comboTyped != nullptr && comboTyped == sender) {
            CommitTypedValue(comboTyped);
        }
    }

System::Void MainForm::combo_typed_keydown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e) {
        if (e->KeyCode == System::Windows::Forms::Keys::Enter && comboTyped != nullptr && comboTyped == sender && !comboTyped->DroppedDown) {
            e->SuppressKeyPress = true; // no beep
            CommitTypedValue(comboTyped);
        }
    }

// Stores the value typed into a box on the Normal tab, converted from the unit
// the box shows to the unit the file holds:
//   Score limit, lives, ball count   the number as typed (kills, captures, laps, minutes of score)
//   Time limit, Single Flag time     minutes, stored in ticks (5 -> 9000)
//   Penalties and respawn times      seconds, stored in ticks (5 -> 150)
//   Health                           percent, stored as a multiple (150 -> 1.5)
// Text that holds no number changes nothing, and the box goes back to the stored value.
System::Void MainForm::CommitTypedValue(System::Windows::Forms::ComboBox^ combo) {
        comboTyped = nullptr;

        int iIndex = -1; // as taken by SetInt
        int iRow = -1;   // the property's row in the Advanced list
        TypedKind kind = TypedKind::Number;
        bool bTakesNumber = true;
        const bool bHealth = (combo == combo_health);
        if (combo == combo_scorelimit) { iIndex = 1; iRow = 2; }
        else if (combo == combo_timelimit) { iIndex = 2; iRow = 3; kind = TypedKind::Minutes; }
        else if (combo == combo_gtmod5) {
            // Only Capture The Flag's Single Flag is a number (a time); the other modes have fixed choices.
            iIndex = 7; iRow = 8; kind = TypedKind::Minutes;
            bTakesNumber = (combo_gamemode->Text == "Capture The Flag");
        }
        else if (combo == combo_friendlyfirepenalty) { iIndex = 11; iRow = 12; kind = TypedKind::Seconds; }
        else if (combo == combo_lives) { iIndex = 12; iRow = 13; }
        else if (combo == combo_respawntime) { iIndex = 13; iRow = 14; kind = TypedKind::Seconds; }
        else if (combo == combo_respawntimegrowth) { iIndex = 14; iRow = 15; kind = TypedKind::Seconds; }
        else if (combo == combo_suicidepenalty) { iIndex = 15; iRow = 16; kind = TypedKind::Seconds; }
        else if (bHealth) { iRow = 17; }
        else if (combo == combo_vehiclerespawntime) { iIndex = 22; iRow = 24; kind = TypedKind::Seconds; }
        else if (combo == combo_ballcount) { iIndex = 44; iRow = 46; }
        else { return; }

        System::String^ STyped = combo->Text->Trim();

        // One of the dropdown's own choices, typed out ("None", "10 minutes"): select it.
        const int iChoice = System::String::IsNullOrEmpty(STyped) ? -1 : combo->FindStringExact(STyped);
        if (iChoice >= 0) {
            combo->SelectedIndex = -1; // so that selecting the choice is always a change
            combo->SelectedIndex = iChoice;
            return;
        }

        double dValue = 0.0;
        if (bTakesNumber && ParseTypedValue(STyped, kind, dValue)) {
            if (bHealth) {
                // Health is stored to one decimal place, so a percentage under 10 would be
                // stored as nothing. A small number without a % sign is taken as a multiple.
                const bool bMultiple = !STyped->Contains("%") && dValue < 10.0;
                SetFloat(0, std::to_string(bMultiple ? dValue : dValue / 100.0));
            }
            else {
                if (kind != TypedKind::Number) { dValue *= kTicksPerSecond; }
                dValue = System::Math::Round(dValue, System::MidpointRounding::AwayFromZero);
                if (dValue > 2147483647.0) { dValue = 2147483647.0; }
                SetInt(iIndex, static_cast<int>(dValue));
            }
            return;
        }

        // Not a number: put the stored value back in the box.
        System::String^ SStored = PropertyRow(iRow)->SubItems[1]->Text;
        DebugLog::Warning("Property") << Utf8(PropertyRow(iRow)->SubItems[0]->Text) << ": \"" << Utf8(STyped) << "\" is not a number or one of the choices; kept "
            << (System::String::IsNullOrEmpty(SStored) ? std::string("the value as it was") : Utf8(SStored)) << ".";
        System::UInt32 uStored = 0;
        if (bHealth) {
            if (!System::String::IsNullOrEmpty(SStored)) { SetFloat(0, Utf8(SStored)); }
        }
        else if (System::UInt32::TryParse(SStored, uStored)) {
            SetInt(iIndex, static_cast<int>(uStored));
        }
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
        // Each game mode has its own score limits and its own meaning for the five
        // modifiers. LayoutGameOptions then shows only the ones the mode uses.
        if (combo_gamemode->Text == "Slayer") {
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("5 Kills");
            combo_scorelimit->Items->Add("10 Kills");
            combo_scorelimit->Items->Add("15 Kills");
            combo_scorelimit->Items->Add("25 Kills");
            combo_scorelimit->Items->Add("50 Kills");
            check_gtmod1->Text = "Death bonus";
            check_gtmod2->Text = "Kill penalty";
            label_scorelimit->Text = "Kills to win:";
            check_gtmod3->Text = "Kill in order";
            combo_gtmod5->Text = "";
            combo_gtmod5->Items->Clear();
            banner->Image = LoadPngResource(IDB_GT2);
        } else if (combo_gamemode->Text == "Capture The Flag") {
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Capture");
            combo_scorelimit->Items->Add("3 Captures");
            combo_scorelimit->Items->Add("5 Captures");
            combo_scorelimit->Items->Add("10 Captures");
            combo_scorelimit->Items->Add("15 Captures");
            check_gtmod1->Text = "Assault";
            check_gtmod3->Text = "Flag must reset";
            check_gtmod4->Text = "Flag at home to score";
            label_scorelimit->Text = "Captures to win:";
            label_gtmod5->Text = "Single Flag:";
            combo_gtmod5->Items->Clear();
            combo_gtmod5->Items->Add("Off");
            combo_gtmod5->Items->Add("1 Minute");
            combo_gtmod5->Items->Add("2 Minutes");
            combo_gtmod5->Items->Add("3 Minutes");
            combo_gtmod5->Items->Add("5 Minutes");
            combo_gtmod5->Items->Add("10 Minutes");
            banner->Image = LoadPngResource(IDB_GT1);
        } else if (combo_gamemode->Text == "King Of The Hill") {
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Minute");
            combo_scorelimit->Items->Add("2 Minutes");
            combo_scorelimit->Items->Add("3 Minutes");
            combo_scorelimit->Items->Add("5 Minutes");
            combo_scorelimit->Items->Add("10 Minutes");
            combo_scorelimit->Items->Add("15 Minutes");
            check_gtmod1->Text = "Moving hill";
            label_scorelimit->Text = "Score to win:";
            combo_gtmod5->Text = "";
            combo_gtmod5->Items->Clear();
            banner->Image = LoadPngResource(IDB_GT4);
        } else if (combo_gamemode->Text == "Oddball") {
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Minute");
            combo_scorelimit->Items->Add("2 Minutes");
            combo_scorelimit->Items->Add("3 Minutes");
            combo_scorelimit->Items->Add("5 Minutes");
            combo_scorelimit->Items->Add("10 Minutes");
            combo_scorelimit->Items->Add("15 Minutes");
            check_gtmod1->Text = "Random start";
            label_scorelimit->Text = "Minutes to win:";
            label_gtmod5->Text = "Speed with ball:";
            combo_gtmod5->Items->Clear();
            combo_gtmod5->Items->Add("Slow");
            combo_gtmod5->Items->Add("Normal");
            combo_gtmod5->Items->Add("Fast");
            banner->Image = LoadPngResource(IDB_GT3);
        } else if (combo_gamemode->Text == "Race") {
            combo_scorelimit->Items->Clear();
            combo_scorelimit->Items->Add("1 Lap");
            combo_scorelimit->Items->Add("3 Laps");
            combo_scorelimit->Items->Add("5 Laps");
            combo_scorelimit->Items->Add("10 Laps");
            combo_scorelimit->Items->Add("15 Laps");
            combo_scorelimit->Items->Add("25 Laps");
            label_gtmod5->Text = "Team scoring:";
            label_scorelimit->Text = "Laps to win:";
            combo_gtmod5->Items->Clear();
            combo_gtmod5->Items->Add("Minimum");
            combo_gtmod5->Items->Add("Maximum");
            combo_gtmod5->Items->Add("Sum");
            banner->Image = LoadPngResource(IDB_GT5);
        } else {
            combo_gtmod5->Text = "";
            label_scorelimit->Text = "Score limit:";
            banner->Image = LoadPngResource(IDB_GT0);
        }
        combo_scorelimit_changed(sender, e);
        SGtMode = combo_gamemode->Text;
        SetInt(0, combo_gamemode->SelectedIndex + 1);
        LayoutGameOptions();

        // Capture The Flag is always a team game.
        if (combo_gamemode->Text == "Capture The Flag" && PropertyRow(9)->SubItems[1]->Text != "1") {
            SetInt(8, 1);
        }

        // A gametype of another mode has no balls. Give Oddball the game's own default of one.
        if (combo_gamemode->Text == "Oddball" && PropertyRow(46)->SubItems[1]->Text == "0") {
            SetInt(44, 1);
        }

        // The modifier 5 dropdown (Single Flag, Speed with ball or Team scoring) has
        // just been given this mode's list of choices: show the stored value in it.
        System::String^ SModifier5 = PropertyRow(8)->SubItems[1]->Text;
        int iModifier5 = 0;
        if (!System::String::IsNullOrEmpty(SModifier5) && System::Int32::TryParse(SModifier5, iModifier5)) {
            SetInt(7, iModifier5);
        }
        // Modifier 1 is a dropdown for Race (three race types) and a checkbox for the
        // other modes. Bring whichever one is now showing in line with the stored value.
        System::String^ SModifier1 = PropertyRow(4)->SubItems[1]->Text;
        int iModifier1 = 0;
        if (!System::String::IsNullOrEmpty(SModifier1) && System::Int32::TryParse(SModifier1, iModifier1)) {
            if (combo_gamemode->Text == "Race") {
                SetInt(3, iModifier1);
            } else {
                SetInt(3, (iModifier1 == 1) ? 1 : 0);
            }
        }
	}

// Creates the Game options controls that only some game modes use. They are made
// here, not in the designer, because LayoutGameOptions positions them anyway.
System::Void MainForm::CreateGameOptionControls() {
    if (combo_gtmod1 != nullptr) {
        return;
    }

    label_gtmod1 = gcnew System::Windows::Forms::Label();
    label_gtmod1->AutoSize = true;
    label_gtmod1->Text = "Race type:";
    combo_gtmod1 = gcnew System::Windows::Forms::ComboBox();
    combo_gtmod1->Size = System::Drawing::Size(110, 21);
    combo_gtmod1->Items->AddRange(gcnew cli::array<System::Object^>(3) { "Normal", "Any Order", "Rally" });
    combo_gtmod1->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_gtmod1_changed);

    label_traitwithball = gcnew System::Windows::Forms::Label();
    label_traitwithball->AutoSize = true;
    label_traitwithball->Text = "Trait with ball:";
    combo_traitwithball = gcnew System::Windows::Forms::ComboBox();
    combo_traitwithball->Size = System::Drawing::Size(110, 21);
    combo_traitwithball->Items->AddRange(gcnew cli::array<System::Object^>(4) { "None", "Invisible", "Extra Damage", "Damage Resistant" });
    combo_traitwithball->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_traitwithball_changed);

    label_traitwithoutball = gcnew System::Windows::Forms::Label();
    label_traitwithoutball->AutoSize = true;
    label_traitwithoutball->Text = "Trait without ball:";
    combo_traitwithoutball = gcnew System::Windows::Forms::ComboBox();
    combo_traitwithoutball->Size = System::Drawing::Size(110, 21);
    combo_traitwithoutball->Items->AddRange(gcnew cli::array<System::Object^>(4) { "None", "Invisible", "Extra Damage", "Damage Resistant" });
    combo_traitwithoutball->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_traitwithoutball_changed);

    label_oddballtype = gcnew System::Windows::Forms::Label();
    label_oddballtype->AutoSize = true;
    label_oddballtype->Text = "Ball type:";
    combo_oddballtype = gcnew System::Windows::Forms::ComboBox();
    combo_oddballtype->Size = System::Drawing::Size(110, 21);
    combo_oddballtype->Items->AddRange(gcnew cli::array<System::Object^>(3) { "Normal", "Reverse Tag", "Juggernaut" });
    combo_oddballtype->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_oddballtype_changed);

    // The game allows 1 to 16 balls.
    label_ballcount = gcnew System::Windows::Forms::Label();
    label_ballcount->AutoSize = true;
    label_ballcount->Text = "Ball spawn count:";
    // A dropdown like the other settings, so a value outside 1 to 16 can be
    // shown as "32 (custom)".
    combo_ballcount = gcnew System::Windows::Forms::ComboBox();
    combo_ballcount->Size = System::Drawing::Size(110, 21);
    for (int iBalls = 1; iBalls <= 16; iBalls++) {
        combo_ballcount->Items->Add(System::Convert::ToString(iBalls));
    }
    combo_ballcount->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_ballcount_changed);

    group_game->Controls->AddRange(gcnew cli::array<System::Windows::Forms::Control^>(10) {
        label_gtmod1, combo_gtmod1, label_traitwithball, combo_traitwithball, label_traitwithoutball, combo_traitwithoutball,
        label_oddballtype, combo_oddballtype, label_ballcount, combo_ballcount
    });

    LayoutGameOptions();
}

// Lays out the Game options box. The left-hand column holds the settings every
// mode has: Game mode, Team play, Time limit and the score to win (plus Ball type
// for Oddball, which has too many settings for one column). The right-hand column
// holds the rest for the current mode, in the same order and with the same names
// as the game's own gametype menu. Everything else is hidden.
System::Void MainForm::LayoutGameOptions() {
    using System::Windows::Forms::Control;
    if (combo_gtmod1 == nullptr) {
        return; // CreateGameOptionControls has not run yet
    }

    cli::array<Control^>^ all = gcnew cli::array<Control^>(16) {
        check_gtmod1, check_gtmod2, check_gtmod3, check_gtmod4, label_gtmod1, combo_gtmod1, label_gtmod5, combo_gtmod5,
        label_traitwithball, combo_traitwithball, label_traitwithoutball, combo_traitwithoutball,
        label_oddballtype, combo_oddballtype, label_ballcount, combo_ballcount
    };
    for each (Control^ control in all) {
        control->Visible = false;
    }

    // What goes in the right-hand column for this mode, in order. A label is always
    // followed by its dropdown. Modifier 5 is Single Flag, Speed with ball or Team
    // scoring, depending on the mode. The game's Force Flag Reset option for
    // Capture The Flag is left out: it is unfinished and has no setting of its own.
    cli::array<Control^>^ modeSettings;
    System::String^ SMode = combo_gamemode->Text;
    if (SMode == "Capture The Flag") {
        modeSettings = gcnew cli::array<Control^>(5) { check_gtmod1, label_gtmod5, combo_gtmod5, check_gtmod3, check_gtmod4 };
    } else if (SMode == "Slayer") {
        modeSettings = gcnew cli::array<Control^>(3) { check_gtmod1, check_gtmod3, check_gtmod2 };
    } else if (SMode == "King Of The Hill") {
        modeSettings = gcnew cli::array<Control^>(1) { check_gtmod1 };
    } else if (SMode == "Oddball") {
        modeSettings = gcnew cli::array<Control^>(9) {
            label_traitwithball, combo_traitwithball, label_traitwithoutball, combo_traitwithoutball, label_gtmod5, combo_gtmod5,
            check_gtmod1, label_ballcount, combo_ballcount
        };
    } else if (SMode == "Race") {
        modeSettings = gcnew cli::array<Control^>(4) { label_gtmod5, combo_gtmod5, label_gtmod1, combo_gtmod1 };
    } else {
        modeSettings = gcnew cli::array<Control^>(0);
    }

    // Capture The Flag is always a team game: Team play is shown ticked and cannot be changed.
    check_teamplay->Enabled = (SMode != "Capture The Flag");

    // The left-hand column comes first in the list.
    System::Collections::Generic::List<Control^>^ shown = gcnew System::Collections::Generic::List<Control^>();
    shown->Add(label_mode);
    shown->Add(combo_gamemode);
    shown->Add(check_teamplay);
    shown->Add(label_timelimit);
    shown->Add(combo_timelimit);
    shown->Add(label_scorelimit);
    shown->Add(combo_scorelimit);
    if (SMode == "Oddball") {
        shown->Add(label_oddballtype);
        shown->Add(combo_oddballtype);
    }
    const int iGenericControls = shown->Count;
    shown->AddRange(modeSettings);

    // Spacing: a labelled dropdown takes 45 pixels and a checkbox 23 (20 straight
    // after a dropdown, where it sits a little higher). A label straight after a
    // checkbox gets extra space above it, so the gap under a checkbox is the same
    // 8 pixels as the gap under a dropdown.
    const int iGapAfterCheckbox = 7;
    const int iColumnBottom = group_game->Height - 10;
    cli::array<int>^ columnX = gcnew cli::array<int>(2) { 12, 137 };
    cli::array<int>^ columnY = gcnew cli::array<int>(2) { 19, 19 };
    cli::array<bool>^ afterDropdown = gcnew cli::array<bool>(2) { false, false };
    cli::array<bool>^ afterCheckbox = gcnew cli::array<bool>(2) { false, false };
    bool bRightColumnFull = false;
    int iTabIndex = 0;
    for (int i = 0; i < shown->Count; i++) {
        Control^ control = shown[i];
        const bool bLabelled = dynamic_cast<System::Windows::Forms::Label^>(control) != nullptr;
        int column = (i < iGenericControls || bRightColumnFull) ? 0 : 1;

        // Where this entry would start and end in its column.
        int iTop = columnY[column] + (bLabelled ? (afterCheckbox[column] ? iGapAfterCheckbox : 0) : (afterDropdown[column] ? 2 : 5));
        int iBottom = iTop + (bLabelled ? 37 : 17);
        if (column == 1 && iBottom > iColumnBottom) {
            // The right-hand column is full: the rest carries on at the bottom of
            // the left-hand column. No mode needs this at present.
            bRightColumnFull = true;
            column = 0;
            iTop = columnY[column] + (bLabelled ? (afterCheckbox[column] ? iGapAfterCheckbox : 0) : (afterDropdown[column] ? 2 : 5));
        }

        const int x = columnX[column];
        if (bLabelled) {
            Control^ dropdown = shown[++i];
            control->Location = System::Drawing::Point(x - 3, iTop);
            control->TabIndex = iTabIndex++;
            dropdown->Location = System::Drawing::Point(x, iTop + 16);
            dropdown->TabIndex = iTabIndex++;
            dropdown->Visible = true;
            columnY[column] = iTop + 45;
        } else {
            control->Location = System::Drawing::Point(x, iTop);
            control->TabIndex = iTabIndex++;
            columnY[column] = iTop + 18;
        }
        afterDropdown[column] = bLabelled;
        afterCheckbox[column] = !bLabelled;
        control->Visible = true;
    }

    // The modifier controls start out disabled in the designer.
    for (int i = 0; i < 16; i++) {
        all[i]->Enabled = true;
    }
}
System::Void MainForm::combo_gtmod1_changed(System::Object^ sender, System::EventArgs^ e) {
    // Race type. The dropdown is only shown for Race.
    if (combo_gamemode->Text == "Race" && combo_gtmod1->SelectedIndex >= 0) {
        SetInt(3, combo_gtmod1->SelectedIndex);
    }
}

System::Void MainForm::combo_traitwithball_changed(System::Object^ sender, System::EventArgs^ e) {
    if (combo_traitwithball->SelectedIndex >= 0) {
        SetInt(41, combo_traitwithball->SelectedIndex);
    }
}

System::Void MainForm::combo_traitwithoutball_changed(System::Object^ sender, System::EventArgs^ e) {
    if (combo_traitwithoutball->SelectedIndex >= 0) {
        SetInt(42, combo_traitwithoutball->SelectedIndex);
    }
}

System::Void MainForm::combo_oddballtype_changed(System::Object^ sender, System::EventArgs^ e) {
    if (combo_oddballtype->SelectedIndex >= 0) {
        SetInt(43, combo_oddballtype->SelectedIndex);
    }
}

System::Void MainForm::combo_ballcount_changed(System::Object^ sender, System::EventArgs^ e) {
    // The list holds 1 to 16 in order, so the value is the position plus one.
    if (combo_ballcount->SelectedIndex >= 0) {
        SetInt(44, combo_ballcount->SelectedIndex + 1);
    }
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
    if (combo_gtmod5->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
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
    if (combo_friendlyfirepenalty->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    int ifriendlyfirepenalty_ticks = 0;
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
    if (combo_lives->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    int iLives = 0;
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
    if (combo_respawntime->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    int iRespawnTimeTicks = 0;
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
    if (combo_respawntimegrowth->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    int iRespawnTimeGrowthTicks = 0;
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
    if (combo_suicidepenalty->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    int iSuicidePenalty = 0;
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
    if (combo_health->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    float fHealth = 1.0f;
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
    if (combo_vehiclerespawntime->SelectedIndex < 0) { return; } // nothing selected: a custom value is showing
    int iVehicleRespawnTime = 0;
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
