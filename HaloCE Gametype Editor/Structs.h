#pragma once
#ifndef STRUCTS_H
#define STRUCTS_H
#include <Windows.h>

// One gametype as Halo Custom Edition stores it at the very start of blam.lst.
// The record is 0xDC (220) bytes; the game pads the file out to 8192 bytes.
// The offset of each field, in bytes from the start of the file, is given in
// its comment. Times are in ticks: 30 ticks = 1 second.
//
// Halo: Combat Evolved (retail) uses the same layout up to 0x78, then keeps its
// gametype-specific settings at 0x7C and its checksum at 0x98. Custom Edition
// leaves those zero and stores the gametype-specific settings 0x20 bytes later,
// starting at 0x9C, with its checksum at 0xD8.
struct Gametype
{
    // 0x00: name, UTF-16, up to 23 characters plus a terminating zero
    wchar_t Name[24];

    // 0x30: game mode (1 = Capture The Flag, 2 = Slayer, 3 = Oddball, 4 = King Of The Hill, 5 = Race)
    DWORD GameMode;

    // 0x34: team play (0 = free for all, 1 = teams)
    DWORD TeamPlay;

    // 0x38: on/off flags, one bit each (bit 0 is the lowest bit)
    //   bit 0 = motion tracker enabled
    //   bit 1 = friend indicators on screen
    //   bit 2 = infinite grenades
    //   bit 3 = no shields
    //   bit 4 = invisible players
    //   bit 5 = generic starting equipment (clear = custom)
    //   bit 6 = only friends on the motion tracker (clear = all players)
    //   bit 7 = unknown; not set in any gametype checked
    DWORD Parameters;

    // 0x3C: objectives indicator (0 = motion tracker, 1 = nav points, 2 = none)
    DWORD NavIndicator;

    // 0x40: odd man out (0 = off, 1 = on)
    DWORD OddManOut;

    // 0x44: respawn time growth in ticks (0 = off, 150 = 5 sec, 300 = 10 sec, 450 = 15 sec)
    DWORD RespawnTimeGrowth;

    // 0x48: respawn time in ticks (0 = instant, 150 = 5 sec, 300 = 10 sec, 450 = 15 sec)
    DWORD RespawnTime;

    // 0x4C: suicide penalty in ticks (0 = none, 150 = 5 sec, 300 = 10 sec, 450 = 15 sec)
    DWORD SuicidePenalty;

    // 0x50: number of lives (0 = unlimited; the game offers 1, 3 and 5)
    DWORD NumLives;

    // 0x54: health multiplier (1.0 = 100%; the game offers 0.5, 1.0, 1.5, 2.0, 3.0 and 4.0)
    float Health;

    // 0x58: score to win (captures for Capture The Flag, kills for Slayer, laps for Race,
    //       minutes for King Of The Hill and Oddball)
    DWORD ScoreLimit;

    // 0x5C: weapon set (0 = normal, 1 = pistols, 2 = rifles, 3 = plasma, 4 = snipers, 5 = no sniping,
    //       6 = rockets, 7 = shotguns, 8 = short range, 9 = human, 10 = covenant, 11 = classic, 12 = heavy)
    DWORD WeaponSet;

    // 0x60: vehicles for team 0 (red, or everyone in free for all), packed into bits:
    //   bits 0-3   = vehicle set (0 = default, 1 = none, 2 = Warthogs, 3 = Ghosts, 4 = Scorpions,
    //                5 = Rocket Warthogs, 6 = Banshees, 7 = Gun Turrets, 8 = custom)
    //   bits 4-6   = Warthogs
    //   bits 7-9   = Ghosts
    //   bits 10-12 = Scorpions
    //   bits 13-15 = Rocket Warthogs
    //   bits 16-18 = Banshees
    //   bits 19-21 = Gun Turrets
    // The six counts only apply when the vehicle set is custom.
    DWORD RedVehicles;

    // 0x64: vehicles for team 1 (blue), packed the same way as RedVehicles
    DWORD BlueVehicles;

    // 0x68: vehicle respawn time in ticks (0 = never, 900 = 30 sec, 1800 = 60 sec)
    DWORD VehicleRespawnTime;

    // 0x6C: friendly fire (0 = off, 1 = on, 2 = shields only, 3 = explosives only)
    DWORD FriendlyFire;

    // 0x70: friendly fire penalty in ticks (0 = none, 150 = 5 sec, 300 = 10 sec, 450 = 15 sec)
    DWORD FriendlyFirePenalty;

    // 0x74: auto team balance (0 = off, 1 = on)
    DWORD TeamBalance;

    // 0x78: time limit in ticks (0 = no limit, 18000 = 10 min, 27000 = 15 min, 36000 = 20 min,
    //       45000 = 25 min, 54000 = 30 min, 81000 = 45 min)
    DWORD TimeLimit;

    // 0x7C: where Halo: Combat Evolved (retail) keeps the gametype-specific settings.
    // These 28 bytes have the same layout as the fields from 0x9C to 0xB7 below
    // (modifiers 1 to 5 and the Oddball settings), just 0x20 bytes earlier.
    // Custom Edition leaves them zero and uses the fields from 0x9C instead.
    // In memory the settings are always kept in the fields from 0x9C; GametypeFile
    // moves them to and from here when a Combat Evolved file is read or written.
    DWORD CombatEvolvedModeSettings[7];

    // 0x98: CRC-32 of the first 0x98 bytes, as used by Halo: Combat Evolved (retail).
    // Custom Edition leaves it zero.
    DWORD CombatEvolvedCRC;

    // 0x9C: gametype modifier 1; its meaning depends on the game mode
    //   Capture The Flag: assault (0 = off, 1 = on)
    //   Slayer:           death bonus, stored inverted (0 = on, 1 = off)
    //   Oddball:          random ball start (0 = off, 1 = on)
    //   King Of The Hill: moving hill (0 = off, 1 = on)
    //   Race:             race type (0 = normal, 1 = any order, 2 = rally)
    BYTE GtMod1;

    // 0x9D: gametype modifier 2
    //   Slayer: kill penalty, stored inverted (0 = on, 1 = off)
    BYTE GtMod2;

    // 0x9E: gametype modifier 3
    //   Capture The Flag: flag must reset (0 = off, 1 = on); a dropped flag is only
    //     returned when a team mate walks over it. This is not the game's separate,
    //     unfinished Force Flag Reset option, which has no setting of its own and
    //     overwrites the score limit at 0x58 instead (1 for No, 3 for Yes).
    //   Slayer:           kill in order (0 = off, 1 = on)
    BYTE GtMod3;

    // 0x9F: gametype modifier 4
    //   Capture The Flag: flag at home to score (0 = off, 1 = on)
    BYTE GtMod4;

    // 0xA0: gametype modifier 5
    //   Capture The Flag: single flag time in ticks (0 = off, 1800 = 1 min, 3600 = 2 min,
    //                     5400 = 3 min, 9000 = 5 min, 18000 = 10 min)
    //   Oddball:          speed with ball (0 = slow, 1 = normal, 2 = fast)
    //   Race:             team scoring (0 = minimum, 1 = maximum, 2 = sum)
    DWORD GtMod5;

    // 0xA4: Oddball trait with ball (0 = none, 1 = invisible, 2 = extra damage, 3 = damage resistant)
    DWORD OddballTraitWithBall;

    // 0xA8: Oddball trait without ball (same values as OddballTraitWithBall)
    DWORD OddballTraitWithoutBall;

    // 0xAC: Oddball game type (0 = normal, 1 = reverse tag, 2 = juggernaut)
    DWORD OddballType;

    // 0xB0: Oddball ball count (1 to 16; the game creates Oddball gametypes with 1)
    DWORD OddballBallCount;

    // 0xB4: unused; zero in every gametype checked, for all five game modes
    DWORD Reserved[9];

    // 0xD8: CRC-32 of the first 0xD8 bytes (everything above)
    DWORD CRC;
};
#endif /* STRUCTS_H */
