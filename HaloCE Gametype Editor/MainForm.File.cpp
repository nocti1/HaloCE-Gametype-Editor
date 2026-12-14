// file open/save handlers.
#include "MainForm.h"

#include <cstring>

namespace HaloCEGametypeEditor {

System::Void MainForm::tab_file_click(System::Object^ sender, System::EventArgs^ e) {
        Gametype gametype = Gametype(); // Re-initialise to default values
        std::vector<Gametype> gametypes;
        if (tab_file->SelectedIndex == 0) {
            DebugLog::Info("File") << "Open: choosing a gametype file.";
            OpenFileDialog^ openFileDialog1 = gcnew OpenFileDialog();

            //openFileDialog1->InitialDirectory = "C:\\"; // Set the initial directory if needed.
            openFileDialog1->Filter = "Halo Gametypes|blam.lst|All Files|*.*"; // Filter for gametypes, or other files (if you want it to fail later)
            openFileDialog1->Title = "Select a gametype's blam.lst file";

            if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                // User selected a file.
                String^ selectedFileName = openFileDialog1->FileName;
                SFilePath = selectedFileName;
                DebugLog::Info("File") << "Opening " << Utf8(selectedFileName);

                // Check if the selected file name is "blam.lst".
                if (Path::GetFileName(selectedFileName) == "blam.lst") {
			        //MessageBox::Show(selectedFileName, "Valid gametype selected", MessageBoxButtons::OK, MessageBoxIcon::Information);
                    // Convert System::String^ to std::string
                    const std::wstring filePath = ConvertSystemStringToWString(selectedFileName);

                    Gametype gametype = {}; // Create an instance of the Gametype struct and initialize
            
                    if (!GametypeFile::Read(filePath, gametypes)) {
                        MessageBox::Show("Unable to read any gametype data from this file. It may be empty, damaged or in use by another application.", "Unable to open gametype", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    }
                    if (!gametypes.empty()) {
                        for (Gametype& gametype : gametypes) {
                            SettingsStore::IncrementInt("LoadCount");

                            // Which game the file is for. From here on the record is
                            // in the Custom Edition layout whichever game it came from.
                            bool bCrcValid = false;
                            const GameVersion fileVersion = GametypeFile::DetectVersion(gametype, GameVersion::CustomEdition, &bCrcValid);
                            // Custom Edition keeps its checksum at 0xD8 and Combat Evolved at 0x98.
                            DebugLog::Info("File") << "The file is for " << (fileVersion == GameVersion::CombatEvolved ? "Halo Combat Evolved" : "Halo Custom Edition")
                                                   << (bCrcValid ? " (its checksum is correct)." : " (a guess from where its settings are: neither game's checksum is correct).");
                            DebugLog::Debug("File") << "Checksum stored at 0xD8: " << DebugLog::Hex(gametype.CRC) << ", calculated: " << DebugLog::Hex(GametypeFile::CalculateCRC(gametype))
                                                    << ". Checksum stored at 0x98: " << DebugLog::Hex(gametype.CombatEvolvedCRC) << ".";
                            if (fileVersion == GameVersion::CombatEvolved) {
                                GametypeFile::FromCombatEvolved(gametype);
                            }
                            SetGametypeGame(static_cast<int>(fileVersion));

                            int iGtMod1 = static_cast<int>(gametype.GtMod1);
                            int iGtMod2 = static_cast<int>(gametype.GtMod2);
                            int iGtMod3 = static_cast<int>(gametype.GtMod3);
                            int iGtMod4 = static_cast<int>(gametype.GtMod4);

                            // Gametype name
                            System::String^ name = gcnew System::String(gametype.Name);
                            SetName(name);

                            // Game Mode
                            SGtMode = System::Convert::ToString(static_cast<UInt32>(gametype.GameMode));
                            SetInt(0, gametype.GameMode);

                            // Team play
                            SetInt(8, gametype.TeamPlay);

                            // Parameters
                            unsigned char byte = (gametype.Parameters >> 0) & 0xFF;
                            unsigned char reversedByte = 0;
                            for (int i = 0; i < 8; i++) {
                                reversedByte |= ((byte >> i) & 1) << (7 - i);
                            }
                            std::bitset<8> reversedBinaryByte(byte);
                            DebugLog::Debug("File") << "Parameters: " << DebugLog::Hex(gametype.Parameters) << "; its first byte, bits 7 to 0: " << reversedBinaryByte.to_string();
                            // 0 = Other players on radar, 1 = Friend indicators on screen, 2 = Infinite grenades, 3 = No shields, 4 = Invisible players
                            // 5 = Starting equipment (1 = generic, 0 = custom), 6 = Only friends on radar, 7 = Unknown
                            bool bShowRadar = reversedBinaryByte.test(0);
                            bool bFriendIndicatorsOnScreen = reversedBinaryByte.test(1);
                            bool bInfiniteGrenades = reversedBinaryByte.test(2);
                            bool bNoShields = reversedBinaryByte.test(3);
                            bool bInvisiblePlayers = reversedBinaryByte.test(4);
                            bool bCustomStartingEquipment = reversedBinaryByte.test(5);
                            bool bAllPlayersOnRadar = reversedBinaryByte.test(6);
                            bool bUnknown = reversedBinaryByte.test(7);

                            // The names here say what a set bit means, which for bits 5 and 6 is
                            // the opposite of what the variables above are called.
                            DebugLog::Debug("File") << "  bit 0 motion tracker on: " << bShowRadar << ", bit 1 friend indicators on screen: " << bFriendIndicatorsOnScreen
                                                    << ", bit 2 infinite grenades: " << bInfiniteGrenades << ", bit 3 no shields: " << bNoShields;
                            DebugLog::Debug("File") << "  bit 4 invisible players: " << bInvisiblePlayers << ", bit 5 generic starting equipment: " << bCustomStartingEquipment
                                                    << ", bit 6 only friends on motion tracker: " << bAllPlayersOnRadar << ", bit 7 (unknown): " << bUnknown;

                            if (bAllPlayersOnRadar == 1) {
                                SetInt(39, 0);
                            } else {
                                SetInt(39, 1);
                            }
                            SetInt(38, bShowRadar);
                            
                            SetInt(40, bFriendIndicatorsOnScreen);
                            SetInt(21, bInfiniteGrenades);

                            if (bNoShields == 1) {
                                SetInt(16, 0);
                            }
                            else {
                                SetInt(16, 1);
                            }

                            SetInt(18, bInvisiblePlayers);
                            
                            if (bCustomStartingEquipment == 1) {
                                SetInt(20, 0);
                            }
                            else {
                                SetInt(20, 1);
                            }

                            // Navigation objectives
                            SetInt(37, gametype.NavIndicator);
                            
                            // Odd man out
                            SetInt(17, gametype.OddManOut);

                            // Respawn time growth
                            SetInt(14, gametype.RespawnTimeGrowth);

                            // Respawn time
                            SetInt(13, gametype.RespawnTime);

                            // Suicide penalty
                            SetInt(15, gametype.SuicidePenalty);

                            // Number of lives
                            SetInt(12, gametype.NumLives);

                            // Health
                            SetFloat(0, std::to_string(gametype.Health));

                            // Score limit
                            SetInt(1, gametype.ScoreLimit);

                            // Weapon set
                            SetInt(19, gametype.WeaponSet);

                            // Vehicle respawn time
                            SetInt(22, gametype.VehicleRespawnTime);

                            // RedVehicles
                            std::stringstream ssrv;
                            ssrv << std::hex << gametype.RedVehicles;
                            std::string sRedVehiclesHex = ssrv.str();
                            int iRedVehicleSet = GametypeFile::GetVehicleValue(gametype.RedVehicles, 1);
                            int iRedHogs = GametypeFile::GetVehicleValue(gametype.RedVehicles, 2);
                            int iRedGhosts = GametypeFile::GetVehicleValue(gametype.RedVehicles, 3);
                            int iRedScorpions = GametypeFile::GetVehicleValue(gametype.RedVehicles, 4);
                            int iRedRocketHogs = GametypeFile::GetVehicleValue(gametype.RedVehicles, 5);
                            int iRedBanshees = GametypeFile::GetVehicleValue(gametype.RedVehicles, 6);
                            int iRedTurrets = GametypeFile::GetVehicleValue(gametype.RedVehicles, 7);
                            
                            char cRedVehicleSet = sRedVehiclesHex[sRedVehiclesHex.length() - 1];
                            int iRedActualVehicleSet = cRedVehicleSet - '0';
                            SetInt(23, iRedActualVehicleSet);
                            if (iRedActualVehicleSet == 8) {
                                SetInt(24, iRedHogs);
                                SetInt(25, iRedGhosts);
                                SetInt(26, iRedScorpions);
                                SetInt(27, iRedRocketHogs);
                                SetInt(28, iRedBanshees);
                                SetInt(29, iRedTurrets);
                            }

                            // BlueVehicles: always load, even for free-for-all, so the Advanced list is never empty
                            {
                                std::stringstream ssbv;
                                ssbv << std::hex << gametype.BlueVehicles;
                                std::string sBlueVehiclesHex = ssbv.str();
                                int iBlueActualVehicleSet = sBlueVehiclesHex.empty() ? 0 : (sBlueVehiclesHex.back() - '0');
                                if (iBlueActualVehicleSet < 0 || iBlueActualVehicleSet > 8) iBlueActualVehicleSet = static_cast<int>(gametype.BlueVehicles & 0xF) <= 8 ? static_cast<int>(gametype.BlueVehicles & 0xF) : 0;
                                SetInt(30, iBlueActualVehicleSet);
                                if (iBlueActualVehicleSet == 8) {
                                    SetInt(31, GametypeFile::GetVehicleValue(gametype.BlueVehicles, 2));
                                    SetInt(32, GametypeFile::GetVehicleValue(gametype.BlueVehicles, 3));
                                    SetInt(33, GametypeFile::GetVehicleValue(gametype.BlueVehicles, 4));
                                    SetInt(34, GametypeFile::GetVehicleValue(gametype.BlueVehicles, 5));
                                    SetInt(35, GametypeFile::GetVehicleValue(gametype.BlueVehicles, 6));
                                    SetInt(36, GametypeFile::GetVehicleValue(gametype.BlueVehicles, 7));
                                }
                            }

                            if (gametype.TeamPlay == 1) {
                                group_redteam->Text = "Red team";
                                group_blueteam->Text = "Blue team";
                                combo_blueteam_vehicleset->Enabled = true;
                            } else {
                                group_redteam->Text = "Free for all";
                                group_blueteam->Text = "Unused";
                                combo_blueteam_vehicleset->Enabled = false;
                                num_blueteam_warthog->Enabled = false;
                                num_blueteam_ghost->Enabled = false;
                                num_blueteam_scorpion->Enabled = false;
                                num_blueteam_rockethog->Enabled = false;
                                num_blueteam_banshee->Enabled = false;
                                num_blueteam_gunturret->Enabled = false;
                            }

                            // Friendly fire
                            SetInt(10, gametype.FriendlyFire);

                            // Friendly fire penalty
                            SetInt(11, gametype.FriendlyFirePenalty);
                          
                            // Team balance
                            SetInt(9, gametype.TeamBalance);

                            // Time limit
                            SetInt(2, gametype.TimeLimit);

                            // For Slayer, modifiers 1 and 2 are stored the other way round
                            // from how they are shown (0 in the file is 1 in the list).
                            DebugLog::Debug("File") << "Modifier actual values from file: 1 = " << iGtMod1 << ", 2 = " << iGtMod2 << ", 3 = " << iGtMod3 << ", 4 = " << iGtMod4
                                                    << ", 5 = " << static_cast<unsigned int>(gametype.GtMod5) << (gametype.GameMode == 2 ? " (in Slayer, modifiers 1 & 2 are inverted)" : "");

                            if (gametype.GameMode == 2) {
                                check_gtmod1->Checked = (iGtMod1 == 1) ? false : true;
                                check_gtmod2->Checked = (iGtMod2 == 1) ? false : true;
                                check_gtmod3->Checked = (iGtMod3 == 1) ? true : false;
                                check_gtmod4->Checked = (iGtMod4 == 1) ? true : false;
                                PropertyRow(4)->SubItems[1]->Text = (iGtMod1 == 1) ? System::Convert::ToString(0) : System::Convert::ToString(1);
                                PropertyRow(5)->SubItems[1]->Text = (iGtMod2 == 1) ? System::Convert::ToString(0) : System::Convert::ToString(1);
                                PropertyRow(6)->SubItems[1]->Text = System::Convert::ToString(iGtMod3);
                                PropertyRow(7)->SubItems[1]->Text = System::Convert::ToString(iGtMod4);
                                PropertyRow(8)->SubItems[1]->Text = System::Convert::ToString(static_cast<UInt32>(gametype.GtMod5));
                            } else {
                                check_gtmod1->Checked = (iGtMod1 == 1) ? true : false;
                                check_gtmod2->Checked = (iGtMod2 == 1) ? true : false;
                                check_gtmod3->Checked = (iGtMod3 == 1) ? true : false;
                                check_gtmod4->Checked = (iGtMod4 == 1) ? true : false;
                                PropertyRow(4)->SubItems[1]->Text = System::Convert::ToString(iGtMod1);
                                PropertyRow(5)->SubItems[1]->Text = System::Convert::ToString(iGtMod2);
                                PropertyRow(6)->SubItems[1]->Text = System::Convert::ToString(iGtMod3);
                                PropertyRow(7)->SubItems[1]->Text = System::Convert::ToString(iGtMod4);
                                PropertyRow(8)->SubItems[1]->Text = System::Convert::ToString(static_cast<UInt32>(gametype.GtMod5));
                            }

                            if (gametype.GameMode == 5) {
                                // Race type: show it in its dropdown on the Normal tab
                                SetInt(3, iGtMod1);
                            }

                            SetInt(7, gametype.GtMod5);

                            // Oddball-only settings (zero for the other game modes)
                            SetInt(41, gametype.OddballTraitWithBall);
                            SetInt(42, gametype.OddballTraitWithoutBall);
                            SetInt(43, gametype.OddballType);
                            SetInt(44, gametype.OddballBallCount);
                            
                            label_save_no->Visible = false;
                            label_saveas_no->Visible = false;

                            if (!bCrcValid) {
                                DebugLog::Warning("File") << "Checksum mismatch! The file was changed by something that did not update its checksum, or it is damaged. Save to update the checksum.";
                                label_warning->Text = "CRC mismatch!";
                                // Get a system icon (e.g., information icon)
                                System::Drawing::Icon^ infoIcon = System::Drawing::SystemIcons::Warning;

                                // Convert the System::Drawing::Icon to a Bitmap
                                System::Drawing::Bitmap^ originalBitmap = gcnew System::Drawing::Bitmap(infoIcon->ToBitmap());

                                // Create a new Bitmap with half the size
                                System::Drawing::Bitmap^ scaledBitmap = gcnew System::Drawing::Bitmap(originalBitmap->Width / 1.75, originalBitmap->Height / 1.75);

                                // Create a Graphics object to perform the scaling
                                System::Drawing::Graphics^ graphics = System::Drawing::Graphics::FromImage(scaledBitmap);

                                // Draw the original image onto the scaled Bitmap with half the size
                                graphics->DrawImage(originalBitmap, 0, 0, scaledBitmap->Width, scaledBitmap->Height);

                                // Set the PictureBox's Image property
                                picbox_notify->Image = scaledBitmap;
                            } else {
                                label_warning->Text = "";
                                picbox_notify->Image = nullptr;
                            }

                            UpdateBanner();
                            DebugLog::Info("File") << "Opened \"" << Utf8(name) << "\" from " << Utf8(selectedFileName);

                            break; // a file holds one gametype
                        }
                    }


                }
                else {
                    DebugLog::Warning("File") << "Not opened: the file must be named blam.lst, and this one is " << Utf8(Path::GetFileName(selectedFileName)) << ".";
			        MessageBox::Show("Please select a valid Halo gametype file. (blam.lst)\n\nBy default they are located in C:\\Users\\<username>\\Documents\\My Games\\Halo CE\\savegames\\<gametype>\\blam.lst for Halo Custom Edition, and in My Games\\Halo\\savegames for Halo Combat Evolved.", "Invalid gametype selected", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
            else {
                DebugLog::Info("File") << "Open cancelled.";
            }
        } else if (tab_file->SelectedIndex > 0) {
            System::String^ SNewFilePath;
            std::wstring sNewFilePath;
            if (tab_file->SelectedIndex == 1) {
                DebugLog::Info("File") << "Save: " << (System::String::IsNullOrEmpty(SFilePath) ? std::string("no gametype is open") : Utf8(SFilePath));
            } else if (tab_file->SelectedIndex == 2) {
                DebugLog::Info("File") << "Save As: choosing where to save.";
                SaveFileDialog^ saveFileDialog1 = gcnew SaveFileDialog();
                // One file type per game; choosing one sets which game the gametype is saved for.
                saveFileDialog1->Filter = "Halo Custom Edition Gametypes|blam.lst|Halo Combat Evolved Gametypes|blam.lst|All Files|*.*";
                saveFileDialog1->FilterIndex = iGametypeGame + 1;
                if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                    SNewFilePath = saveFileDialog1->FileName;
                    sNewFilePath = ConvertSystemStringToWString(SNewFilePath);
                    DebugLog::Info("File") << "Save As: " << Utf8(SNewFilePath);
                    if (saveFileDialog1->FilterIndex == 1 || saveFileDialog1->FilterIndex == 2) {
                        SetGametypeGame(saveFileDialog1->FilterIndex - 1);
                    }
                }
                else {
                    DebugLog::Info("File") << "Save As cancelled.";
                }
            }

            std::wstring filePath = ConvertSystemStringToWString(SFilePath);

            std::vector<unsigned char> rawFile; // whole original file, so unused padding is preserved
            try {
            if (!GametypeFile::Read(filePath, gametypes, &rawFile)) {
                throw std::runtime_error("Unable to read the gametype being edited. Open a valid gametype before saving.");
            }
            {
                for (Gametype& gametype : gametypes) {
                    // The record exactly as it is in the file, to tell whether anything changed.
                    const Gametype original = gametype;
                    const GameVersion fileVersion = GametypeFile::DetectVersion(original, GameVersion::CustomEdition);
                    if (fileVersion == GameVersion::CombatEvolved) {
                        GametypeFile::FromCombatEvolved(gametype);
                    }

                    // Copy data from interface to gametype struct
                    
                    // Name
                    System::String^ textValue = text_name->Text;
                    pin_ptr<const wchar_t> wch = PtrToStringChars(textValue);
                    wcscpy_s(gametype.Name, wch);

                    // GameMode
                    String^ SGameMode = PropertyRow(1)->SubItems[1]->Text;
                    gametype.GameMode = Convert::ToUInt32(SGameMode);

                    // TeamPlay
                    String^ STeamPlay = PropertyRow(9)->SubItems[1]->Text;
                    gametype.TeamPlay = Convert::ToUInt32(STeamPlay);

                    // Parameters
                    bool bShowRadar = (PropertyRow(40)->SubItems[1]->Text == "1");
                    bool bFriendIndicatorsOnScreen = (PropertyRow(42)->SubItems[1]->Text == "1");
                    bool bInfiniteGrenades = (PropertyRow(23)->SubItems[1]->Text == "1");
                    bool bNoShields = (PropertyRow(18)->SubItems[1]->Text == "0");
                    bool bInvisiblePlayers = (PropertyRow(20)->SubItems[1]->Text == "1");
                    bool bCustomStartingEquipment = (PropertyRow(22)->SubItems[1]->Text == "0");
                    bool bAllPlayersOnRadar = (PropertyRow(41)->SubItems[1]->Text == "0");
                    bool bUnknown = false;

                    // Create a reversed binary byte
                    unsigned char reversedBinaryByte = 0;

                    // Set the bits based on boolean values
                    reversedBinaryByte |= (bShowRadar ? 1 : 0) << 0;
                    reversedBinaryByte |= (bFriendIndicatorsOnScreen ? 1 : 0) << 1;
                    reversedBinaryByte |= (bInfiniteGrenades ? 1 : 0) << 2;
                    reversedBinaryByte |= (bNoShields ? 1 : 0) << 3;
                    reversedBinaryByte |= (bInvisiblePlayers ? 1 : 0) << 4;
                    reversedBinaryByte |= (bCustomStartingEquipment ? 1 : 0) << 5;
                    reversedBinaryByte |= (bAllPlayersOnRadar ? 1 : 0) << 6;
                    reversedBinaryByte |= (bUnknown ? 1 : 0) << 7;

                    // Output the reversed binary byte
                    std::bitset<8> reversedBinaryByteBitset(reversedBinaryByte);
                    DebugLog::Debug("File") << "Parameters to save: " << DebugLog::Hex(reversedBinaryByte) << "; bits 7 to 0: " << reversedBinaryByteBitset.to_string();
                    unsigned int reversedParameters = reversedBinaryByte;
                    gametype.Parameters = reversedParameters;

                    // NavIndicator
                    String^ SNavIndicator = PropertyRow(39)->SubItems[1]->Text;
                    gametype.NavIndicator = Convert::ToUInt32(SNavIndicator);

                    // OddManOut
                    String^ SOddManOut = PropertyRow(19)->SubItems[1]->Text;
                    gametype.OddManOut = Convert::ToUInt32(SOddManOut);

                    // RespawnTimeGrowth
                    String^ SRespawnTimeGrowth = PropertyRow(15)->SubItems[1]->Text;
                    gametype.RespawnTimeGrowth = Convert::ToUInt32(SRespawnTimeGrowth);

                    // RespawnTime
                    String^ SRespawnTime = PropertyRow(14)->SubItems[1]->Text;
                    gametype.RespawnTime = Convert::ToUInt32(SRespawnTime);

                    // SuicidePenalty
                    String^ SSuicidePenalty = PropertyRow(16)->SubItems[1]->Text;
                    gametype.SuicidePenalty = Convert::ToUInt32(SSuicidePenalty);

                    // NumLives
                    String^ SNumLives = PropertyRow(13)->SubItems[1]->Text;
                    gametype.NumLives = Convert::ToUInt32(SNumLives);

                    // Health
                    String^ SHealth = PropertyRow(17)->SubItems[1]->Text;
                    gametype.Health = Convert::ToSingle(SHealth);

                    // ScoreLimit
                    String^ SScoreLimit = PropertyRow(2)->SubItems[1]->Text;
                    gametype.ScoreLimit = Convert::ToUInt32(SScoreLimit);

                    // WeaponSet
                    String^ SWeaponSet = PropertyRow(21)->SubItems[1]->Text;
                    gametype.WeaponSet = Convert::ToUInt32(SWeaponSet);

                    // RedVehicles
                    int iRedVehicleSet = Convert::ToUInt32(PropertyRow(25)->SubItems[1]->Text);
                    int iRedWarthogs = Convert::ToUInt32(PropertyRow(26)->SubItems[1]->Text);
                    int iRedGhosts = Convert::ToUInt32(PropertyRow(27)->SubItems[1]->Text);
                    int iRedScorpions = Convert::ToUInt32(PropertyRow(28)->SubItems[1]->Text);
                    int iRedRocketHogs = Convert::ToUInt32(PropertyRow(29)->SubItems[1]->Text);
                    int iRedBanshees = Convert::ToUInt32(PropertyRow(30)->SubItems[1]->Text);
                    int iRedTurrets = Convert::ToUInt32(PropertyRow(31)->SubItems[1]->Text);
                    if (iRedVehicleSet != 8) {
                        iRedWarthogs = 4; iRedGhosts = 4; iRedScorpions = 4; iRedRocketHogs = 4; iRedBanshees = 4; iRedTurrets = 4;
                    }
                    gametype.RedVehicles = GametypeFile::SetVehicleValue(0, iRedVehicleSet, iRedWarthogs, iRedGhosts, iRedScorpions, iRedRocketHogs, iRedBanshees, iRedTurrets);

                    // BlueVehicles
                    int iBlueVehicleSet = Convert::ToUInt32(PropertyRow(32)->SubItems[1]->Text);
                    int iBlueWarthogs = Convert::ToUInt32(PropertyRow(33)->SubItems[1]->Text);
                    int iBlueGhosts = Convert::ToUInt32(PropertyRow(34)->SubItems[1]->Text);
                    int iBlueScorpions = Convert::ToUInt32(PropertyRow(35)->SubItems[1]->Text);
                    int iBlueRocketHogs = Convert::ToUInt32(PropertyRow(36)->SubItems[1]->Text);
                    int iBlueBanshees = Convert::ToUInt32(PropertyRow(37)->SubItems[1]->Text);
                    int iBlueTurrets = Convert::ToUInt32(PropertyRow(38)->SubItems[1]->Text);
                    if (iBlueVehicleSet != 8) {
                        iBlueWarthogs = 4; iBlueGhosts = 4; iBlueScorpions = 4; iBlueRocketHogs = 4; iBlueBanshees = 4; iBlueTurrets = 4;
                    }
                    gametype.BlueVehicles = GametypeFile::SetVehicleValue(0, iBlueVehicleSet, iBlueWarthogs, iBlueGhosts, iBlueScorpions, iBlueRocketHogs, iBlueBanshees, iBlueTurrets);

                    // VehicleRespawnTime
                    String^ SVehicleRespawnTime = PropertyRow(24)->SubItems[1]->Text;
                    gametype.VehicleRespawnTime = Convert::ToUInt32(SVehicleRespawnTime);

                    // FriendlyFire
                    String^ SFriendlyFire = PropertyRow(11)->SubItems[1]->Text;
                    gametype.FriendlyFire = Convert::ToUInt32(SFriendlyFire);

                    // FriendlyFirePenalty
                    String^ SFriendlyFirePenalty = PropertyRow(12)->SubItems[1]->Text;
                    gametype.FriendlyFirePenalty = Convert::ToUInt32(SFriendlyFirePenalty);

                    // TeamBalance
                    String^ STeamBalance = PropertyRow(10)->SubItems[1]->Text;
                    gametype.TeamBalance = Convert::ToUInt32(STeamBalance);

                    // TimeLimit
                    String^ STimeLimit = PropertyRow(3)->SubItems[1]->Text;
                    gametype.TimeLimit = Convert::ToUInt32(STimeLimit);


                    if (gametype.GameMode == 2) {
                        // GtMod1
                        String^ SGtMod1 = PropertyRow(4)->SubItems[1]->Text;
                        if (SGtMod1 == "1") {
                            gametype.GtMod1 = 0;
                        }
                        else {
                            gametype.GtMod1 = 1;
                        }
                        
                        // GtMod2
                        String^ SGtMod2 = PropertyRow(5)->SubItems[1]->Text;
                        if (SGtMod2 == "1") {
                            gametype.GtMod2 = 0;
                        }
                        else {
                            gametype.GtMod2 = 1;
                        }
                    }
                    else {
                        // GtMod1
                        String^ SGtMod1 = PropertyRow(4)->SubItems[1]->Text;
                        gametype.GtMod1 = static_cast<BYTE>(System::Math::Min(Convert::ToUInt32(SGtMod1), 255u)); // one byte in the file

                        // GtMod2
                        String^ SGtMod2 = PropertyRow(5)->SubItems[1]->Text;
                        gametype.GtMod2 = static_cast<BYTE>(System::Math::Min(Convert::ToUInt32(SGtMod2), 255u)); // one byte in the file
                    }
                    // GtMod3
                    String^ SGtMod3 = PropertyRow(6)->SubItems[1]->Text;
                    gametype.GtMod3 = static_cast<BYTE>(System::Math::Min(Convert::ToUInt32(SGtMod3), 255u)); // one byte in the file

                    // GtMod4
                    String^ SGtMod4 = PropertyRow(7)->SubItems[1]->Text;
                    gametype.GtMod4 = static_cast<BYTE>(System::Math::Min(Convert::ToUInt32(SGtMod4), 255u)); // one byte in the file

                    // GtMod5
                    String^ SGtMod5 = PropertyRow(8)->SubItems[1]->Text;
                    gametype.GtMod5 = Convert::ToUInt32(SGtMod5);

                    // Oddball-only settings
                    gametype.OddballTraitWithBall = Convert::ToUInt32(PropertyRow(43)->SubItems[1]->Text);
                    gametype.OddballTraitWithoutBall = Convert::ToUInt32(PropertyRow(44)->SubItems[1]->Text);
                    gametype.OddballType = Convert::ToUInt32(PropertyRow(45)->SubItems[1]->Text);
                    gametype.OddballBallCount = Convert::ToUInt32(PropertyRow(46)->SubItems[1]->Text);

                    // Arrange the record for the game it is being saved for and set its checksum.
                    const GameVersion saveVersion = static_cast<GameVersion>(iGametypeGame);
                    GametypeFile::PrepareForWrite(gametype, saveVersion, (fileVersion == saveVersion) ? &original : nullptr);
                    const bool bChanged = std::memcmp(&gametype, &original, sizeof(Gametype)) != 0;
                    DebugLog::Debug("File") << "Gametype prepared for " << (saveVersion == GameVersion::CombatEvolved ? "Halo Combat Evolved" : "Halo Custom Edition")
                                            << (fileVersion == saveVersion ? " (the same game as the file)" : " (different game from the file)") << ", checksum "
                                            << DebugLog::Hex(saveVersion == GameVersion::CombatEvolved ? gametype.CombatEvolvedCRC : gametype.CRC)
                                            << (bChanged ? "; it differs from the file." : "; it is identical to the file.");

                    if (bChanged || tab_file->SelectedIndex == 2) {
                        if (tab_file->SelectedIndex == 1) { // save
                            GametypeFile::Backup(filePath, iBackupIndex);
                        }
                        else if (tab_file->SelectedIndex == 2) {
                            // Create a new file for writing the updated data.
                            filePath = sNewFilePath;
                        }

                        if (filePath.empty()) {
                            DebugLog::Info("File") << "Nothing saved: no file was chosen.";
                        }
                        else if (!GametypeFile::Write(filePath, gametypes, rawFile, bZeroExtraBytes)) {
                            DebugLog::Error("File") << "Save failed: unable to write " << filePath;
                            using namespace InfoBox;
                            CustomInfoBox^ infoBox = gcnew CustomInfoBox();
                            infoBox->StartPosition = FormStartPosition::CenterParent; // Center the dialog
                            infoBox->Owner = this; // Set the owner to your main form
                            using namespace System;
                            using namespace System::Collections::Generic;
                            using namespace System::Windows::Forms;
                            infoBox->SetTitle("Save gametype");
                            infoBox->SetMessage("Error saving gametype! Unable to access the file. It may be in use by another application, or you may not have permission to access it.");
                            infoBox->SetWidth(470);
                            infoBox->SetIcon("Error");
                            if (infoBox->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                            }
                        }
                        else {
                            SettingsStore::IncrementInt("SaveCount");

                            picbox_notify->Image = nullptr;
                            label_warning->Text = "";
                            DebugLog::Info("File") << "Saved \"" << Utf8(text_name->Text) << "\" to " << filePath;
                            using namespace InfoBox;
                            CustomInfoBox^ infoBox = gcnew CustomInfoBox();
                            infoBox->StartPosition = FormStartPosition::CenterParent; // Center the dialog
                            infoBox->Owner = this; // Set the owner to your main form
                            using namespace System;
                            using namespace System::Collections::Generic;
                            using namespace System::Windows::Forms;
                            infoBox->SetTitle("Save gametype");
                            infoBox->SetMessage("Gametype has been saved successfully!");
                            infoBox->SetWidth(297);
                            infoBox->SetIcon("Success");
                            if (infoBox->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                            }
                        }
                    } else {
                        DebugLog::Info("File") << "Nothing saved: the gametype is identical to the one in " << filePath;
                        using namespace InfoBox;
                        CustomInfoBox^ infoBox = gcnew CustomInfoBox();
                        infoBox->StartPosition = FormStartPosition::CenterParent; // Center the dialog
                        infoBox->Owner = this; // Set the owner to your main form
                        using namespace System;
                        using namespace System::Collections::Generic;
                        using namespace System::Windows::Forms;
                        infoBox->SetTitle("Save gametype");
                        infoBox->SetMessage("Nothing saved because no changes have been made.");
                        infoBox->SetWidth(365);
                        infoBox->SetIcon("Information");
                        if (infoBox->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                        }
                    }
                    break;
                }
            }
            }
            catch (System::FormatException^) {
                ShowSaveError("One or more settings are blank or not valid numbers. Check the values in the Advanced view and try again.");
            }
            catch (System::OverflowException^) {
                ShowSaveError("One or more settings are out of range. Check the values in the Advanced view and try again.");
            }
            catch (System::Exception^ ex) {
                ShowSaveError("Error saving gametype! " + ex->Message);
            }
            catch (const std::exception& ex) {
                ShowSaveError("Error saving gametype! " + gcnew System::String(ex.what()));
            }
        }

        tab_file->SelectedIndex = -1;
    }

void MainForm::ShowSaveError(System::String^ message) {
    DebugLog::Error("File") << "Save failed: " << Utf8(message);
    using namespace InfoBox;
    CustomInfoBox^ infoBox = gcnew CustomInfoBox();
    infoBox->StartPosition = FormStartPosition::CenterParent;
    infoBox->Owner = this;
    infoBox->SetTitle("Save gametype");
    infoBox->SetMessage(message);
    infoBox->SetWidth(470);
    infoBox->SetIcon("Error");
    infoBox->ShowDialog();
}

System::Void MainForm::tab_file_mouseup(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
        tab_file->SelectedIndex = -1;
    }

System::Void MainForm::button_open_click(System::Object^ sender, System::EventArgs^ e) {
        tab_file->SelectedIndex = -1;
    }

}
