#pragma once

#include <cstddef>

#include "Structs.h"

namespace HaloCEGametypeEditor {

    // The offsets shown to the user come straight from the layout of Gametype,
    // so stop the build if that layout ever stops matching the file format.
    static_assert(offsetof(Gametype, GameMode) == 0x30, "Gametype layout changed");
    static_assert(offsetof(Gametype, CombatEvolvedCRC) == 0x98, "Gametype layout changed");
    static_assert(offsetof(Gametype, GtMod5) == 0xA0, "Gametype layout changed");
    static_assert(offsetof(Gametype, OddballTraitWithBall) == 0xA4, "Gametype layout changed");
    static_assert(offsetof(Gametype, CRC) == 0xD8, "Gametype layout changed");
    static_assert(sizeof(Gametype) == 0xDC, "Gametype layout changed");

    // Where a row of the Advanced tab's property list is stored in blam.lst.
    // offset is in bytes from the start of the file (the gametype record is read
    // from the very start of the file, so this is also the offset into Gametype).
    // firstBit and lastBit are -1 when the property uses the whole field;
    // otherwise they give the bits it occupies, where bit 0 is the lowest bit.
    struct PropertyLocation {
        int offset;
        int firstBit;
        int lastBit;
    };

    // Looks up the location for a row index of the Advanced tab's property list.
    // The table is in the same order as the rows. Returns false for a row that
    // is not in the table.
    // combatEvolved = false gives the offset in a Halo Custom Edition file, true
    // the offset in a Halo: Combat Evolved file, where the gametype-specific
    // settings are stored 0x20 bytes earlier.
    inline bool GetPropertyLocation(int row, PropertyLocation& location, bool combatEvolved = false) {
        const int parameters = static_cast<int>(offsetof(Gametype, Parameters));
        const int team0Vehicles = static_cast<int>(offsetof(Gametype, RedVehicles));
        const int team1Vehicles = static_cast<int>(offsetof(Gametype, BlueVehicles));

        const PropertyLocation locations[] = {
            { static_cast<int>(offsetof(Gametype, Name)), -1, -1 },                // Name
            { static_cast<int>(offsetof(Gametype, GameMode)), -1, -1 },            // Game mode
            { static_cast<int>(offsetof(Gametype, ScoreLimit)), -1, -1 },          // Score limit
            { static_cast<int>(offsetof(Gametype, TimeLimit)), -1, -1 },           // Time limit
            { static_cast<int>(offsetof(Gametype, GtMod1)), -1, -1 },              // Modifier 1
            { static_cast<int>(offsetof(Gametype, GtMod2)), -1, -1 },              // Modifier 2
            { static_cast<int>(offsetof(Gametype, GtMod3)), -1, -1 },              // Modifier 3
            { static_cast<int>(offsetof(Gametype, GtMod4)), -1, -1 },              // Modifier 4
            { static_cast<int>(offsetof(Gametype, GtMod5)), -1, -1 },              // Modifier 5
            { static_cast<int>(offsetof(Gametype, TeamPlay)), -1, -1 },            // Team play
            { static_cast<int>(offsetof(Gametype, TeamBalance)), -1, -1 },         // Auto team balance
            { static_cast<int>(offsetof(Gametype, FriendlyFire)), -1, -1 },        // Friendly fire
            { static_cast<int>(offsetof(Gametype, FriendlyFirePenalty)), -1, -1 }, // Friendly fire penalty
            { static_cast<int>(offsetof(Gametype, NumLives)), -1, -1 },            // Number of lives
            { static_cast<int>(offsetof(Gametype, RespawnTime)), -1, -1 },         // Respawn time
            { static_cast<int>(offsetof(Gametype, RespawnTimeGrowth)), -1, -1 },   // Respawn time growth
            { static_cast<int>(offsetof(Gametype, SuicidePenalty)), -1, -1 },      // Suicide penalty
            { static_cast<int>(offsetof(Gametype, Health)), -1, -1 },              // Health
            { parameters, 3, 3 },                                                  // Shields
            { static_cast<int>(offsetof(Gametype, OddManOut)), -1, -1 },           // Odd man out
            { parameters, 4, 4 },                                                  // Invisible players
            { static_cast<int>(offsetof(Gametype, WeaponSet)), -1, -1 },           // Weapon set
            { parameters, 5, 5 },                                                  // Starting equipment
            { parameters, 2, 2 },                                                  // Infinite grenades
            { static_cast<int>(offsetof(Gametype, VehicleRespawnTime)), -1, -1 },  // Vehicle respawn time
            { team0Vehicles, 0, 3 },                                               // Team0 vehicle set
            { team0Vehicles, 4, 6 },                                               // Team0 Warthogs
            { team0Vehicles, 7, 9 },                                               // Team0 Ghosts
            { team0Vehicles, 10, 12 },                                             // Team0 Scorpions
            { team0Vehicles, 13, 15 },                                             // Team0 Rocket Warthogs
            { team0Vehicles, 16, 18 },                                             // Team0 Banshees
            { team0Vehicles, 19, 21 },                                             // Team0 Gun Turrets
            { team1Vehicles, 0, 3 },                                               // Team1 vehicle set
            { team1Vehicles, 4, 6 },                                               // Team1 Warthogs
            { team1Vehicles, 7, 9 },                                               // Team1 Ghosts
            { team1Vehicles, 10, 12 },                                             // Team1 Scorpions
            { team1Vehicles, 13, 15 },                                             // Team1 Rocket Warthogs
            { team1Vehicles, 16, 18 },                                             // Team1 Banshees
            { team1Vehicles, 19, 21 },                                             // Team1 Gun Turrets
            { static_cast<int>(offsetof(Gametype, NavIndicator)), -1, -1 },        // Objectives indicator
            { parameters, 0, 0 },                                                  // Enable motion tracker
            { parameters, 6, 6 },                                                  // All players on motion tracker
            { parameters, 1, 1 },                                                  // Friendly indicators on screen
            { static_cast<int>(offsetof(Gametype, OddballTraitWithBall)), -1, -1 },    // Trait with ball
            { static_cast<int>(offsetof(Gametype, OddballTraitWithoutBall)), -1, -1 }, // Trait without ball
            { static_cast<int>(offsetof(Gametype, OddballType)), -1, -1 },             // Ball type
            { static_cast<int>(offsetof(Gametype, OddballBallCount)), -1, -1 },        // Ball spawn count
        };

        const int count = static_cast<int>(sizeof(locations) / sizeof(locations[0]));
        if (row < 0 || row >= count) {
            return false;
        }
        location = locations[row];
        if (combatEvolved && location.offset >= static_cast<int>(offsetof(Gametype, GtMod1))) {
            location.offset -= static_cast<int>(offsetof(Gametype, GtMod1) - offsetof(Gametype, CombatEvolvedModeSettings));
        }
        return true;
    }
}
