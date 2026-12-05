// file open/save handlers.
#include "MainForm.h"

namespace HaloCEGametypeEditor {

System::Void MainForm::tab_file_click(System::Object^ sender, System::EventArgs^ e) {
        Gametype gametype = Gametype(); // Re-initialise to default values
        std::vector<Gametype> gametypes;
        if (tab_file->SelectedIndex == 0) {
            std::cout << "[Open]" << std::endl;
            OpenFileDialog^ openFileDialog1 = gcnew OpenFileDialog();

            //openFileDialog1->InitialDirectory = "C:\\"; // Set the initial directory if needed.
            openFileDialog1->Filter = "HaloCE Gametype|blam.lst|All Files|*.*"; // Filter for gametypes, or other files (if you want it to fail later)
            openFileDialog1->Title = "Select a gametype's blam.lst file";

            if (openFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                // User selected a file.
                String^ selectedFileName = openFileDialog1->FileName;
                SFilePath = selectedFileName;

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
                            std::cout << "Parameters: " << gametype.Parameters << " (" << reversedBinaryByte << ")" << std::endl;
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

                            std::cout << "bShowRadar: " << bShowRadar << ", bFriendIndicatorsOnScreen: " << bFriendIndicatorsOnScreen << ", bInfiniteGrenades: " << bInfiniteGrenades << ", bNoShields: " << bNoShields << std::endl;
                            std::cout << "bInvisiblePlayers: " << bInvisiblePlayers << ", bCustomStartingEquipment: " << bCustomStartingEquipment << ", bAllPlayersOnRadar: " << bAllPlayersOnRadar << ", bUnknown: " << bUnknown << std::endl;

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

                            // Print actual gametype modifiers
                            //std::cout << "GtMod1: " << iGtMod1 << std::endl;
                            //::cout << "GtMod2: " << iGtMod2 << std::endl;
                            //std::cout << "GtMod3: " << iGtMod3 << std::endl;
                            //std::cout << "GtMod4: " << iGtMod4 << std::endl;
                            //std::cout << "GtMod5: " << gametype.GtMod5 << std::endl;

                            if (gametype.GameMode == 2) {
                                check_gtmod1->Checked = (iGtMod1 == 1) ? false : true;
                                check_gtmod2->Checked = (iGtMod2 == 1) ? false : true;
                                check_gtmod3->Checked = (iGtMod3 == 1) ? true : false;
                                check_gtmod4->Checked = (iGtMod4 == 1) ? true : false;
                                list_properties->Items[4]->SubItems[1]->Text = (iGtMod1 == 1) ? System::Convert::ToString(0) : System::Convert::ToString(1);
                                list_properties->Items[5]->SubItems[1]->Text = (iGtMod1 == 1) ? System::Convert::ToString(0) : System::Convert::ToString(1);
                                list_properties->Items[6]->SubItems[1]->Text = System::Convert::ToString(iGtMod3);
                                list_properties->Items[7]->SubItems[1]->Text = System::Convert::ToString(iGtMod4);
                                list_properties->Items[8]->SubItems[1]->Text = System::Convert::ToString(static_cast<UInt32>(gametype.GtMod5));
                            } else {
                                check_gtmod1->Checked = (iGtMod1 == 1) ? true : false;
                                check_gtmod2->Checked = (iGtMod2 == 1) ? true : false;
                                check_gtmod3->Checked = (iGtMod3 == 1) ? true : false;
                                check_gtmod4->Checked = (iGtMod4 == 1) ? true : false;
                                list_properties->Items[4]->SubItems[1]->Text = System::Convert::ToString(iGtMod1);
                                list_properties->Items[5]->SubItems[1]->Text = System::Convert::ToString(iGtMod2);
                                list_properties->Items[6]->SubItems[1]->Text = System::Convert::ToString(iGtMod3);
                                list_properties->Items[7]->SubItems[1]->Text = System::Convert::ToString(iGtMod4);
                                list_properties->Items[8]->SubItems[1]->Text = System::Convert::ToString(static_cast<UInt32>(gametype.GtMod5));
                            }

                            SetInt(7, gametype.GtMod5);
                            
                            DWORD OldCRC = gametype.NewCRC;

                            
                            uint32_t NewCRC = GametypeFile::CalculateCRC(gametype);

                            
                            gametype.NewCRC = NewCRC;

                            std::cout << "Old CRC: " << std::hex << OldCRC << std::dec << " (" << OldCRC << ")" << std::endl;
                            std::cout << "New CRC: " << std::hex << NewCRC << std::dec << " (" << NewCRC << ")" << std::endl;

                            label_save_no->Visible = false;
                            label_saveas_no->Visible = false;

                            if (OldCRC != NewCRC) {
                                std::cerr << "CRC mismatch!" << std::endl;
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

                            if (gametype.NewCRC != 0) {
                                break;
                            }
                        }
                    }
            

                }
                else {
			        MessageBox::Show("Please select a valid HaloCE gametype file. (blam.lst)\n\nBy default they are located in C:\\Users\\<username>\\Documents\\My Games\\Halo CE\\savegames\\<gametype>\\blam.lst", "Invalid gametype selected", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        } else if (tab_file->SelectedIndex > 0) {
            System::String^ SNewFilePath;
            std::wstring sNewFilePath;
            if (tab_file->SelectedIndex == 1) {
                std::cout << "[Save]" << std::endl;
            } else if (tab_file->SelectedIndex == 2) {
                std::cout << "[Save As]" << std::endl;
                SaveFileDialog^ saveFileDialog1 = gcnew SaveFileDialog();
                saveFileDialog1->Filter = "HaloCE Gametype|blam.lst|All Files|*.*"; // Filter for gametypes, or other files (if you want it to fail later)
                if (saveFileDialog1->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                    SNewFilePath = saveFileDialog1->FileName;
                    sNewFilePath = ConvertSystemStringToWString(SNewFilePath);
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
                    // Do the thing
                    // Copy data from interface to gametype struct
                    
                    // Name
                    System::String^ textValue = text_name->Text;
                    pin_ptr<const wchar_t> wch = PtrToStringChars(textValue);
                    wcscpy_s(gametype.Name, wch);

                    // GameMode
                    String^ SGameMode = list_properties->Items[1]->SubItems[1]->Text;
                    gametype.GameMode = Convert::ToUInt32(SGameMode);

                    // TeamPlay
                    String^ STeamPlay = list_properties->Items[9]->SubItems[1]->Text;
                    gametype.TeamPlay = Convert::ToUInt32(STeamPlay);

                    // Parameters
                    bool bShowRadar = (list_properties->Items[40]->SubItems[1]->Text == "1");
                    bool bFriendIndicatorsOnScreen = (list_properties->Items[42]->SubItems[1]->Text == "1");
                    bool bInfiniteGrenades = (list_properties->Items[23]->SubItems[1]->Text == "1");
                    bool bNoShields = (list_properties->Items[18]->SubItems[1]->Text == "0");
                    bool bInvisiblePlayers = (list_properties->Items[20]->SubItems[1]->Text == "1");
                    bool bCustomStartingEquipment = (list_properties->Items[22]->SubItems[1]->Text == "0");
                    bool bAllPlayersOnRadar = (list_properties->Items[41]->SubItems[1]->Text == "0");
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
                    std::cout << "Parameters: " << static_cast<int>(reversedBinaryByte) << " (" << reversedBinaryByteBitset << ")" << std::endl;
                    unsigned int reversedParameters = reversedBinaryByte;
                    gametype.Parameters = reversedParameters;

                    // NavIndicator
                    String^ SNavIndicator = list_properties->Items[39]->SubItems[1]->Text;
                    gametype.NavIndicator = Convert::ToUInt32(SNavIndicator);

                    // OddManOut
                    String^ SOddManOut = list_properties->Items[19]->SubItems[1]->Text;
                    gametype.OddManOut = Convert::ToUInt32(SOddManOut);

                    // RespawnTimeGrowth
                    String^ SRespawnTimeGrowth = list_properties->Items[15]->SubItems[1]->Text;
                    gametype.RespawnTimeGrowth = Convert::ToUInt32(SRespawnTimeGrowth);

                    // RespawnTime
                    String^ SRespawnTime = list_properties->Items[14]->SubItems[1]->Text;
                    gametype.RespawnTime = Convert::ToUInt32(SRespawnTime);

                    // SuicidePenalty
                    String^ SSuicidePenalty = list_properties->Items[16]->SubItems[1]->Text;
                    gametype.SuicidePenalty = Convert::ToUInt32(SSuicidePenalty);

                    // NumLives
                    String^ SNumLives = list_properties->Items[13]->SubItems[1]->Text;
                    gametype.NumLives = Convert::ToUInt32(SNumLives);

                    // Health
                    String^ SHealth = list_properties->Items[17]->SubItems[1]->Text;
                    gametype.Health = Convert::ToSingle(SHealth);

                    // ScoreLimit
                    String^ SScoreLimit = list_properties->Items[2]->SubItems[1]->Text;
                    gametype.ScoreLimit = Convert::ToUInt32(SScoreLimit);

                    // WeaponSet
                    String^ SWeaponSet = list_properties->Items[21]->SubItems[1]->Text;
                    gametype.WeaponSet = Convert::ToUInt32(SWeaponSet);

                    // RedVehicles
                    int iRedVehicleSet = Convert::ToUInt32(list_properties->Items[25]->SubItems[1]->Text);
                    int iRedWarthogs = Convert::ToUInt32(list_properties->Items[26]->SubItems[1]->Text);
                    int iRedGhosts = Convert::ToUInt32(list_properties->Items[27]->SubItems[1]->Text);
                    int iRedScorpions = Convert::ToUInt32(list_properties->Items[28]->SubItems[1]->Text);
                    int iRedRocketHogs = Convert::ToUInt32(list_properties->Items[29]->SubItems[1]->Text);
                    int iRedBanshees = Convert::ToUInt32(list_properties->Items[30]->SubItems[1]->Text);
                    int iRedTurrets = Convert::ToUInt32(list_properties->Items[31]->SubItems[1]->Text);
                    if (iRedVehicleSet != 8) {
                        iRedWarthogs = 4; iRedGhosts = 4; iRedScorpions = 4; iRedRocketHogs = 4; iRedBanshees = 4; iRedTurrets = 4;
                    }
                    gametype.RedVehicles = GametypeFile::SetVehicleValue(0, iRedVehicleSet, iRedWarthogs, iRedGhosts, iRedScorpions, iRedRocketHogs, iRedBanshees, iRedTurrets);

                    // BlueVehicles
                    int iBlueVehicleSet = Convert::ToUInt32(list_properties->Items[32]->SubItems[1]->Text);
                    int iBlueWarthogs = Convert::ToUInt32(list_properties->Items[33]->SubItems[1]->Text);
                    int iBlueGhosts = Convert::ToUInt32(list_properties->Items[34]->SubItems[1]->Text);
                    int iBlueScorpions = Convert::ToUInt32(list_properties->Items[35]->SubItems[1]->Text);
                    int iBlueRocketHogs = Convert::ToUInt32(list_properties->Items[36]->SubItems[1]->Text);
                    int iBlueBanshees = Convert::ToUInt32(list_properties->Items[37]->SubItems[1]->Text);
                    int iBlueTurrets = Convert::ToUInt32(list_properties->Items[38]->SubItems[1]->Text);
                    if (iBlueVehicleSet != 8) {
                        iBlueWarthogs = 4; iBlueGhosts = 4; iBlueScorpions = 4; iBlueRocketHogs = 4; iBlueBanshees = 4; iBlueTurrets = 4;
                    }
                    gametype.BlueVehicles = GametypeFile::SetVehicleValue(0, iBlueVehicleSet, iBlueWarthogs, iBlueGhosts, iBlueScorpions, iBlueRocketHogs, iBlueBanshees, iBlueTurrets);

                    // VehicleRespawnTime
                    String^ SVehicleRespawnTime = list_properties->Items[24]->SubItems[1]->Text;
                    gametype.VehicleRespawnTime = Convert::ToUInt32(SVehicleRespawnTime);

                    // FriendlyFire
                    String^ SFriendlyFire = list_properties->Items[11]->SubItems[1]->Text;
                    gametype.FriendlyFire = Convert::ToUInt32(SFriendlyFire);

                    // FriendlyFirePenalty
                    String^ SFriendlyFirePenalty = list_properties->Items[12]->SubItems[1]->Text;
                    gametype.FriendlyFirePenalty = Convert::ToUInt32(SFriendlyFirePenalty);

                    // TeamBalance
                    String^ STeamBalance = list_properties->Items[10]->SubItems[1]->Text;
                    gametype.TeamBalance = Convert::ToUInt32(STeamBalance);

                    // TimeLimit
                    String^ STimeLimit = list_properties->Items[3]->SubItems[1]->Text;
                    gametype.TimeLimit = Convert::ToUInt32(STimeLimit);


                    if (gametype.GameMode == 2) {
                        // GtMod1
                        String^ SGtMod1 = list_properties->Items[4]->SubItems[1]->Text;
                        if (SGtMod1 == "1") {
                            gametype.GtMod1 = 0;
                        }
                        else {
                            gametype.GtMod1 = 1;
                        }
                        
                        // GtMod2
                        String^ SGtMod2 = list_properties->Items[5]->SubItems[1]->Text;
                        if (SGtMod2 == "1") {
                            gametype.GtMod2 = 0;
                        }
                        else {
                            gametype.GtMod2 = 1;
                        }
                    }
                    else {
                        // GtMod1
                        String^ SGtMod1 = list_properties->Items[4]->SubItems[1]->Text;
                        gametype.GtMod1 = Convert::ToUInt32(SGtMod1);

                        // GtMod2
                        String^ SGtMod2 = list_properties->Items[5]->SubItems[1]->Text;
                        gametype.GtMod2 = Convert::ToUInt32(SGtMod2);
                    }
                    // GtMod3
                    String^ SGtMod3 = list_properties->Items[6]->SubItems[1]->Text;
                    gametype.GtMod3 = Convert::ToUInt32(SGtMod3);

                    // GtMod4
                    String^ SGtMod4 = list_properties->Items[7]->SubItems[1]->Text;
                    gametype.GtMod4 = Convert::ToUInt32(SGtMod4);

                    // GtMod5
                    String^ SGtMod5 = list_properties->Items[8]->SubItems[1]->Text;
                    gametype.GtMod5 = Convert::ToUInt32(SGtMod5);

                    // Modify gametype data here
                    DWORD OldCRC = gametype.NewCRC;

                    uint32_t NewCRC = GametypeFile::CalculateCRC(gametype);

                    gametype.NewCRC = NewCRC;

                    std::cout << "Old CRC: " << std::hex << OldCRC << std::dec << " (" << OldCRC << ")" << std::endl;
                    std::cout << "New CRC: " << std::hex << NewCRC << std::dec << " (" << NewCRC << ")" << std::endl;

                    if (OldCRC != NewCRC || tab_file->SelectedIndex == 2) {
                        if (tab_file->SelectedIndex == 1) { // save
                            GametypeFile::Backup(filePath, iBackupIndex);
                        }
                        else if (tab_file->SelectedIndex == 2) {
                            // Create a new file for writing the updated data.
                            filePath = sNewFilePath;
                        }

                        if (filePath.empty()) {
                            std::cout << "No file selected." << std::endl;
                        }
                        else if (!GametypeFile::Write(filePath, gametypes, rawFile, bZeroExtraBytes)) {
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
                            std::cout << "blam.lst has been saved with updated data." << std::endl;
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
                        std::cout << "Nothing saved because no changes have been made." << std::endl;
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
    std::cerr << "Save failed." << std::endl;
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
