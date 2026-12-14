#pragma once
#include "Resource.h"
#include "ResourceBase64.h"
#include "Structs.h"
#include "Functions.h"
#include "GametypeFile.h"
#include "UpdateService.h"
#include "SettingsStore.h"
#include "InputForm.h"
#include "InfoBox.h"

namespace HaloCEGametypeEditor {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
    using namespace System::Drawing::Text;
	using namespace System::IO;
    using namespace Microsoft::Win32;

	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
		{
			InitializeComponent();
            timer_caret = gcnew Timer();
            timer_caret->Interval = 700;
            timer_caret->Tick += gcnew EventHandler(this, &MainForm::timer_caret_tick);
            timer_updatecheck = gcnew Timer();
            timer_updatecheck->Interval = 333;
            timer_updatecheck->Tick += gcnew EventHandler(this, &MainForm::timer_updatecheck_tick);
            timer_browser = gcnew Timer();
            timer_browser->Interval = 55;
            timer_browser->Tick += gcnew EventHandler(this, &MainForm::timer_browser_tick);
            LogStartupInformation();
            try {
                SettingsStore::BeginSession();

                bDebug = SettingsStore::GetInt("ShowDebugConsole", 0) == 1;
                bDebugPrompted = bDebug;
                check_debug->Checked = bDebug;

                bZeroExtraBytes = SettingsStore::GetInt("ZeroExtraBytes", 1) != 0;
                check_zeroextrabytes->Checked = bZeroExtraBytes;

                iBackupIndex = SettingsStore::GetInt("BackupSetting", 1);
                switch (iBackupIndex) {
                case 0:
                    combo_backup->SelectedIndex = 2;
                    break;
                case 1:
                    combo_backup->SelectedIndex = 0;
                    break;
                case 2:
                    combo_backup->SelectedIndex = 1;
                    break;
                default:
                    iBackupIndex = 1;
                    combo_backup->SelectedIndex = 0;
                    break;
                }

                bUpdateNotify = SettingsStore::GetInt("UpdateNotify", 1) == 1;
                iUpdateNotifyCount = SettingsStore::GetInt("UpdateNotifyCount", 0);

                iUserTheme = SettingsStore::GetInt("UserTheme", 0);
                if (iUserTheme < 0 || iUserTheme > 6) {
                    iUserTheme = 0;
                }
                combo_theme->SelectedIndex = iUserTheme;

                DebugLog::Info("Settings") << "Settings in use: UserTheme = " << iUserTheme << ", ShowDebugConsole = " << (bDebug ? 1 : 0)
                                           << ", BackupSetting = " << iBackupIndex << ", ZeroExtraBytes = " << (bZeroExtraBytes ? 1 : 0)
                                           << ", UpdateNotify = " << (bUpdateNotify ? 1 : 0) << ", UpdateNotifyCount = " << iUpdateNotifyCount;
            }
            catch (Exception^ ex) {
                DebugLog::Error("Settings") << "Unable to load the settings; the defaults are used for the rest: " << Utf8(ex->Message);
            }
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}
		}

    private: int iPropertyLogCount = 0; // property updates written to the debug console so far (see LogPropertyUpdate)
    private: Timer^ timer_caret;
    private: Timer^ timer_updatecheck;
    private: Timer^ timer_browser;
    private: System::String^ GtName = "New001";
    private: System::String^ SGtMode = "";
    private: System::String^ SFilePath = "";
    private: System::String^ SCurrentVersion = GetApplicationVersion(); // from the exe's version resource, e.g. "1.0.1"
    private: System::String^ SLatestVersion = "";
    private: bool bDebug = false;
    private: bool bDebugPrompted = false;
    private: bool bUpdatesThread = false;
    private: bool bUpdatesChecked = false;
    private: bool bUpdateNotify = true;
    private: bool bUpdateAvailable = false;
    private: int iUpdateNotifyCount = 0;
    private: bool bGitHubReachable = false;
    private: bool bBrowserReady = false;
    private: bool bBrowserLoaded = false;
    private: int iDetailsPage = 0;
    private: PrivateFontCollection^ pfc = gcnew PrivateFontCollection();
    private: System::Windows::Forms::Label^ label_warning;
    private: System::Windows::Forms::PictureBox^ picbox_notify;
    private: System::Windows::Forms::GroupBox^ group_settings;
    private: System::Windows::Forms::CheckBox^ check_debug;
    private: System::Windows::Forms::CheckBox^ check_zeroextrabytes;

    private: System::Windows::Forms::GroupBox^ group_update;
private: System::Windows::Forms::Label^ label_update;

private: System::Windows::Forms::Label^ label_theme;
private: System::Windows::Forms::ComboBox^ combo_backup;









    private: int iUserTheme = 0;


private: System::Windows::Forms::TabPage^ file_saveas;
private: System::Windows::Forms::Label^ label_save_no;
private: System::Windows::Forms::Label^ label_saveas_no;
private: System::Windows::Forms::Label^ label_project;








    private: int iBackupIndex = 1;
    private: int iGametypeGame = 0;  // the game the gametype being edited is saved for (0 = Halo Custom Edition, 1 = Halo: Combat Evolved)
    private: bool bUpdatingGame = false; // true while the code itself is changing the Game dropdown
    // Created in CreateGameControls, not by the designer.
    private: System::Windows::Forms::Label^ label_gametypegame;
    private: System::Windows::Forms::ComboBox^ combo_gametypegame;
    private: bool bZeroExtraBytes = true; // registry: ZeroExtraBytes (0/1), on by default

private: void ShowConsole();
private: void HideConsole();
private: void LogStartupInformation();
private: void LogPropertyUpdate(const std::string& sName, System::String^ SOld, System::String^ SNew, const std::string& sMeaning, int iLogCountBefore);

private: System::Void SetName(System::String^ SName);
private: System::Void SetInt(int iIndex, int iInt);
private: System::Void SetFloat(int iIndex, std::string sFloat);

// Values typed into the dropdowns on the Normal tab (see CommitTypedValue).
private: System::Windows::Forms::ComboBox^ comboTyped = nullptr; // the box the user has typed in and not yet left
private: bool IsTypedValueBox(System::Windows::Forms::ComboBox^ combo);
private: System::Void ClearStaleSelection(System::Windows::Forms::ComboBox^ combo, System::String^ SText);
private: System::Void WireTypedValueBoxes();
private: System::Void CommitTypedValue(System::Windows::Forms::ComboBox^ combo);
private: System::Void combo_typed_textupdate(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_typed_leave(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_typed_keydown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);

    private: System::Windows::Forms::Label^ label_info;
    private: System::Windows::Forms::ListView^ list_properties;
    private: System::Windows::Forms::ColumnHeader^ prop;


    private: System::Windows::Forms::ColumnHeader^ propertyvalue;


    private: System::Windows::Forms::ColumnHeader^ type;

    private: System::Windows::Forms::ColumnHeader^ description;
private: System::Windows::Forms::Label^ label_backup;


    private: System::Windows::Forms::ComboBox^ combo_theme;

    
    private: System::Windows::Forms::GroupBox^ group_details;
    private: System::Windows::Forms::WebBrowser^ browser_details;

    

    private: System::String^ GtNameCaret = GtName;

private: System::Void timer_caret_tick(System::Object^ sender, System::EventArgs^ e);

private: System::Void timer_updatecheck_tick(System::Object^ sender, System::EventArgs^ e);

private: System::Void timer_browser_tick(System::Object^ sender, System::EventArgs^ e);

private: System::Void UpdateBanner();

	private: System::Windows::Forms::Button^ button_close;
	private: System::Windows::Forms::Label^ label_mode;
	protected:





	private: System::Windows::Forms::ComboBox^ combo_gamemode;
	private: System::Windows::Forms::Label^ label_scorelimit;

    private: System::Windows::Forms::CheckBox^ check_teamplay;


   


	private: System::Windows::Forms::CheckBox^ check_oddmanout;
	private: System::Windows::Forms::TextBox^ text_name;




	private: System::Windows::Forms::Label^ label_timelimit;
    private: System::Windows::Forms::GroupBox^ group_player;


    private: System::Windows::Forms::Label^ label_lives;
    private: System::Windows::Forms::ComboBox^ combo_health;
    private: System::Windows::Forms::Label^ label_health;
    private: System::Windows::Forms::CheckBox^ check_shields;


    private: System::Windows::Forms::Label^ label_respawn;


    private: System::Windows::Forms::Label^ label_respawngrowth;
    private: System::Windows::Forms::CheckBox^ check_invisible;


    private: System::Windows::Forms::Label^ label_suicide;
    private: System::Windows::Forms::GroupBox^ group_item;

    private: System::Windows::Forms::CheckBox^ check_infgrenades;
    private: System::Windows::Forms::ComboBox^ combo_weaponset;
    private: System::Windows::Forms::Label^ label_weaponset;


    private: System::Windows::Forms::ComboBox^ combo_startingequipment;

    private: System::Windows::Forms::Label^ label_startingequipment;
    private: System::Windows::Forms::GroupBox^ group_game;
    private: System::Windows::Forms::GroupBox^ group_indicator;
    private: System::Windows::Forms::ComboBox^ combo_radar;
    private: System::Windows::Forms::Label^ label_radar;


    private: System::Windows::Forms::ComboBox^ combo_objectives;
    private: System::Windows::Forms::Label^ label_objectives;
    private: System::Windows::Forms::GroupBox^ group_teamplay;
    private: System::Windows::Forms::CheckBox^ check_friendindicators;



    private: System::Windows::Forms::Label^ label_friendlyfirepenalty;


    private: System::Windows::Forms::CheckBox^ check_teambalance;
    private: System::Windows::Forms::TabControl^ tab_main;


    private: System::Windows::Forms::TabPage^ Normal;
    private: System::Windows::Forms::TabPage^ Advanced;
private: System::Windows::Forms::TabPage^ Settings;

    private: System::Windows::Forms::TabControl^ tab_file;
private: System::Windows::Forms::TabPage^ file_open;
private: System::Windows::Forms::TabPage^ file_save;






private: System::Windows::Forms::CheckBox^ check_gtmod1;
private: System::Windows::Forms::CheckBox^ check_gtmod4;

private: System::Windows::Forms::CheckBox^ check_gtmod3;

private: System::Windows::Forms::CheckBox^ check_gtmod2;
private: System::Windows::Forms::ComboBox^ combo_gtmod5;
private: System::Windows::Forms::Label^ label_gtmod5;
    // Created in CreateGameOptionControls, not by the designer.
    private: System::Windows::Forms::Label^ label_gtmod1;
    private: System::Windows::Forms::ComboBox^ combo_gtmod1;
    private: System::Windows::Forms::Label^ label_traitwithball;
    private: System::Windows::Forms::ComboBox^ combo_traitwithball;
    private: System::Windows::Forms::Label^ label_traitwithoutball;
    private: System::Windows::Forms::ComboBox^ combo_traitwithoutball;
    private: System::Windows::Forms::Label^ label_oddballtype;
    private: System::Windows::Forms::ComboBox^ combo_oddballtype;
    private: System::Windows::Forms::Label^ label_ballcount;
    private: System::Windows::Forms::ComboBox^ combo_ballcount;
    // Rows of the Advanced list in their original (designer) order. See PropertyRow.
    private: cli::array<System::Windows::Forms::ListViewItem^>^ propertyRows;
private: System::Windows::Forms::ComboBox^ combo_timelimit;
private: System::Windows::Forms::ComboBox^ combo_scorelimit;
private: System::Windows::Forms::ComboBox^ combo_friendlyfirepenalty;
private: System::Windows::Forms::ComboBox^ combo_suicidepenalty;
private: System::Windows::Forms::ComboBox^ combo_respawntimegrowth;

private: System::Windows::Forms::ComboBox^ combo_respawntime;
private: System::Windows::Forms::ComboBox^ combo_lives;
private: System::Windows::Forms::ComboBox^ combo_friendlyfire;

private: System::Windows::Forms::Label^ label2;
private: System::Windows::Forms::GroupBox^ groupBox1;



private: System::Windows::Forms::ComboBox^ combo_vehiclerespawntime;
private: System::Windows::Forms::Label^ label_vehiclerespawntime;
private: System::Windows::Forms::NumericUpDown^ num_redteam_warthog;



private: System::Windows::Forms::ComboBox^ combo_redteam_vehicleset;

private: System::Windows::Forms::Label^ label_redteam_vehicleset;
private: System::Windows::Forms::Label^ label_redteam_warthog;
private: System::Windows::Forms::GroupBox^ group_redteam;




private: System::Windows::Forms::NumericUpDown^ num_redteam_scorpion;

private: System::Windows::Forms::Label^ label_redteam_scorpion;

private: System::Windows::Forms::NumericUpDown^ num_redteam_ghost;

private: System::Windows::Forms::Label^ label_redteam_ghost;
private: System::Windows::Forms::NumericUpDown^ num_redteam_gunturret;


private: System::Windows::Forms::Label^ label_redteam_gunturret;

private: System::Windows::Forms::NumericUpDown^ num_redteam_banshee;

private: System::Windows::Forms::Label^ label_redteam_banshee;

private: System::Windows::Forms::NumericUpDown^ num_redteam_rockethog;

private: System::Windows::Forms::Label^ label_redteam_rockethog;
private: System::Windows::Forms::GroupBox^ group_blueteam;


private: System::Windows::Forms::NumericUpDown^ num_blueteam_gunturret;

private: System::Windows::Forms::Label^ label_blueteam_gunturret;

private: System::Windows::Forms::NumericUpDown^ num_blueteam_banshee;

private: System::Windows::Forms::Label^ label_blueteam_banshee;

private: System::Windows::Forms::NumericUpDown^ num_blueteam_rockethog;

private: System::Windows::Forms::Label^ label_blueteam_rockethog;

private: System::Windows::Forms::NumericUpDown^ num_blueteam_scorpion;

private: System::Windows::Forms::Label^ label_blueteam_scorpion;

private: System::Windows::Forms::NumericUpDown^ num_blueteam_ghost;

private: System::Windows::Forms::Label^ label_blueteam_ghost;
private: System::Windows::Forms::Label^ label_blueteam_vehicleset;



private: System::Windows::Forms::NumericUpDown^ num_blueteam_warthog;

private: System::Windows::Forms::Label^ label_blueteam_warthog;
private: System::Windows::Forms::ComboBox^ combo_blueteam_vehicleset;
private: System::Windows::Forms::PictureBox^ banner;

private: System::Windows::Forms::Label^ label_name;
private: System::ComponentModel::IContainer^ components;























































    


	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
            System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MainForm::typeid));
            System::Windows::Forms::ListViewGroup^ listViewGroup13 = (gcnew System::Windows::Forms::ListViewGroup(L"Game options", System::Windows::Forms::HorizontalAlignment::Left));
            System::Windows::Forms::ListViewGroup^ listViewGroup14 = (gcnew System::Windows::Forms::ListViewGroup(L"Teamplay options", System::Windows::Forms::HorizontalAlignment::Left));
            System::Windows::Forms::ListViewGroup^ listViewGroup15 = (gcnew System::Windows::Forms::ListViewGroup(L"Player options", System::Windows::Forms::HorizontalAlignment::Left));
            System::Windows::Forms::ListViewGroup^ listViewGroup16 = (gcnew System::Windows::Forms::ListViewGroup(L"Item options", System::Windows::Forms::HorizontalAlignment::Left));
            System::Windows::Forms::ListViewGroup^ listViewGroup17 = (gcnew System::Windows::Forms::ListViewGroup(L"Vehicle options", System::Windows::Forms::HorizontalAlignment::Left));
            System::Windows::Forms::ListViewGroup^ listViewGroup18 = (gcnew System::Windows::Forms::ListViewGroup(L"Indicator options", System::Windows::Forms::HorizontalAlignment::Left));
            System::Windows::Forms::ListViewItem^ listViewItem95 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Name",
                    L"New001", L"String (23 chars)", L"The name of the current gametype"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem96 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Game mode",
                    L"", L"Integer (1-5)", L"Game mode index"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem97 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Score limit",
                    L"", L"Integer (32-bit)", L"Score limit"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem98 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Time limit",
                    L"", L"Integer (32-bit)", L"Time limit in ticks (30 per second)"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem99 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Modifier 1",
                    L"", L"Integer (0-255)", L"Game mode modifier 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem100 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Modifier 2",
                    L"", L"Integer (0-255)", L"Game mode modifier 2"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem101 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Modifier 3",
                    L"", L"Integer (0-255)", L"Game mode modifier 3"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem102 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Modifier 4",
                    L"", L"Integer (0-255)", L"Game mode modifier 4"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem103 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Modifier 5",
                    L"", L"Integer (32-bit)", L"Game mode modifier 5"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem104 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team play",
                    L"", L"Integer (0/1)", L"Team play"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem105 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Auto team balance",
                    L"", L"Integer (0/1)", L"Automatically keep teams balanced"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem106 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Friendly fire",
                    L"", L"Integer (0-3)", L"Friendly fire"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem107 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Friendly fire penalty",
                    L"", L"Integer (32-bit)", L"Friendly fire in ticks (30 per second)"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem108 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Number of lives",
                    L"", L"Integer (32-bit)", L"Number of lives for each player"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem109 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Respawn time",
                    L"", L"Integer (32-bit)", L"Respawn time in ticks (30 per second)"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem110 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Respawn time growth",
                    L"", L"Integer (32-bit)", L"Respawn time growth in ticks (30 per second)"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem111 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Suicide penalty",
                    L"", L"Integer (32-bit)", L"Time penalty in ticks (30 per second) for suiciding"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem112 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Health",
                    L"", L"Float (0.0-10.0)", L"Health modifier for each player"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem113 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Shields",
                    L"", L"Integer (0/1)", L"Shields"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem114 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Odd man out",
                    L"", L"Integer (0/1)", L"Odd man out"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem115 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Invisible players",
                    L"", L"Integer (0/1)", L"Players are invisible"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem116 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Weapon set",
                    L"", L"Integer (0-12)", L"Weapon set"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem117 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Starting equipment",
                    L"", L"Integer (0/1)", L"Custom starting equipment"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem118 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Infinite grenades",
                    L"", L"Integer (0/1)", L"Infinite grenades"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem119 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Vehicle respawn time",
                    L"", L"Integer (32-bit)", L"Vehicle respawn time in ticks (30 per second)"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem120 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 vehicle set",
                    L"", L"Integer (0-8)", L"Vehicle set for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem121 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 Warthogs",
                    L"", L"Integer (0-4)", L"How many Warthogs to spawn for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem122 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 Ghosts",
                    L"", L"Integer (0-4)", L"How many Ghosts to spawn for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem123 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 Scorpions",
                    L"", L"Integer (0-4)", L"How many Scorpions to spawn for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem124 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 Rocket Warthogs",
                    L"", L"Integer (0-4)", L"How many Rocket Hogs to spawn for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem125 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 Banshees",
                    L"", L"Integer (0-4)", L"How many Banshees to spawn for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem126 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team0 Gun Turrets",
                    L"", L"Integer (0-4)", L"How many Gun Turrets to spawn for team 0"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem127 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 vehicle set",
                    L"", L"Integer (0-8)", L"Vehicle set for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem128 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 Warthogs",
                    L"", L"Integer (0-4)", L"How many Warthogs to spawn for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem129 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 Ghosts",
                    L"", L"Integer (0-4)", L"How many Ghosts to spawn for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem130 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 Scorpions",
                    L"", L"Integer (0-4)", L"How many Scorpions to spawn for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem131 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 Rocket Warthogs",
                    L"", L"Integer (0-4)", L"How many Rocket Hogs to spawn for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem132 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 Banshees",
                    L"", L"Integer (0-4)", L"How many Banshees to spawn for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem133 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Team1 Gun Turrets",
                    L"", L"Integer (0-4)", L"How many Gun Turrets to spawn for team 1"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem134 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Objectives indicator",
                    L"", L"Integer (0-2)", L"Objectives indicator"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem135 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Enable motion tracker",
                    L"", L"Integer (0/1)", L"Enable motion tracker"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem136 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"All players on motion tracker",
                    L"", L"Integer (0/1)", L"All players on motion tracker"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem137 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Friendly indicators on screen",
                    L"", L"Integer (0/1)", L"Friendly indicators on screen"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem138 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Trait with ball",
                    L"", L"Integer (0-3)", L"Oddball: Trait of the player holding the ball"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem139 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Trait without ball",
                    L"", L"Integer (0-3)", L"Oddball: Trait of players without the ball"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem140 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Ball type",
                    L"", L"Integer (0-2)", L"Oddball: Game variant"
            }, -1));
            System::Windows::Forms::ListViewItem^ listViewItem141 = (gcnew System::Windows::Forms::ListViewItem(gcnew cli::array< System::String^  >(4) {
                L"Ball spawn count",
                    L"", L"Integer (1-16)", L"Oddball: Number of balls spawned"
            }, -1));
            this->button_close = (gcnew System::Windows::Forms::Button());
            this->label_mode = (gcnew System::Windows::Forms::Label());
            this->combo_gamemode = (gcnew System::Windows::Forms::ComboBox());
            this->label_scorelimit = (gcnew System::Windows::Forms::Label());
            this->check_teamplay = (gcnew System::Windows::Forms::CheckBox());
            this->check_oddmanout = (gcnew System::Windows::Forms::CheckBox());
            this->text_name = (gcnew System::Windows::Forms::TextBox());
            this->label_timelimit = (gcnew System::Windows::Forms::Label());
            this->group_player = (gcnew System::Windows::Forms::GroupBox());
            this->combo_lives = (gcnew System::Windows::Forms::ComboBox());
            this->combo_respawntimegrowth = (gcnew System::Windows::Forms::ComboBox());
            this->combo_respawntime = (gcnew System::Windows::Forms::ComboBox());
            this->combo_suicidepenalty = (gcnew System::Windows::Forms::ComboBox());
            this->check_invisible = (gcnew System::Windows::Forms::CheckBox());
            this->label_suicide = (gcnew System::Windows::Forms::Label());
            this->label_respawngrowth = (gcnew System::Windows::Forms::Label());
            this->check_shields = (gcnew System::Windows::Forms::CheckBox());
            this->label_respawn = (gcnew System::Windows::Forms::Label());
            this->combo_health = (gcnew System::Windows::Forms::ComboBox());
            this->label_health = (gcnew System::Windows::Forms::Label());
            this->label_lives = (gcnew System::Windows::Forms::Label());
            this->group_item = (gcnew System::Windows::Forms::GroupBox());
            this->combo_startingequipment = (gcnew System::Windows::Forms::ComboBox());
            this->label_startingequipment = (gcnew System::Windows::Forms::Label());
            this->combo_weaponset = (gcnew System::Windows::Forms::ComboBox());
            this->label_weaponset = (gcnew System::Windows::Forms::Label());
            this->check_infgrenades = (gcnew System::Windows::Forms::CheckBox());
            this->group_game = (gcnew System::Windows::Forms::GroupBox());
            this->combo_scorelimit = (gcnew System::Windows::Forms::ComboBox());
            this->combo_timelimit = (gcnew System::Windows::Forms::ComboBox());
            this->combo_gtmod5 = (gcnew System::Windows::Forms::ComboBox());
            this->label_gtmod5 = (gcnew System::Windows::Forms::Label());
            this->check_gtmod4 = (gcnew System::Windows::Forms::CheckBox());
            this->check_gtmod3 = (gcnew System::Windows::Forms::CheckBox());
            this->check_gtmod2 = (gcnew System::Windows::Forms::CheckBox());
            this->check_gtmod1 = (gcnew System::Windows::Forms::CheckBox());
            this->group_indicator = (gcnew System::Windows::Forms::GroupBox());
            this->check_friendindicators = (gcnew System::Windows::Forms::CheckBox());
            this->combo_radar = (gcnew System::Windows::Forms::ComboBox());
            this->label_radar = (gcnew System::Windows::Forms::Label());
            this->combo_objectives = (gcnew System::Windows::Forms::ComboBox());
            this->label_objectives = (gcnew System::Windows::Forms::Label());
            this->group_teamplay = (gcnew System::Windows::Forms::GroupBox());
            this->combo_friendlyfire = (gcnew System::Windows::Forms::ComboBox());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->combo_friendlyfirepenalty = (gcnew System::Windows::Forms::ComboBox());
            this->label_friendlyfirepenalty = (gcnew System::Windows::Forms::Label());
            this->check_teambalance = (gcnew System::Windows::Forms::CheckBox());
            this->tab_main = (gcnew System::Windows::Forms::TabControl());
            this->Normal = (gcnew System::Windows::Forms::TabPage());
            this->banner = (gcnew System::Windows::Forms::PictureBox());
            this->groupBox1 = (gcnew System::Windows::Forms::GroupBox());
            this->group_blueteam = (gcnew System::Windows::Forms::GroupBox());
            this->num_blueteam_gunturret = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_blueteam_gunturret = (gcnew System::Windows::Forms::Label());
            this->num_blueteam_banshee = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_blueteam_banshee = (gcnew System::Windows::Forms::Label());
            this->num_blueteam_rockethog = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_blueteam_rockethog = (gcnew System::Windows::Forms::Label());
            this->num_blueteam_scorpion = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_blueteam_scorpion = (gcnew System::Windows::Forms::Label());
            this->num_blueteam_ghost = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_blueteam_ghost = (gcnew System::Windows::Forms::Label());
            this->label_blueteam_vehicleset = (gcnew System::Windows::Forms::Label());
            this->num_blueteam_warthog = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_blueteam_warthog = (gcnew System::Windows::Forms::Label());
            this->combo_blueteam_vehicleset = (gcnew System::Windows::Forms::ComboBox());
            this->group_redteam = (gcnew System::Windows::Forms::GroupBox());
            this->num_redteam_gunturret = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_redteam_gunturret = (gcnew System::Windows::Forms::Label());
            this->num_redteam_banshee = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_redteam_banshee = (gcnew System::Windows::Forms::Label());
            this->num_redteam_rockethog = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_redteam_rockethog = (gcnew System::Windows::Forms::Label());
            this->num_redteam_scorpion = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_redteam_scorpion = (gcnew System::Windows::Forms::Label());
            this->num_redteam_ghost = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_redteam_ghost = (gcnew System::Windows::Forms::Label());
            this->label_redteam_vehicleset = (gcnew System::Windows::Forms::Label());
            this->num_redteam_warthog = (gcnew System::Windows::Forms::NumericUpDown());
            this->label_redteam_warthog = (gcnew System::Windows::Forms::Label());
            this->combo_redteam_vehicleset = (gcnew System::Windows::Forms::ComboBox());
            this->combo_vehiclerespawntime = (gcnew System::Windows::Forms::ComboBox());
            this->label_vehiclerespawntime = (gcnew System::Windows::Forms::Label());
            this->Advanced = (gcnew System::Windows::Forms::TabPage());
            this->group_details = (gcnew System::Windows::Forms::GroupBox());
            this->browser_details = (gcnew System::Windows::Forms::WebBrowser());
            this->list_properties = (gcnew System::Windows::Forms::ListView());
            this->prop = (gcnew System::Windows::Forms::ColumnHeader());
            this->propertyvalue = (gcnew System::Windows::Forms::ColumnHeader());
            this->type = (gcnew System::Windows::Forms::ColumnHeader());
            this->description = (gcnew System::Windows::Forms::ColumnHeader());
            this->Settings = (gcnew System::Windows::Forms::TabPage());
            this->group_update = (gcnew System::Windows::Forms::GroupBox());
            this->label_update = (gcnew System::Windows::Forms::Label());
            this->label_project = (gcnew System::Windows::Forms::Label());
            this->group_settings = (gcnew System::Windows::Forms::GroupBox());
            this->label_theme = (gcnew System::Windows::Forms::Label());
            this->combo_backup = (gcnew System::Windows::Forms::ComboBox());
            this->check_debug = (gcnew System::Windows::Forms::CheckBox());
            this->check_zeroextrabytes = (gcnew System::Windows::Forms::CheckBox());
            this->label_backup = (gcnew System::Windows::Forms::Label());
            this->combo_theme = (gcnew System::Windows::Forms::ComboBox());
            this->label_info = (gcnew System::Windows::Forms::Label());
            this->label_name = (gcnew System::Windows::Forms::Label());
            this->tab_file = (gcnew System::Windows::Forms::TabControl());
            this->file_open = (gcnew System::Windows::Forms::TabPage());
            this->file_save = (gcnew System::Windows::Forms::TabPage());
            this->file_saveas = (gcnew System::Windows::Forms::TabPage());
            this->label_warning = (gcnew System::Windows::Forms::Label());
            this->picbox_notify = (gcnew System::Windows::Forms::PictureBox());
            this->label_save_no = (gcnew System::Windows::Forms::Label());
            this->label_saveas_no = (gcnew System::Windows::Forms::Label());
            this->group_player->SuspendLayout();
            this->group_item->SuspendLayout();
            this->group_game->SuspendLayout();
            this->group_indicator->SuspendLayout();
            this->group_teamplay->SuspendLayout();
            this->tab_main->SuspendLayout();
            this->Normal->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->banner))->BeginInit();
            this->groupBox1->SuspendLayout();
            this->group_blueteam->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_gunturret))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_banshee))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_rockethog))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_scorpion))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_ghost))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_warthog))->BeginInit();
            this->group_redteam->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_gunturret))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_banshee))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_rockethog))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_scorpion))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_ghost))->BeginInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_warthog))->BeginInit();
            this->Advanced->SuspendLayout();
            this->group_details->SuspendLayout();
            this->Settings->SuspendLayout();
            this->group_update->SuspendLayout();
            this->group_settings->SuspendLayout();
            this->tab_file->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picbox_notify))->BeginInit();
            this->SuspendLayout();
            // 
            // button_close
            // 
            this->button_close->Location = System::Drawing::Point(656, 725);
            this->button_close->Name = L"button_close";
            this->button_close->Size = System::Drawing::Size(75, 23);
            this->button_close->TabIndex = 0;
            this->button_close->Text = L"Close";
            this->button_close->UseVisualStyleBackColor = true;
            this->button_close->Click += gcnew System::EventHandler(this, &MainForm::button_close_Click);
            // 
            // label_mode
            // 
            this->label_mode->AutoSize = true;
            this->label_mode->Location = System::Drawing::Point(9, 19);
            this->label_mode->Name = L"label_mode";
            this->label_mode->Size = System::Drawing::Size(67, 13);
            this->label_mode->TabIndex = 1;
            this->label_mode->Text = L"Game mode:";
            // 
            // combo_gamemode
            // 
            this->combo_gamemode->DropDownHeight = 100;
            this->combo_gamemode->FormattingEnabled = true;
            this->combo_gamemode->IntegralHeight = false;
            this->combo_gamemode->Items->AddRange(gcnew cli::array< System::Object^  >(5) {
                L"Capture The Flag", L"Slayer", L"Oddball",
                    L"King Of The Hill", L"Race"
            });
            this->combo_gamemode->Location = System::Drawing::Point(12, 35);
            this->combo_gamemode->Name = L"combo_gamemode";
            this->combo_gamemode->Size = System::Drawing::Size(110, 21);
            this->combo_gamemode->TabIndex = 4;
            this->combo_gamemode->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_gamemode_changed);
            // 
            // label_scorelimit
            // 
            this->label_scorelimit->AutoSize = true;
            this->label_scorelimit->Location = System::Drawing::Point(9, 64);
            this->label_scorelimit->Name = L"label_scorelimit";
            this->label_scorelimit->Size = System::Drawing::Size(58, 13);
            this->label_scorelimit->TabIndex = 5;
            this->label_scorelimit->Text = L"Score limit:";
            // 
            // check_teamplay
            // 
            this->check_teamplay->AutoSize = true;
            this->check_teamplay->Location = System::Drawing::Point(12, 156);
            this->check_teamplay->Name = L"check_teamplay";
            this->check_teamplay->Size = System::Drawing::Size(75, 17);
            this->check_teamplay->TabIndex = 7;
            this->check_teamplay->Text = L"Team play";
            this->check_teamplay->UseVisualStyleBackColor = true;
            this->check_teamplay->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_team_changed);
            // 
            // check_oddmanout
            // 
            this->check_oddmanout->AutoSize = true;
            this->check_oddmanout->Location = System::Drawing::Point(137, 115);
            this->check_oddmanout->Name = L"check_oddmanout";
            this->check_oddmanout->Size = System::Drawing::Size(87, 17);
            this->check_oddmanout->TabIndex = 8;
            this->check_oddmanout->Text = L"Odd man out";
            this->check_oddmanout->UseVisualStyleBackColor = true;
            this->check_oddmanout->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_oddmanout_changed);
            // 
            // text_name
            // 
            this->text_name->BackColor = System::Drawing::SystemColors::Window;
            this->text_name->Location = System::Drawing::Point(329, 74);
            this->text_name->MaxLength = 23;
            this->text_name->Name = L"text_name";
            this->text_name->Size = System::Drawing::Size(110, 20);
            this->text_name->TabIndex = 10;
            this->text_name->Text = L"New001";
            this->text_name->TextChanged += gcnew System::EventHandler(this, &MainForm::text_name_changed);
            this->text_name->Enter += gcnew System::EventHandler(this, &MainForm::label_name_enterfocus);
            this->text_name->Leave += gcnew System::EventHandler(this, &MainForm::label_name_leavefocus);
            // 
            // label_timelimit
            // 
            this->label_timelimit->AutoSize = true;
            this->label_timelimit->Location = System::Drawing::Point(9, 109);
            this->label_timelimit->Name = L"label_timelimit";
            this->label_timelimit->Size = System::Drawing::Size(53, 13);
            this->label_timelimit->TabIndex = 11;
            this->label_timelimit->Text = L"Time limit:";
            // 
            // group_player
            // 
            this->group_player->Controls->Add(this->combo_lives);
            this->group_player->Controls->Add(this->combo_respawntimegrowth);
            this->group_player->Controls->Add(this->combo_respawntime);
            this->group_player->Controls->Add(this->combo_suicidepenalty);
            this->group_player->Controls->Add(this->check_invisible);
            this->group_player->Controls->Add(this->label_suicide);
            this->group_player->Controls->Add(this->label_respawngrowth);
            this->group_player->Controls->Add(this->check_oddmanout);
            this->group_player->Controls->Add(this->check_shields);
            this->group_player->Controls->Add(this->label_respawn);
            this->group_player->Controls->Add(this->combo_health);
            this->group_player->Controls->Add(this->label_health);
            this->group_player->Controls->Add(this->label_lives);
            this->group_player->Location = System::Drawing::Point(290, 79);
            this->group_player->Name = L"group_player";
            this->group_player->Size = System::Drawing::Size(259, 235);
            this->group_player->TabIndex = 13;
            this->group_player->TabStop = false;
            this->group_player->Text = L"Player options";
            this->group_player->Enter += gcnew System::EventHandler(this, &MainForm::groupBox1_Enter);
            // 
            // combo_lives
            // 
            this->combo_lives->DropDownHeight = 100;
            this->combo_lives->FormattingEnabled = true;
            this->combo_lives->IntegralHeight = false;
            this->combo_lives->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"Infinite", L"1", L"3", L"5" });
            this->combo_lives->Location = System::Drawing::Point(12, 35);
            this->combo_lives->Name = L"combo_lives";
            this->combo_lives->Size = System::Drawing::Size(110, 21);
            this->combo_lives->TabIndex = 26;
            this->combo_lives->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_lives_changed);
            // 
            // combo_respawntimegrowth
            // 
            this->combo_respawntimegrowth->DropDownHeight = 100;
            this->combo_respawntimegrowth->FormattingEnabled = true;
            this->combo_respawntimegrowth->IntegralHeight = false;
            this->combo_respawntimegrowth->Items->AddRange(gcnew cli::array< System::Object^  >(4) {
                L"None", L"5 Seconds", L"10 Seconds",
                    L"15 Seconds"
            });
            this->combo_respawntimegrowth->Location = System::Drawing::Point(137, 80);
            this->combo_respawntimegrowth->Name = L"combo_respawntimegrowth";
            this->combo_respawntimegrowth->Size = System::Drawing::Size(110, 21);
            this->combo_respawntimegrowth->TabIndex = 25;
            this->combo_respawntimegrowth->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_respawntimegrowth_changed);
            // 
            // combo_respawntime
            // 
            this->combo_respawntime->DropDownHeight = 100;
            this->combo_respawntime->FormattingEnabled = true;
            this->combo_respawntime->IntegralHeight = false;
            this->combo_respawntime->Items->AddRange(gcnew cli::array< System::Object^  >(4) {
                L"Instant", L"5 Seconds", L"10 Seconds",
                    L"15 Seconds"
            });
            this->combo_respawntime->Location = System::Drawing::Point(12, 80);
            this->combo_respawntime->Name = L"combo_respawntime";
            this->combo_respawntime->Size = System::Drawing::Size(110, 21);
            this->combo_respawntime->TabIndex = 24;
            this->combo_respawntime->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_respawntime_changed);
            // 
            // combo_suicidepenalty
            // 
            this->combo_suicidepenalty->DropDownHeight = 100;
            this->combo_suicidepenalty->FormattingEnabled = true;
            this->combo_suicidepenalty->IntegralHeight = false;
            this->combo_suicidepenalty->Items->AddRange(gcnew cli::array< System::Object^  >(4) {
                L"None", L"5 Seconds", L"10 Seconds",
                    L"15 Seconds"
            });
            this->combo_suicidepenalty->Location = System::Drawing::Point(137, 35);
            this->combo_suicidepenalty->Name = L"combo_suicidepenalty";
            this->combo_suicidepenalty->Size = System::Drawing::Size(110, 21);
            this->combo_suicidepenalty->TabIndex = 23;
            this->combo_suicidepenalty->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_suicidepenalty_changed);
            // 
            // check_invisible
            // 
            this->check_invisible->AutoSize = true;
            this->check_invisible->Location = System::Drawing::Point(137, 139);
            this->check_invisible->Name = L"check_invisible";
            this->check_invisible->Size = System::Drawing::Size(100, 17);
            this->check_invisible->TabIndex = 21;
            this->check_invisible->Text = L"Invisible players";
            this->check_invisible->UseVisualStyleBackColor = true;
            this->check_invisible->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_invisible_changed);
            // 
            // label_suicide
            // 
            this->label_suicide->AutoSize = true;
            this->label_suicide->Location = System::Drawing::Point(134, 19);
            this->label_suicide->Name = L"label_suicide";
            this->label_suicide->Size = System::Drawing::Size(82, 13);
            this->label_suicide->TabIndex = 22;
            this->label_suicide->Text = L"Suicide penalty:";
            // 
            // label_respawngrowth
            // 
            this->label_respawngrowth->AutoSize = true;
            this->label_respawngrowth->Location = System::Drawing::Point(134, 64);
            this->label_respawngrowth->Name = L"label_respawngrowth";
            this->label_respawngrowth->Size = System::Drawing::Size(112, 13);
            this->label_respawngrowth->TabIndex = 19;
            this->label_respawngrowth->Text = L"Respawn time growth:";
            // 
            // check_shields
            // 
            this->check_shields->AutoSize = true;
            this->check_shields->Location = System::Drawing::Point(12, 156);
            this->check_shields->Name = L"check_shields";
            this->check_shields->Size = System::Drawing::Size(60, 17);
            this->check_shields->TabIndex = 14;
            this->check_shields->Text = L"Shields";
            this->check_shields->UseVisualStyleBackColor = true;
            this->check_shields->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_shields_changed);
            // 
            // label_respawn
            // 
            this->label_respawn->AutoSize = true;
            this->label_respawn->Location = System::Drawing::Point(9, 64);
            this->label_respawn->Name = L"label_respawn";
            this->label_respawn->Size = System::Drawing::Size(77, 13);
            this->label_respawn->TabIndex = 17;
            this->label_respawn->Text = L"Respawn time:";
            // 
            // combo_health
            // 
            this->combo_health->DropDownHeight = 100;
            this->combo_health->FormattingEnabled = true;
            this->combo_health->IntegralHeight = false;
            this->combo_health->Items->AddRange(gcnew cli::array< System::Object^  >(6) {
                L"50%", L"100%", L"150%", L"200%", L"300%",
                    L"400%"
            });
            this->combo_health->Location = System::Drawing::Point(12, 125);
            this->combo_health->Name = L"combo_health";
            this->combo_health->Size = System::Drawing::Size(110, 21);
            this->combo_health->TabIndex = 14;
            this->combo_health->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_health_changed);
            // 
            // label_health
            // 
            this->label_health->AutoSize = true;
            this->label_health->Location = System::Drawing::Point(9, 109);
            this->label_health->Name = L"label_health";
            this->label_health->Size = System::Drawing::Size(41, 13);
            this->label_health->TabIndex = 16;
            this->label_health->Text = L"Health:";
            // 
            // label_lives
            // 
            this->label_lives->AutoSize = true;
            this->label_lives->Location = System::Drawing::Point(9, 19);
            this->label_lives->Name = L"label_lives";
            this->label_lives->Size = System::Drawing::Size(83, 13);
            this->label_lives->TabIndex = 14;
            this->label_lives->Text = L"Number of lives:";
            // 
            // group_item
            // 
            this->group_item->Controls->Add(this->combo_startingequipment);
            this->group_item->Controls->Add(this->label_startingequipment);
            this->group_item->Controls->Add(this->combo_weaponset);
            this->group_item->Controls->Add(this->label_weaponset);
            this->group_item->Controls->Add(this->check_infgrenades);
            this->group_item->Location = System::Drawing::Point(564, 79);
            this->group_item->Name = L"group_item";
            this->group_item->Size = System::Drawing::Size(134, 235);
            this->group_item->TabIndex = 14;
            this->group_item->TabStop = false;
            this->group_item->Text = L"Item options";
            // 
            // combo_startingequipment
            // 
            this->combo_startingequipment->DropDownHeight = 100;
            this->combo_startingequipment->FormattingEnabled = true;
            this->combo_startingequipment->IntegralHeight = false;
            this->combo_startingequipment->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"Generic", L"Custom" });
            this->combo_startingequipment->Location = System::Drawing::Point(12, 80);
            this->combo_startingequipment->Name = L"combo_startingequipment";
            this->combo_startingequipment->Size = System::Drawing::Size(110, 21);
            this->combo_startingequipment->TabIndex = 19;
            this->combo_startingequipment->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_startingequipment_changed);
            // 
            // label_startingequipment
            // 
            this->label_startingequipment->AutoSize = true;
            this->label_startingequipment->Location = System::Drawing::Point(9, 64);
            this->label_startingequipment->Name = L"label_startingequipment";
            this->label_startingequipment->Size = System::Drawing::Size(98, 13);
            this->label_startingequipment->TabIndex = 20;
            this->label_startingequipment->Text = L"Starting equipment:";
            // 
            // combo_weaponset
            // 
            this->combo_weaponset->DropDownHeight = 200;
            this->combo_weaponset->FormattingEnabled = true;
            this->combo_weaponset->IntegralHeight = false;
            this->combo_weaponset->Items->AddRange(gcnew cli::array< System::Object^  >(13) {
                L"Normal", L"Pistols", L"Rifles", L"Plasma",
                    L"Snipers", L"No Sniping", L"Rockets", L"Shotguns", L"Short Range", L"Human", L"Covenant", L"Classic", L"Heavy"
            });
            this->combo_weaponset->Location = System::Drawing::Point(12, 35);
            this->combo_weaponset->Name = L"combo_weaponset";
            this->combo_weaponset->Size = System::Drawing::Size(110, 21);
            this->combo_weaponset->TabIndex = 17;
            this->combo_weaponset->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_weaponset_changed);
            // 
            // label_weaponset
            // 
            this->label_weaponset->AutoSize = true;
            this->label_weaponset->Location = System::Drawing::Point(9, 19);
            this->label_weaponset->Name = L"label_weaponset";
            this->label_weaponset->Size = System::Drawing::Size(68, 13);
            this->label_weaponset->TabIndex = 18;
            this->label_weaponset->Text = L"Weapon set:";
            // 
            // check_infgrenades
            // 
            this->check_infgrenades->AutoSize = true;
            this->check_infgrenades->Location = System::Drawing::Point(12, 115);
            this->check_infgrenades->Name = L"check_infgrenades";
            this->check_infgrenades->Size = System::Drawing::Size(104, 17);
            this->check_infgrenades->TabIndex = 15;
            this->check_infgrenades->Text = L"Infinite grenades";
            this->check_infgrenades->UseVisualStyleBackColor = true;
            this->check_infgrenades->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_infgrenades_change);
            // 
            // group_game
            // 
            this->group_game->Controls->Add(this->combo_scorelimit);
            this->group_game->Controls->Add(this->combo_timelimit);
            this->group_game->Controls->Add(this->combo_gtmod5);
            this->group_game->Controls->Add(this->label_gtmod5);
            this->group_game->Controls->Add(this->check_gtmod4);
            this->group_game->Controls->Add(this->check_gtmod3);
            this->group_game->Controls->Add(this->check_gtmod2);
            this->group_game->Controls->Add(this->check_gtmod1);
            this->group_game->Controls->Add(this->combo_gamemode);
            this->group_game->Controls->Add(this->label_mode);
            this->group_game->Controls->Add(this->label_timelimit);
            this->group_game->Controls->Add(this->label_scorelimit);
            this->group_game->Controls->Add(this->check_teamplay);
            this->group_game->Location = System::Drawing::Point(12, 79);
            this->group_game->Name = L"group_game";
            this->group_game->Size = System::Drawing::Size(263, 235);
            this->group_game->TabIndex = 15;
            this->group_game->TabStop = false;
            this->group_game->Text = L"Game options";
            // 
            // combo_scorelimit
            // 
            this->combo_scorelimit->DropDownHeight = 100;
            this->combo_scorelimit->FormattingEnabled = true;
            this->combo_scorelimit->IntegralHeight = false;
            this->combo_scorelimit->Location = System::Drawing::Point(12, 80);
            this->combo_scorelimit->Name = L"combo_scorelimit";
            this->combo_scorelimit->Size = System::Drawing::Size(110, 21);
            this->combo_scorelimit->TabIndex = 20;
            this->combo_scorelimit->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_scorelimit_changed);
            // 
            // combo_timelimit
            // 
            this->combo_timelimit->DropDownHeight = 100;
            this->combo_timelimit->FormattingEnabled = true;
            this->combo_timelimit->IntegralHeight = false;
            this->combo_timelimit->Items->AddRange(gcnew cli::array< System::Object^  >(7) {
                L"None", L"10 Minutes", L"15 Minutes", L"20 Minutes",
                    L"25 Minutes", L"30 Minutes", L"45 Minutes"
            });
            this->combo_timelimit->Location = System::Drawing::Point(12, 125);
            this->combo_timelimit->Name = L"combo_timelimit";
            this->combo_timelimit->Size = System::Drawing::Size(110, 21);
            this->combo_timelimit->TabIndex = 19;
            this->combo_timelimit->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_timelimit_changed);
            // 
            // combo_gtmod5
            // 
            this->combo_gtmod5->DropDownHeight = 100;
            this->combo_gtmod5->Enabled = false;
            this->combo_gtmod5->FormattingEnabled = true;
            this->combo_gtmod5->IntegralHeight = false;
            this->combo_gtmod5->Location = System::Drawing::Point(137, 134);
            this->combo_gtmod5->Name = L"combo_gtmod5";
            this->combo_gtmod5->Size = System::Drawing::Size(110, 21);
            this->combo_gtmod5->TabIndex = 18;
            this->combo_gtmod5->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_gtmod5_changed);
            // 
            // label_gtmod5
            // 
            this->label_gtmod5->AutoSize = true;
            this->label_gtmod5->Enabled = false;
            this->label_gtmod5->Location = System::Drawing::Point(134, 118);
            this->label_gtmod5->Name = L"label_gtmod5";
            this->label_gtmod5->Size = System::Drawing::Size(56, 13);
            this->label_gtmod5->TabIndex = 17;
            this->label_gtmod5->Text = L"Modifier 5:";
            // 
            // check_gtmod4
            // 
            this->check_gtmod4->AutoSize = true;
            this->check_gtmod4->BackColor = System::Drawing::Color::Transparent;
            this->check_gtmod4->Enabled = false;
            this->check_gtmod4->Location = System::Drawing::Point(137, 93);
            this->check_gtmod4->Name = L"check_gtmod4";
            this->check_gtmod4->Size = System::Drawing::Size(72, 17);
            this->check_gtmod4->TabIndex = 16;
            this->check_gtmod4->Text = L"Modifier 4";
            this->check_gtmod4->UseVisualStyleBackColor = false;
            this->check_gtmod4->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_gtmod4_changed);
            // 
            // check_gtmod3
            // 
            this->check_gtmod3->AutoSize = true;
            this->check_gtmod3->BackColor = System::Drawing::Color::Transparent;
            this->check_gtmod3->Enabled = false;
            this->check_gtmod3->Location = System::Drawing::Point(137, 70);
            this->check_gtmod3->Name = L"check_gtmod3";
            this->check_gtmod3->Size = System::Drawing::Size(72, 17);
            this->check_gtmod3->TabIndex = 15;
            this->check_gtmod3->Text = L"Modifier 3";
            this->check_gtmod3->UseVisualStyleBackColor = false;
            this->check_gtmod3->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_gtmod3_changed);
            // 
            // check_gtmod2
            // 
            this->check_gtmod2->AutoSize = true;
            this->check_gtmod2->BackColor = System::Drawing::Color::Transparent;
            this->check_gtmod2->Enabled = false;
            this->check_gtmod2->Location = System::Drawing::Point(137, 47);
            this->check_gtmod2->Name = L"check_gtmod2";
            this->check_gtmod2->Size = System::Drawing::Size(72, 17);
            this->check_gtmod2->TabIndex = 14;
            this->check_gtmod2->Text = L"Modifier 2";
            this->check_gtmod2->UseVisualStyleBackColor = false;
            this->check_gtmod2->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_gtmod2_changed);
            // 
            // check_gtmod1
            // 
            this->check_gtmod1->AutoSize = true;
            this->check_gtmod1->BackColor = System::Drawing::Color::Transparent;
            this->check_gtmod1->Enabled = false;
            this->check_gtmod1->Location = System::Drawing::Point(137, 24);
            this->check_gtmod1->Name = L"check_gtmod1";
            this->check_gtmod1->Size = System::Drawing::Size(72, 17);
            this->check_gtmod1->TabIndex = 13;
            this->check_gtmod1->Text = L"Modifier 1";
            this->check_gtmod1->UseVisualStyleBackColor = false;
            this->check_gtmod1->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_gtmod1_changed);
            // 
            // group_indicator
            // 
            this->group_indicator->Controls->Add(this->check_friendindicators);
            this->group_indicator->Controls->Add(this->combo_radar);
            this->group_indicator->Controls->Add(this->label_radar);
            this->group_indicator->Controls->Add(this->combo_objectives);
            this->group_indicator->Controls->Add(this->label_objectives);
            this->group_indicator->Location = System::Drawing::Point(379, 522);
            this->group_indicator->Name = L"group_indicator";
            this->group_indicator->Size = System::Drawing::Size(170, 137);
            this->group_indicator->TabIndex = 16;
            this->group_indicator->TabStop = false;
            this->group_indicator->Text = L"Indicator options";
            // 
            // check_friendindicators
            // 
            this->check_friendindicators->AutoSize = true;
            this->check_friendindicators->Location = System::Drawing::Point(12, 111);
            this->check_friendindicators->Name = L"check_friendindicators";
            this->check_friendindicators->Size = System::Drawing::Size(153, 17);
            this->check_friendindicators->TabIndex = 16;
            this->check_friendindicators->Text = L"Friend indicators on screen";
            this->check_friendindicators->UseVisualStyleBackColor = true;
            this->check_friendindicators->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_friendindicators_changed);
            // 
            // combo_radar
            // 
            this->combo_radar->DropDownHeight = 100;
            this->combo_radar->FormattingEnabled = true;
            this->combo_radar->IntegralHeight = false;
            this->combo_radar->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"All", L"Friends", L"No" });
            this->combo_radar->Location = System::Drawing::Point(12, 80);
            this->combo_radar->Name = L"combo_radar";
            this->combo_radar->Size = System::Drawing::Size(110, 21);
            this->combo_radar->TabIndex = 8;
            this->combo_radar->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_radar_changed);
            // 
            // label_radar
            // 
            this->label_radar->AutoSize = true;
            this->label_radar->Location = System::Drawing::Point(9, 64);
            this->label_radar->Name = L"label_radar";
            this->label_radar->Size = System::Drawing::Size(157, 13);
            this->label_radar->TabIndex = 7;
            this->label_radar->Text = L"Other players on motion tracker:";
            // 
            // combo_objectives
            // 
            this->combo_objectives->DropDownHeight = 100;
            this->combo_objectives->FormattingEnabled = true;
            this->combo_objectives->IntegralHeight = false;
            this->combo_objectives->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Motion Tracker", L"Nav Points", L"None" });
            this->combo_objectives->Location = System::Drawing::Point(12, 35);
            this->combo_objectives->Name = L"combo_objectives";
            this->combo_objectives->Size = System::Drawing::Size(110, 21);
            this->combo_objectives->TabIndex = 6;
            this->combo_objectives->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_objectives_changed);
            // 
            // label_objectives
            // 
            this->label_objectives->AutoSize = true;
            this->label_objectives->Location = System::Drawing::Point(9, 19);
            this->label_objectives->Name = L"label_objectives";
            this->label_objectives->Size = System::Drawing::Size(103, 13);
            this->label_objectives->TabIndex = 5;
            this->label_objectives->Text = L"Objectives indicator:";
            // 
            // group_teamplay
            // 
            this->group_teamplay->Controls->Add(this->combo_friendlyfire);
            this->group_teamplay->Controls->Add(this->label2);
            this->group_teamplay->Controls->Add(this->combo_friendlyfirepenalty);
            this->group_teamplay->Controls->Add(this->label_friendlyfirepenalty);
            this->group_teamplay->Controls->Add(this->check_teambalance);
            this->group_teamplay->Location = System::Drawing::Point(564, 522);
            this->group_teamplay->Name = L"group_teamplay";
            this->group_teamplay->Size = System::Drawing::Size(134, 137);
            this->group_teamplay->TabIndex = 17;
            this->group_teamplay->TabStop = false;
            this->group_teamplay->Text = L"Teamplay options";
            // 
            // combo_friendlyfire
            // 
            this->combo_friendlyfire->DropDownHeight = 100;
            this->combo_friendlyfire->FormattingEnabled = true;
            this->combo_friendlyfire->IntegralHeight = false;
            this->combo_friendlyfire->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"Off", L"On", L"Shields Only", L"Explosives Only" });
            this->combo_friendlyfire->Location = System::Drawing::Point(12, 58);
            this->combo_friendlyfire->Name = L"combo_friendlyfire";
            this->combo_friendlyfire->Size = System::Drawing::Size(110, 21);
            this->combo_friendlyfire->TabIndex = 22;
            this->combo_friendlyfire->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_friendlyfire_changed);
            // 
            // label2
            // 
            this->label2->AutoSize = true;
            this->label2->Location = System::Drawing::Point(9, 42);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(63, 13);
            this->label2->TabIndex = 21;
            this->label2->Text = L"Friendly fire:";
            // 
            // combo_friendlyfirepenalty
            // 
            this->combo_friendlyfirepenalty->DropDownHeight = 100;
            this->combo_friendlyfirepenalty->FormattingEnabled = true;
            this->combo_friendlyfirepenalty->IntegralHeight = false;
            this->combo_friendlyfirepenalty->Items->AddRange(gcnew cli::array< System::Object^  >(4) {
                L"None", L"5 Seconds", L"10 Seconds",
                    L"15 Seconds"
            });
            this->combo_friendlyfirepenalty->Location = System::Drawing::Point(12, 103);
            this->combo_friendlyfirepenalty->Name = L"combo_friendlyfirepenalty";
            this->combo_friendlyfirepenalty->Size = System::Drawing::Size(110, 21);
            this->combo_friendlyfirepenalty->TabIndex = 20;
            this->combo_friendlyfirepenalty->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_friendlyfirepenalty_changed);
            // 
            // label_friendlyfirepenalty
            // 
            this->label_friendlyfirepenalty->AutoSize = true;
            this->label_friendlyfirepenalty->Location = System::Drawing::Point(9, 87);
            this->label_friendlyfirepenalty->Name = L"label_friendlyfirepenalty";
            this->label_friendlyfirepenalty->Size = System::Drawing::Size(100, 13);
            this->label_friendlyfirepenalty->TabIndex = 19;
            this->label_friendlyfirepenalty->Text = L"Friendly fire penalty:";
            // 
            // check_teambalance
            // 
            this->check_teambalance->AutoSize = true;
            this->check_teambalance->Location = System::Drawing::Point(12, 20);
            this->check_teambalance->Name = L"check_teambalance";
            this->check_teambalance->Size = System::Drawing::Size(115, 17);
            this->check_teambalance->TabIndex = 17;
            this->check_teambalance->Text = L"Auto team balance";
            this->check_teambalance->UseVisualStyleBackColor = true;
            this->check_teambalance->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_autoteambalance_changed);
            // 
            // tab_main
            // 
            this->tab_main->Controls->Add(this->Normal);
            this->tab_main->Controls->Add(this->Advanced);
            this->tab_main->Controls->Add(this->Settings);
            this->tab_main->ImeMode = System::Windows::Forms::ImeMode::NoControl;
            this->tab_main->ItemSize = System::Drawing::Size(100, 24);
            this->tab_main->Location = System::Drawing::Point(12, 12);
            this->tab_main->Margin = System::Windows::Forms::Padding(4);
            this->tab_main->Name = L"tab_main";
            this->tab_main->Padding = System::Drawing::Point(0, 0);
            this->tab_main->SelectedIndex = 0;
            this->tab_main->ShowToolTips = true;
            this->tab_main->Size = System::Drawing::Size(720, 703);
            this->tab_main->SizeMode = System::Windows::Forms::TabSizeMode::Fixed;
            this->tab_main->TabIndex = 18;
            this->tab_main->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::tab_main_indexchanged);
            // 
            // Normal
            // 
            this->Normal->BackColor = System::Drawing::Color::White;
            this->Normal->Controls->Add(this->banner);
            this->Normal->Controls->Add(this->groupBox1);
            this->Normal->Controls->Add(this->group_item);
            this->Normal->Controls->Add(this->group_player);
            this->Normal->Controls->Add(this->group_teamplay);
            this->Normal->Controls->Add(this->group_game);
            this->Normal->Controls->Add(this->group_indicator);
            this->Normal->Location = System::Drawing::Point(4, 28);
            this->Normal->Name = L"Normal";
            this->Normal->Padding = System::Windows::Forms::Padding(8);
            this->Normal->Size = System::Drawing::Size(712, 671);
            this->Normal->TabIndex = 0;
            this->Normal->Text = L"Normal";
            this->Normal->ToolTipText = L"Edit gametypes with an interface that mimics the original game";
            // 
            // banner
            // 
            this->banner->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"banner.BackgroundImage")));
            this->banner->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"banner.Image")));
            this->banner->Location = System::Drawing::Point(12, 528);
            this->banner->Name = L"banner";
            this->banner->Size = System::Drawing::Size(352, 130);
            this->banner->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
            this->banner->TabIndex = 19;
            this->banner->TabStop = false;
            // 
            // groupBox1
            // 
            this->groupBox1->Controls->Add(this->group_blueteam);
            this->groupBox1->Controls->Add(this->group_redteam);
            this->groupBox1->Controls->Add(this->combo_vehiclerespawntime);
            this->groupBox1->Controls->Add(this->label_vehiclerespawntime);
            this->groupBox1->Location = System::Drawing::Point(12, 322);
            this->groupBox1->Name = L"groupBox1";
            this->groupBox1->Size = System::Drawing::Size(686, 192);
            this->groupBox1->TabIndex = 18;
            this->groupBox1->TabStop = false;
            this->groupBox1->Text = L"Vehicle options";
            // 
            // group_blueteam
            // 
            this->group_blueteam->Controls->Add(this->num_blueteam_gunturret);
            this->group_blueteam->Controls->Add(this->label_blueteam_gunturret);
            this->group_blueteam->Controls->Add(this->num_blueteam_banshee);
            this->group_blueteam->Controls->Add(this->label_blueteam_banshee);
            this->group_blueteam->Controls->Add(this->num_blueteam_rockethog);
            this->group_blueteam->Controls->Add(this->label_blueteam_rockethog);
            this->group_blueteam->Controls->Add(this->num_blueteam_scorpion);
            this->group_blueteam->Controls->Add(this->label_blueteam_scorpion);
            this->group_blueteam->Controls->Add(this->num_blueteam_ghost);
            this->group_blueteam->Controls->Add(this->label_blueteam_ghost);
            this->group_blueteam->Controls->Add(this->label_blueteam_vehicleset);
            this->group_blueteam->Controls->Add(this->num_blueteam_warthog);
            this->group_blueteam->Controls->Add(this->label_blueteam_warthog);
            this->group_blueteam->Controls->Add(this->combo_blueteam_vehicleset);
            this->group_blueteam->Location = System::Drawing::Point(409, 16);
            this->group_blueteam->Name = L"group_blueteam";
            this->group_blueteam->Size = System::Drawing::Size(261, 160);
            this->group_blueteam->TabIndex = 21;
            this->group_blueteam->TabStop = false;
            this->group_blueteam->Text = L"Blue team";
            // 
            // num_blueteam_gunturret
            // 
            this->num_blueteam_gunturret->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_blueteam_gunturret->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_blueteam_gunturret->Location = System::Drawing::Point(198, 128);
            this->num_blueteam_gunturret->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_blueteam_gunturret->Name = L"num_blueteam_gunturret";
            this->num_blueteam_gunturret->Size = System::Drawing::Size(42, 20);
            this->num_blueteam_gunturret->TabIndex = 19;
            this->num_blueteam_gunturret->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_blueteam_gunturret_changed);
            // 
            // label_blueteam_gunturret
            // 
            this->label_blueteam_gunturret->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_blueteam_gunturret->Location = System::Drawing::Point(128, 130);
            this->label_blueteam_gunturret->Name = L"label_blueteam_gunturret";
            this->label_blueteam_gunturret->Size = System::Drawing::Size(70, 13);
            this->label_blueteam_gunturret->TabIndex = 20;
            this->label_blueteam_gunturret->Text = L"Gun Turret:";
            this->label_blueteam_gunturret->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_blueteam_banshee
            // 
            this->num_blueteam_banshee->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_blueteam_banshee->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_blueteam_banshee->Location = System::Drawing::Point(198, 98);
            this->num_blueteam_banshee->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_blueteam_banshee->Name = L"num_blueteam_banshee";
            this->num_blueteam_banshee->Size = System::Drawing::Size(42, 20);
            this->num_blueteam_banshee->TabIndex = 17;
            this->num_blueteam_banshee->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_blueteam_banshee_changed);
            // 
            // label_blueteam_banshee
            // 
            this->label_blueteam_banshee->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_blueteam_banshee->Location = System::Drawing::Point(128, 100);
            this->label_blueteam_banshee->Name = L"label_blueteam_banshee";
            this->label_blueteam_banshee->Size = System::Drawing::Size(70, 13);
            this->label_blueteam_banshee->TabIndex = 18;
            this->label_blueteam_banshee->Text = L"Banshee:";
            this->label_blueteam_banshee->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_blueteam_rockethog
            // 
            this->num_blueteam_rockethog->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_blueteam_rockethog->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_blueteam_rockethog->Location = System::Drawing::Point(198, 68);
            this->num_blueteam_rockethog->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_blueteam_rockethog->Name = L"num_blueteam_rockethog";
            this->num_blueteam_rockethog->Size = System::Drawing::Size(42, 20);
            this->num_blueteam_rockethog->TabIndex = 15;
            this->num_blueteam_rockethog->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_blueteam_rockethog_changed);
            // 
            // label_blueteam_rockethog
            // 
            this->label_blueteam_rockethog->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_blueteam_rockethog->Location = System::Drawing::Point(128, 70);
            this->label_blueteam_rockethog->Name = L"label_blueteam_rockethog";
            this->label_blueteam_rockethog->Size = System::Drawing::Size(70, 13);
            this->label_blueteam_rockethog->TabIndex = 16;
            this->label_blueteam_rockethog->Text = L"Rocket Hog:";
            this->label_blueteam_rockethog->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_blueteam_scorpion
            // 
            this->num_blueteam_scorpion->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_blueteam_scorpion->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_blueteam_scorpion->Location = System::Drawing::Point(77, 126);
            this->num_blueteam_scorpion->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_blueteam_scorpion->Name = L"num_blueteam_scorpion";
            this->num_blueteam_scorpion->Size = System::Drawing::Size(42, 20);
            this->num_blueteam_scorpion->TabIndex = 13;
            this->num_blueteam_scorpion->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_blueteam_scorpion_changed);
            // 
            // label_blueteam_scorpion
            // 
            this->label_blueteam_scorpion->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_blueteam_scorpion->Location = System::Drawing::Point(7, 128);
            this->label_blueteam_scorpion->Name = L"label_blueteam_scorpion";
            this->label_blueteam_scorpion->Size = System::Drawing::Size(70, 13);
            this->label_blueteam_scorpion->TabIndex = 14;
            this->label_blueteam_scorpion->Text = L"Scorpion:";
            this->label_blueteam_scorpion->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_blueteam_ghost
            // 
            this->num_blueteam_ghost->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_blueteam_ghost->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_blueteam_ghost->Location = System::Drawing::Point(77, 96);
            this->num_blueteam_ghost->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_blueteam_ghost->Name = L"num_blueteam_ghost";
            this->num_blueteam_ghost->Size = System::Drawing::Size(42, 20);
            this->num_blueteam_ghost->TabIndex = 11;
            this->num_blueteam_ghost->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_blueteam_ghost_changed);
            // 
            // label_blueteam_ghost
            // 
            this->label_blueteam_ghost->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_blueteam_ghost->Location = System::Drawing::Point(7, 98);
            this->label_blueteam_ghost->Name = L"label_blueteam_ghost";
            this->label_blueteam_ghost->Size = System::Drawing::Size(70, 13);
            this->label_blueteam_ghost->TabIndex = 12;
            this->label_blueteam_ghost->Text = L"Ghost:";
            this->label_blueteam_ghost->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // label_blueteam_vehicleset
            // 
            this->label_blueteam_vehicleset->AutoSize = true;
            this->label_blueteam_vehicleset->Location = System::Drawing::Point(9, 19);
            this->label_blueteam_vehicleset->Name = L"label_blueteam_vehicleset";
            this->label_blueteam_vehicleset->Size = System::Drawing::Size(62, 13);
            this->label_blueteam_vehicleset->TabIndex = 8;
            this->label_blueteam_vehicleset->Text = L"Vehicle set:";
            // 
            // num_blueteam_warthog
            // 
            this->num_blueteam_warthog->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_blueteam_warthog->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_blueteam_warthog->Location = System::Drawing::Point(77, 66);
            this->num_blueteam_warthog->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_blueteam_warthog->Name = L"num_blueteam_warthog";
            this->num_blueteam_warthog->Size = System::Drawing::Size(42, 20);
            this->num_blueteam_warthog->TabIndex = 7;
            this->num_blueteam_warthog->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_blueteam_warthog_changed);
            // 
            // label_blueteam_warthog
            // 
            this->label_blueteam_warthog->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_blueteam_warthog->Location = System::Drawing::Point(7, 68);
            this->label_blueteam_warthog->Name = L"label_blueteam_warthog";
            this->label_blueteam_warthog->Size = System::Drawing::Size(70, 13);
            this->label_blueteam_warthog->TabIndex = 10;
            this->label_blueteam_warthog->Text = L"Warthog:";
            this->label_blueteam_warthog->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // combo_blueteam_vehicleset
            // 
            this->combo_blueteam_vehicleset->AutoCompleteCustomSource->AddRange(gcnew cli::array< System::String^  >(7) {
                L"Never", L"30 Seconds",
                    L"60 Seconds", L"90 Seconds", L"2 Minutes", L"3 Minutes", L"5 Minutes"
            });
            this->combo_blueteam_vehicleset->DropDownHeight = 150;
            this->combo_blueteam_vehicleset->FormattingEnabled = true;
            this->combo_blueteam_vehicleset->IntegralHeight = false;
            this->combo_blueteam_vehicleset->Items->AddRange(gcnew cli::array< System::Object^  >(9) {
                L"Default", L"None", L"Warthogs",
                    L"Ghosts", L"Scorpions", L"Rocket Warthogs", L"Banshees", L"Gun Turrets", L"Custom"
            });
            this->combo_blueteam_vehicleset->Location = System::Drawing::Point(12, 35);
            this->combo_blueteam_vehicleset->Name = L"combo_blueteam_vehicleset";
            this->combo_blueteam_vehicleset->Size = System::Drawing::Size(110, 21);
            this->combo_blueteam_vehicleset->TabIndex = 9;
            this->combo_blueteam_vehicleset->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_blueteam_vehicleset_changed);
            // 
            // group_redteam
            // 
            this->group_redteam->Controls->Add(this->num_redteam_gunturret);
            this->group_redteam->Controls->Add(this->label_redteam_gunturret);
            this->group_redteam->Controls->Add(this->num_redteam_banshee);
            this->group_redteam->Controls->Add(this->label_redteam_banshee);
            this->group_redteam->Controls->Add(this->num_redteam_rockethog);
            this->group_redteam->Controls->Add(this->label_redteam_rockethog);
            this->group_redteam->Controls->Add(this->num_redteam_scorpion);
            this->group_redteam->Controls->Add(this->label_redteam_scorpion);
            this->group_redteam->Controls->Add(this->num_redteam_ghost);
            this->group_redteam->Controls->Add(this->label_redteam_ghost);
            this->group_redteam->Controls->Add(this->label_redteam_vehicleset);
            this->group_redteam->Controls->Add(this->num_redteam_warthog);
            this->group_redteam->Controls->Add(this->label_redteam_warthog);
            this->group_redteam->Controls->Add(this->combo_redteam_vehicleset);
            this->group_redteam->Location = System::Drawing::Point(133, 16);
            this->group_redteam->Name = L"group_redteam";
            this->group_redteam->Size = System::Drawing::Size(261, 160);
            this->group_redteam->TabIndex = 11;
            this->group_redteam->TabStop = false;
            this->group_redteam->Text = L"Red team";
            // 
            // num_redteam_gunturret
            // 
            this->num_redteam_gunturret->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_redteam_gunturret->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_redteam_gunturret->Location = System::Drawing::Point(198, 129);
            this->num_redteam_gunturret->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_redteam_gunturret->Name = L"num_redteam_gunturret";
            this->num_redteam_gunturret->Size = System::Drawing::Size(42, 20);
            this->num_redteam_gunturret->TabIndex = 19;
            this->num_redteam_gunturret->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_redteam_gunturret_changed);
            // 
            // label_redteam_gunturret
            // 
            this->label_redteam_gunturret->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_redteam_gunturret->Location = System::Drawing::Point(128, 131);
            this->label_redteam_gunturret->Name = L"label_redteam_gunturret";
            this->label_redteam_gunturret->Size = System::Drawing::Size(70, 13);
            this->label_redteam_gunturret->TabIndex = 20;
            this->label_redteam_gunturret->Text = L"Gun Turret:";
            this->label_redteam_gunturret->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_redteam_banshee
            // 
            this->num_redteam_banshee->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_redteam_banshee->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_redteam_banshee->Location = System::Drawing::Point(198, 99);
            this->num_redteam_banshee->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_redteam_banshee->Name = L"num_redteam_banshee";
            this->num_redteam_banshee->Size = System::Drawing::Size(42, 20);
            this->num_redteam_banshee->TabIndex = 17;
            this->num_redteam_banshee->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_redteam_banshee_changed);
            // 
            // label_redteam_banshee
            // 
            this->label_redteam_banshee->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_redteam_banshee->Location = System::Drawing::Point(128, 101);
            this->label_redteam_banshee->Name = L"label_redteam_banshee";
            this->label_redteam_banshee->Size = System::Drawing::Size(70, 13);
            this->label_redteam_banshee->TabIndex = 18;
            this->label_redteam_banshee->Text = L"Banshee:";
            this->label_redteam_banshee->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_redteam_rockethog
            // 
            this->num_redteam_rockethog->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_redteam_rockethog->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_redteam_rockethog->Location = System::Drawing::Point(198, 69);
            this->num_redteam_rockethog->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_redteam_rockethog->Name = L"num_redteam_rockethog";
            this->num_redteam_rockethog->Size = System::Drawing::Size(42, 20);
            this->num_redteam_rockethog->TabIndex = 15;
            this->num_redteam_rockethog->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_redteam_rockethog_changed);
            // 
            // label_redteam_rockethog
            // 
            this->label_redteam_rockethog->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_redteam_rockethog->Location = System::Drawing::Point(128, 71);
            this->label_redteam_rockethog->Name = L"label_redteam_rockethog";
            this->label_redteam_rockethog->Size = System::Drawing::Size(70, 13);
            this->label_redteam_rockethog->TabIndex = 16;
            this->label_redteam_rockethog->Text = L"Rocket Hog:";
            this->label_redteam_rockethog->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_redteam_scorpion
            // 
            this->num_redteam_scorpion->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_redteam_scorpion->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_redteam_scorpion->Location = System::Drawing::Point(77, 127);
            this->num_redteam_scorpion->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_redteam_scorpion->Name = L"num_redteam_scorpion";
            this->num_redteam_scorpion->Size = System::Drawing::Size(42, 20);
            this->num_redteam_scorpion->TabIndex = 13;
            this->num_redteam_scorpion->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_redteam_scorpion_changed);
            // 
            // label_redteam_scorpion
            // 
            this->label_redteam_scorpion->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_redteam_scorpion->Location = System::Drawing::Point(7, 129);
            this->label_redteam_scorpion->Name = L"label_redteam_scorpion";
            this->label_redteam_scorpion->Size = System::Drawing::Size(70, 13);
            this->label_redteam_scorpion->TabIndex = 14;
            this->label_redteam_scorpion->Text = L"Scorpion:";
            this->label_redteam_scorpion->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // num_redteam_ghost
            // 
            this->num_redteam_ghost->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_redteam_ghost->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_redteam_ghost->Location = System::Drawing::Point(77, 97);
            this->num_redteam_ghost->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_redteam_ghost->Name = L"num_redteam_ghost";
            this->num_redteam_ghost->Size = System::Drawing::Size(42, 20);
            this->num_redteam_ghost->TabIndex = 11;
            this->num_redteam_ghost->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_redteam_ghost_changed);
            // 
            // label_redteam_ghost
            // 
            this->label_redteam_ghost->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_redteam_ghost->Location = System::Drawing::Point(7, 99);
            this->label_redteam_ghost->Name = L"label_redteam_ghost";
            this->label_redteam_ghost->Size = System::Drawing::Size(70, 13);
            this->label_redteam_ghost->TabIndex = 12;
            this->label_redteam_ghost->Text = L"Ghost:";
            this->label_redteam_ghost->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // label_redteam_vehicleset
            // 
            this->label_redteam_vehicleset->AutoSize = true;
            this->label_redteam_vehicleset->Location = System::Drawing::Point(9, 19);
            this->label_redteam_vehicleset->Name = L"label_redteam_vehicleset";
            this->label_redteam_vehicleset->Size = System::Drawing::Size(62, 13);
            this->label_redteam_vehicleset->TabIndex = 8;
            this->label_redteam_vehicleset->Text = L"Vehicle set:";
            // 
            // num_redteam_warthog
            // 
            this->num_redteam_warthog->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->num_redteam_warthog->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
            this->num_redteam_warthog->Location = System::Drawing::Point(77, 67);
            this->num_redteam_warthog->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
            this->num_redteam_warthog->Name = L"num_redteam_warthog";
            this->num_redteam_warthog->Size = System::Drawing::Size(42, 20);
            this->num_redteam_warthog->TabIndex = 7;
            this->num_redteam_warthog->ValueChanged += gcnew System::EventHandler(this, &MainForm::num_redteam_warthog_changed);
            // 
            // label_redteam_warthog
            // 
            this->label_redteam_warthog->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
            this->label_redteam_warthog->Location = System::Drawing::Point(7, 69);
            this->label_redteam_warthog->Name = L"label_redteam_warthog";
            this->label_redteam_warthog->Size = System::Drawing::Size(70, 13);
            this->label_redteam_warthog->TabIndex = 10;
            this->label_redteam_warthog->Text = L"Warthog:";
            this->label_redteam_warthog->TextAlign = System::Drawing::ContentAlignment::TopRight;
            // 
            // combo_redteam_vehicleset
            // 
            this->combo_redteam_vehicleset->AutoCompleteCustomSource->AddRange(gcnew cli::array< System::String^  >(7) {
                L"Never", L"30 Seconds",
                    L"60 Seconds", L"90 Seconds", L"2 Minutes", L"3 Minutes", L"5 Minutes"
            });
            this->combo_redteam_vehicleset->DropDownHeight = 150;
            this->combo_redteam_vehicleset->FormattingEnabled = true;
            this->combo_redteam_vehicleset->IntegralHeight = false;
            this->combo_redteam_vehicleset->Items->AddRange(gcnew cli::array< System::Object^  >(9) {
                L"Default", L"None", L"Warthogs",
                    L"Ghosts", L"Scorpions", L"Rocket Warthogs", L"Banshees", L"Gun Turrets", L"Custom"
            });
            this->combo_redteam_vehicleset->Location = System::Drawing::Point(12, 35);
            this->combo_redteam_vehicleset->Name = L"combo_redteam_vehicleset";
            this->combo_redteam_vehicleset->Size = System::Drawing::Size(110, 21);
            this->combo_redteam_vehicleset->TabIndex = 9;
            this->combo_redteam_vehicleset->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_redteam_vehicleset_changed);
            // 
            // combo_vehiclerespawntime
            // 
            this->combo_vehiclerespawntime->AutoCompleteCustomSource->AddRange(gcnew cli::array< System::String^  >(7) {
                L"Never", L"30 Seconds",
                    L"60 Seconds", L"90 Seconds", L"2 Minutes", L"3 Minutes", L"5 Minutes"
            });
            this->combo_vehiclerespawntime->DropDownHeight = 100;
            this->combo_vehiclerespawntime->FormattingEnabled = true;
            this->combo_vehiclerespawntime->IntegralHeight = false;
            this->combo_vehiclerespawntime->Items->AddRange(gcnew cli::array< System::Object^  >(7) {
                L"Never", L"30 Seconds", L"60 Seconds",
                    L"90 Seconds", L"2 Minutes", L"3 Minutes", L"5 Minutes"
            });
            this->combo_vehiclerespawntime->Location = System::Drawing::Point(12, 35);
            this->combo_vehiclerespawntime->Name = L"combo_vehiclerespawntime";
            this->combo_vehiclerespawntime->Size = System::Drawing::Size(110, 21);
            this->combo_vehiclerespawntime->TabIndex = 6;
            this->combo_vehiclerespawntime->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_vehiclerespawntime_changed);
            // 
            // label_vehiclerespawntime
            // 
            this->label_vehiclerespawntime->AutoSize = true;
            this->label_vehiclerespawntime->Location = System::Drawing::Point(9, 19);
            this->label_vehiclerespawntime->Name = L"label_vehiclerespawntime";
            this->label_vehiclerespawntime->Size = System::Drawing::Size(110, 13);
            this->label_vehiclerespawntime->TabIndex = 5;
            this->label_vehiclerespawntime->Text = L"Vehicle respawn time:";
            // 
            // Advanced
            // 
            this->Advanced->BackColor = System::Drawing::Color::White;
            this->Advanced->BackgroundImageLayout = System::Windows::Forms::ImageLayout::None;
            this->Advanced->Controls->Add(this->group_details);
            this->Advanced->Controls->Add(this->list_properties);
            this->Advanced->Location = System::Drawing::Point(4, 28);
            this->Advanced->Name = L"Advanced";
            this->Advanced->Padding = System::Windows::Forms::Padding(3);
            this->Advanced->Size = System::Drawing::Size(712, 671);
            this->Advanced->TabIndex = 1;
            this->Advanced->Text = L"Advanced";
            this->Advanced->ToolTipText = L"Edit gametypes with a custom advanced interface";
            // 
            // group_details
            // 
            this->group_details->BackColor = System::Drawing::Color::Transparent;
            this->group_details->Controls->Add(this->browser_details);
            this->group_details->Location = System::Drawing::Point(12, 475);
            this->group_details->Name = L"group_details";
            this->group_details->Size = System::Drawing::Size(686, 182);
            this->group_details->TabIndex = 2;
            this->group_details->TabStop = false;
            this->group_details->Text = L"Details";
            // 
            // browser_details
            // 
            this->browser_details->AllowWebBrowserDrop = false;
            this->browser_details->Dock = System::Windows::Forms::DockStyle::Fill;
            this->browser_details->IsWebBrowserContextMenuEnabled = false;
            this->browser_details->Location = System::Drawing::Point(3, 16);
            this->browser_details->MinimumSize = System::Drawing::Size(20, 20);
            this->browser_details->Name = L"browser_details";
            this->browser_details->ScriptErrorsSuppressed = true;
            this->browser_details->Size = System::Drawing::Size(680, 163);
            this->browser_details->TabIndex = 0;
            this->browser_details->Url = (gcnew System::Uri(L"", System::UriKind::Relative));
            this->browser_details->WebBrowserShortcutsEnabled = false;
            // 
            // list_properties
            // 
            this->list_properties->AutoArrange = false;
            this->list_properties->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->list_properties->Columns->AddRange(gcnew cli::array< System::Windows::Forms::ColumnHeader^  >(4) {
                this->prop, this->propertyvalue,
                    this->type, this->description
            });
            this->list_properties->FullRowSelect = true;
            listViewGroup13->Header = L"Game options";
            listViewGroup13->Name = L"gameoptions";
            listViewGroup14->Header = L"Teamplay options";
            listViewGroup14->Name = L"teamplayoptions";
            listViewGroup15->Header = L"Player options";
            listViewGroup15->Name = L"playeroptions";
            listViewGroup16->Header = L"Item options";
            listViewGroup16->Name = L"itemoptions";
            listViewGroup17->Header = L"Vehicle options";
            listViewGroup17->Name = L"vehicleoptions";
            listViewGroup18->Header = L"Indicator options";
            listViewGroup18->Name = L"indicatoroptions";
            this->list_properties->Groups->AddRange(gcnew cli::array< System::Windows::Forms::ListViewGroup^  >(6) {
                listViewGroup13,
                    listViewGroup14, listViewGroup15, listViewGroup16, listViewGroup17, listViewGroup18
            });
            this->list_properties->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Nonclickable;
            this->list_properties->HideSelection = false;
            listViewItem95->Group = listViewGroup13;
            listViewItem95->UseItemStyleForSubItems = false;
            listViewItem96->Group = listViewGroup13;
            listViewItem96->StateImageIndex = 0;
            listViewItem97->Group = listViewGroup13;
            listViewItem97->StateImageIndex = 0;
            listViewItem98->Group = listViewGroup13;
            listViewItem98->StateImageIndex = 0;
            listViewItem99->Group = listViewGroup13;
            listViewItem99->StateImageIndex = 0;
            listViewItem100->Group = listViewGroup13;
            listViewItem100->StateImageIndex = 0;
            listViewItem101->Group = listViewGroup13;
            listViewItem101->StateImageIndex = 0;
            listViewItem102->Group = listViewGroup13;
            listViewItem102->StateImageIndex = 0;
            listViewItem103->Group = listViewGroup13;
            listViewItem103->StateImageIndex = 0;
            listViewItem104->Group = listViewGroup14;
            listViewItem104->StateImageIndex = 0;
            listViewItem105->Group = listViewGroup14;
            listViewItem105->StateImageIndex = 0;
            listViewItem106->Group = listViewGroup14;
            listViewItem106->StateImageIndex = 0;
            listViewItem107->Group = listViewGroup14;
            listViewItem107->StateImageIndex = 0;
            listViewItem108->Group = listViewGroup15;
            listViewItem109->Group = listViewGroup15;
            listViewItem110->Group = listViewGroup15;
            listViewItem111->Group = listViewGroup15;
            listViewItem112->Group = listViewGroup15;
            listViewItem113->Group = listViewGroup15;
            listViewItem114->Group = listViewGroup15;
            listViewItem115->Group = listViewGroup15;
            listViewItem116->Group = listViewGroup16;
            listViewItem117->Group = listViewGroup16;
            listViewItem118->Group = listViewGroup16;
            listViewItem119->Group = listViewGroup17;
            listViewItem120->Group = listViewGroup17;
            listViewItem121->Group = listViewGroup17;
            listViewItem122->Group = listViewGroup17;
            listViewItem123->Group = listViewGroup17;
            listViewItem124->Group = listViewGroup17;
            listViewItem125->Group = listViewGroup17;
            listViewItem126->Group = listViewGroup17;
            listViewItem127->Group = listViewGroup17;
            listViewItem128->Group = listViewGroup17;
            listViewItem129->Group = listViewGroup17;
            listViewItem130->Group = listViewGroup17;
            listViewItem131->Group = listViewGroup17;
            listViewItem132->Group = listViewGroup17;
            listViewItem133->Group = listViewGroup17;
            listViewItem134->Group = listViewGroup18;
            listViewItem135->Group = listViewGroup18;
            listViewItem136->Group = listViewGroup18;
            listViewItem137->Group = listViewGroup18;
            listViewItem138->Group = listViewGroup13;
            listViewItem139->Group = listViewGroup13;
            listViewItem140->Group = listViewGroup13;
            listViewItem141->Group = listViewGroup13;
            this->list_properties->Items->AddRange(gcnew cli::array< System::Windows::Forms::ListViewItem^  >(47) {
                listViewItem95, listViewItem96,
                    listViewItem97, listViewItem98, listViewItem99, listViewItem100, listViewItem101, listViewItem102, listViewItem103, listViewItem104,
                    listViewItem105, listViewItem106, listViewItem107, listViewItem108, listViewItem109, listViewItem110, listViewItem111, listViewItem112,
                    listViewItem113, listViewItem114, listViewItem115, listViewItem116, listViewItem117, listViewItem118, listViewItem119, listViewItem120,
                    listViewItem121, listViewItem122, listViewItem123, listViewItem124, listViewItem125, listViewItem126, listViewItem127, listViewItem128,
                    listViewItem129, listViewItem130, listViewItem131, listViewItem132, listViewItem133, listViewItem134, listViewItem135, listViewItem136,
                    listViewItem137, listViewItem138, listViewItem139, listViewItem140, listViewItem141
            });
            this->list_properties->Location = System::Drawing::Point(12, 84);
            this->list_properties->MultiSelect = false;
            this->list_properties->Name = L"list_properties";
            this->list_properties->Size = System::Drawing::Size(686, 382);
            this->list_properties->TabIndex = 0;
            this->list_properties->UseCompatibleStateImageBehavior = false;
            this->list_properties->View = System::Windows::Forms::View::Details;
            this->list_properties->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::list_properties_indexchanged);
            this->list_properties->DoubleClick += gcnew System::EventHandler(this, &MainForm::list_properties_doubleclick);
            this->list_properties->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &MainForm::list_properties_keydown);
            // 
            // prop
            // 
            this->prop->Text = L"Property";
            this->prop->Width = 140;
            // 
            // propertyvalue
            // 
            this->propertyvalue->Text = L"Value";
            this->propertyvalue->Width = 110;
            // 
            // type
            // 
            this->type->Text = L"Data type";
            this->type->Width = 100;
            // 
            // description
            // 
            this->description->Text = L"Description";
            this->description->Width = 246;
            // 
            // Settings
            // 
            this->Settings->BackColor = System::Drawing::Color::White;
            this->Settings->Controls->Add(this->group_update);
            this->Settings->Controls->Add(this->group_settings);
            this->Settings->Controls->Add(this->label_info);
            this->Settings->Location = System::Drawing::Point(4, 28);
            this->Settings->Name = L"Settings";
            this->Settings->Size = System::Drawing::Size(712, 671);
            this->Settings->TabIndex = 2;
            this->Settings->Text = L"Settings";
            this->Settings->ToolTipText = L"View information and settings";
            // 
            // group_update
            // 
            this->group_update->Controls->Add(this->label_update);
            this->group_update->Controls->Add(this->label_project);
            this->group_update->Location = System::Drawing::Point(286, 513);
            this->group_update->Name = L"group_update";
            this->group_update->Size = System::Drawing::Size(411, 146);
            this->group_update->TabIndex = 28;
            this->group_update->TabStop = false;
            this->group_update->Text = L"Updates";
            // 
            // label_update
            // 
            this->label_update->Cursor = System::Windows::Forms::Cursors::Hand;
            this->label_update->ImageAlign = System::Drawing::ContentAlignment::MiddleRight;
            this->label_update->Location = System::Drawing::Point(142, 100);
            this->label_update->Name = L"label_update";
            this->label_update->Size = System::Drawing::Size(131, 24);
            this->label_update->TabIndex = 28;
            this->label_update->Click += gcnew System::EventHandler(this, &MainForm::label_update_click);
            // 
            // label_project
            // 
            this->label_project->Anchor = System::Windows::Forms::AnchorStyles::Left;
            this->label_project->BackColor = System::Drawing::Color::Transparent;
            this->label_project->Cursor = System::Windows::Forms::Cursors::Hand;
            this->label_project->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"label_project.Image")));
            this->label_project->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
            this->label_project->Location = System::Drawing::Point(0, 14);
            this->label_project->Name = L"label_project";
            this->label_project->Size = System::Drawing::Size(409, 128);
            this->label_project->TabIndex = 30;
            this->label_project->Click += gcnew System::EventHandler(this, &MainForm::label_update_click);
            // 
            // group_settings
            // 
            this->group_settings->Controls->Add(this->label_theme);
            this->group_settings->Controls->Add(this->combo_backup);
            this->group_settings->Controls->Add(this->check_debug);
            this->group_settings->Controls->Add(this->check_zeroextrabytes);
            this->group_settings->Controls->Add(this->label_backup);
            this->group_settings->Controls->Add(this->combo_theme);
            this->group_settings->Location = System::Drawing::Point(12, 513);
            this->group_settings->Name = L"group_settings";
            this->group_settings->Size = System::Drawing::Size(259, 146);
            this->group_settings->TabIndex = 26;
            this->group_settings->TabStop = false;
            this->group_settings->Text = L"Settings";
            // 
            // label_theme
            // 
            this->label_theme->AutoSize = true;
            this->label_theme->Location = System::Drawing::Point(134, 19);
            this->label_theme->Name = L"label_theme";
            this->label_theme->Size = System::Drawing::Size(43, 13);
            this->label_theme->TabIndex = 27;
            this->label_theme->Text = L"Theme:";
            // 
            // combo_backup
            // 
            this->combo_backup->FormattingEnabled = true;
            this->combo_backup->Items->AddRange(gcnew cli::array< System::Object^  >(3) {
                L"Once (original)", L"Every time (latest)",
                    L"Off"
            });
            this->combo_backup->Location = System::Drawing::Point(12, 35);
            this->combo_backup->Name = L"combo_backup";
            this->combo_backup->Size = System::Drawing::Size(110, 21);
            this->combo_backup->TabIndex = 28;
            this->combo_backup->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_backup_SelectedIndexChanged);
            // 
            // check_debug
            // 
            this->check_debug->AutoSize = true;
            this->check_debug->Location = System::Drawing::Point(12, 60);
            this->check_debug->Name = L"check_debug";
            this->check_debug->Size = System::Drawing::Size(126, 17);
            this->check_debug->TabIndex = 26;
            this->check_debug->Text = L"Show debug console";
            this->check_debug->UseVisualStyleBackColor = true;
            this->check_debug->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_debug_changed);
            // 
            // check_zeroextrabytes
            // 
            this->check_zeroextrabytes->AutoSize = true;
            this->check_zeroextrabytes->Checked = true;
            this->check_zeroextrabytes->CheckState = System::Windows::Forms::CheckState::Checked;
            this->check_zeroextrabytes->Location = System::Drawing::Point(12, 83);
            this->check_zeroextrabytes->Name = L"check_zeroextrabytes";
            this->check_zeroextrabytes->Size = System::Drawing::Size(118, 17);
            this->check_zeroextrabytes->TabIndex = 31;
            this->check_zeroextrabytes->Text = L"Zero extra file bytes";
            this->check_zeroextrabytes->UseVisualStyleBackColor = true;
            this->check_zeroextrabytes->CheckedChanged += gcnew System::EventHandler(this, &MainForm::check_zeroextrabytes_changed);
            // 
            // label_backup
            // 
            this->label_backup->AutoSize = true;
            this->label_backup->Location = System::Drawing::Point(9, 19);
            this->label_backup->Name = L"label_backup";
            this->label_backup->Size = System::Drawing::Size(88, 13);
            this->label_backup->TabIndex = 24;
            this->label_backup->Text = L"Backup on save:";
            // 
            // combo_theme
            // 
            this->combo_theme->FormattingEnabled = true;
            this->combo_theme->Items->AddRange(gcnew cli::array< System::Object^  >(7) {
                L"Death Island", L"Blood Gulch", L"Damnation",
                    L"Battle Creek", L"Derilect", L"Ice", L"Invidious"
            });
            this->combo_theme->Location = System::Drawing::Point(137, 35);
            this->combo_theme->Name = L"combo_theme";
            this->combo_theme->Size = System::Drawing::Size(110, 21);
            this->combo_theme->TabIndex = 25;
            this->combo_theme->SelectedIndexChanged += gcnew System::EventHandler(this, &MainForm::combo_theme_indexchanged);
            // 
            // label_info
            // 
            this->label_info->Anchor = System::Windows::Forms::AnchorStyles::Top;
            this->label_info->BackColor = System::Drawing::Color::Transparent;
            this->label_info->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->label_info->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label_info->ForeColor = System::Drawing::SystemColors::Window;
            this->label_info->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"label_info.Image")));
            this->label_info->Location = System::Drawing::Point(12, 14);
            this->label_info->Name = L"label_info";
            this->label_info->Size = System::Drawing::Size(686, 490);
            this->label_info->TabIndex = 23;
            this->label_info->Text = L"HaloCE Gametype Editor\r\nv1.0\r\n\r\nmade by noctilucent";
            this->label_info->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // label_name
            // 
            this->label_name->Anchor = System::Windows::Forms::AnchorStyles::Top;
            this->label_name->BackColor = System::Drawing::Color::White;
            this->label_name->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(0)));
            this->label_name->ForeColor = System::Drawing::SystemColors::Window;
            this->label_name->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"label_name.Image")));
            this->label_name->ImageAlign = System::Drawing::ContentAlignment::BottomCenter;
            this->label_name->Location = System::Drawing::Point(28, 48);
            this->label_name->Name = L"label_name";
            this->label_name->Size = System::Drawing::Size(686, 67);
            this->label_name->TabIndex = 22;
            this->label_name->Text = L"New001";
            this->label_name->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->label_name->Click += gcnew System::EventHandler(this, &MainForm::label_name_click);
            // 
            // tab_file
            // 
            this->tab_file->Controls->Add(this->file_open);
            this->tab_file->Controls->Add(this->file_save);
            this->tab_file->Controls->Add(this->file_saveas);
            this->tab_file->ItemSize = System::Drawing::Size(100, 24);
            this->tab_file->Location = System::Drawing::Point(428, 12);
            this->tab_file->Name = L"tab_file";
            this->tab_file->SelectedIndex = 0;
            this->tab_file->ShowToolTips = true;
            this->tab_file->Size = System::Drawing::Size(304, 27);
            this->tab_file->SizeMode = System::Windows::Forms::TabSizeMode::Fixed;
            this->tab_file->TabIndex = 19;
            this->tab_file->Click += gcnew System::EventHandler(this, &MainForm::tab_file_click);
            this->tab_file->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::tab_file_mouseup);
            // 
            // file_open
            // 
            this->file_open->Location = System::Drawing::Point(4, 28);
            this->file_open->Name = L"file_open";
            this->file_open->Padding = System::Windows::Forms::Padding(3);
            this->file_open->Size = System::Drawing::Size(296, 0);
            this->file_open->TabIndex = 0;
            this->file_open->Text = L"Open";
            this->file_open->ToolTipText = L"Open a HaloCE gametype for editing";
            this->file_open->UseVisualStyleBackColor = true;
            // 
            // file_save
            // 
            this->file_save->BackColor = System::Drawing::Color::BlueViolet;
            this->file_save->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"file_save.BackgroundImage")));
            this->file_save->ForeColor = System::Drawing::SystemColors::ActiveCaption;
            this->file_save->Location = System::Drawing::Point(4, 28);
            this->file_save->Name = L"file_save";
            this->file_save->Padding = System::Windows::Forms::Padding(3);
            this->file_save->Size = System::Drawing::Size(296, 0);
            this->file_save->TabIndex = 1;
            this->file_save->Text = L"Save";
            this->file_save->ToolTipText = L"Save all changes to the current gametype";
            // 
            // file_saveas
            // 
            this->file_saveas->Location = System::Drawing::Point(4, 28);
            this->file_saveas->Name = L"file_saveas";
            this->file_saveas->Size = System::Drawing::Size(296, 0);
            this->file_saveas->TabIndex = 2;
            this->file_saveas->Text = L"Save As";
            this->file_saveas->ToolTipText = L"Save the current gametype as another file";
            this->file_saveas->UseVisualStyleBackColor = true;
            // 
            // label_warning
            // 
            this->label_warning->BackColor = System::Drawing::Color::Transparent;
            this->label_warning->Location = System::Drawing::Point(344, 15);
            this->label_warning->Name = L"label_warning";
            this->label_warning->Size = System::Drawing::Size(80, 23);
            this->label_warning->TabIndex = 23;
            this->label_warning->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
            // 
            // picbox_notify
            // 
            this->picbox_notify->BackColor = System::Drawing::Color::Transparent;
            this->picbox_notify->Location = System::Drawing::Point(325, 16);
            this->picbox_notify->Name = L"picbox_notify";
            this->picbox_notify->Size = System::Drawing::Size(21, 21);
            this->picbox_notify->TabIndex = 24;
            this->picbox_notify->TabStop = false;
            // 
            // label_save_no
            // 
            this->label_save_no->BackColor = System::Drawing::SystemColors::ControlLight;
            this->label_save_no->Cursor = System::Windows::Forms::Cursors::No;
            this->label_save_no->ForeColor = System::Drawing::SystemColors::GrayText;
            this->label_save_no->Location = System::Drawing::Point(530, 15);
            this->label_save_no->Name = L"label_save_no";
            this->label_save_no->Size = System::Drawing::Size(99, 23);
            this->label_save_no->TabIndex = 25;
            this->label_save_no->Text = L" Save";
            this->label_save_no->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // label_saveas_no
            // 
            this->label_saveas_no->BackColor = System::Drawing::SystemColors::ControlLight;
            this->label_saveas_no->Cursor = System::Windows::Forms::Cursors::No;
            this->label_saveas_no->ForeColor = System::Drawing::SystemColors::GrayText;
            this->label_saveas_no->Location = System::Drawing::Point(630, 15);
            this->label_saveas_no->Name = L"label_saveas_no";
            this->label_saveas_no->Size = System::Drawing::Size(97, 23);
            this->label_saveas_no->TabIndex = 26;
            this->label_saveas_no->Text = L" Save As";
            this->label_saveas_no->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // MainForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Center;
            this->ClientSize = System::Drawing::Size(742, 759);
            this->Controls->Add(this->label_saveas_no);
            this->Controls->Add(this->label_save_no);
            this->Controls->Add(this->picbox_notify);
            this->Controls->Add(this->label_warning);
            this->Controls->Add(this->label_name);
            this->Controls->Add(this->tab_file);
            this->Controls->Add(this->tab_main);
            this->Controls->Add(this->button_close);
            this->Controls->Add(this->text_name);
            this->DoubleBuffered = true;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
            this->MaximizeBox = false;
            this->Name = L"MainForm";
            this->Text = L"HaloCE Gametype Editor";
            this->Load += gcnew System::EventHandler(this, &MainForm::MainForm_Load);
            this->group_player->ResumeLayout(false);
            this->group_player->PerformLayout();
            this->group_item->ResumeLayout(false);
            this->group_item->PerformLayout();
            this->group_game->ResumeLayout(false);
            this->group_game->PerformLayout();
            this->group_indicator->ResumeLayout(false);
            this->group_indicator->PerformLayout();
            this->group_teamplay->ResumeLayout(false);
            this->group_teamplay->PerformLayout();
            this->tab_main->ResumeLayout(false);
            this->Normal->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->banner))->EndInit();
            this->groupBox1->ResumeLayout(false);
            this->groupBox1->PerformLayout();
            this->group_blueteam->ResumeLayout(false);
            this->group_blueteam->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_gunturret))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_banshee))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_rockethog))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_scorpion))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_ghost))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_blueteam_warthog))->EndInit();
            this->group_redteam->ResumeLayout(false);
            this->group_redteam->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_gunturret))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_banshee))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_rockethog))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_scorpion))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_ghost))->EndInit();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->num_redteam_warthog))->EndInit();
            this->Advanced->ResumeLayout(false);
            this->group_details->ResumeLayout(false);
            this->Settings->ResumeLayout(false);
            this->group_update->ResumeLayout(false);
            this->group_settings->ResumeLayout(false);
            this->group_settings->PerformLayout();
            this->tab_file->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picbox_notify))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();

        }
#pragma endregion
	// Events
	// ----------------------------------------------------
private: System::Void button_close_Click(System::Object^ sender, System::EventArgs^ e);
private: System::Void tab_file_click(System::Object^ sender, System::EventArgs^ e);
private: System::Void tab_file_mouseup(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e);

private: System::Void text_name_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void label_name_click(System::Object ^ sender, System::EventArgs ^ e);
private: System::Void label_name_enterfocus(System::Object^ sender, System::EventArgs^ e);
private: System::Void label_name_leavefocus(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_gamemode_changed(System::Object^ sender, System::EventArgs^ e);


	// ----------------------------------------------------
private: System::Void check_team_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_oddmanout_changed(System::Object^ sender, System::EventArgs^ e);

	// ----------------------------------------------------
private: System::Void button_open_click(System::Object^ sender, System::EventArgs^ e);

private: System::Void groupBox1_Enter(System::Object^ sender, System::EventArgs^ e);
private: System::Void MainForm_Load(System::Object^ sender, System::EventArgs^ e);
private: void CheckForUpdateResponse();
private: void ShowSaveError(System::String^ message);
private: System::Void tab_main_indexchanged(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_gtmod1_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_gtmod2_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_gtmod3_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_gtmod4_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void list_properties_indexchanged(System::Object^ sender, System::EventArgs^ e);
private: System::Void list_properties_doubleclick(System::Object^ sender, System::EventArgs^ e);
       
private: System::Void combo_theme_indexchanged(System::Object^ sender, System::EventArgs^ e);
private: System::Void list_properties_keydown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);
private: System::Void combo_scorelimit_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_timelimit_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_gtmod5_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_gtmod1_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_traitwithball_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_traitwithoutball_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_oddballtype_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_ballcount_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void CreateGameOptionControls();
private: System::Void LayoutGameOptions();
private: System::Windows::Forms::ListViewItem^ PropertyRow(int index);
private: int PropertyIndex(System::Windows::Forms::ListViewItem^ row);
private: System::Void SortPropertyRows();
private: System::Void UpdateOffsetColumn();
private: System::Void CreateGameControls();
private: System::Void SetGametypeGame(int iGame);
private: System::Void combo_gametypegame_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_autoteambalance_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_friendlyfire_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_friendlyfirepenalty_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_lives_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_respawntime_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_respawntimegrowth_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_suicidepenalty_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_health_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_shields_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_invisible_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_weaponset_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_startingequipment_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_infgrenades_change(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_vehiclerespawntime_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_redteam_vehicleset_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_redteam_warthog_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_redteam_ghost_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_redteam_scorpion_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_redteam_rockethog_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_redteam_banshee_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_redteam_gunturret_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_blueteam_vehicleset_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_blueteam_warthog_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_blueteam_ghost_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_blueteam_scorpion_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_blueteam_rockethog_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_blueteam_banshee_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void num_blueteam_gunturret_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_objectives_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_friendindicators_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_radar_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_debug_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void check_zeroextrabytes_changed(System::Object^ sender, System::EventArgs^ e);
private: System::Void combo_backup_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
private: System::Void label_update_click(System::Object^ sender, System::EventArgs^ e);
};
}