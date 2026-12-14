#pragma once

namespace HaloCEGametypeEditor {

    // Index used for the introduction page shown before a property is selected.
    const int kDetailsIntroPage = 1337;

    // File name (without ".html") of a page in the Details folder. Each file is
    // named after the heading (<h1>) of the page it contains.
    // The names are listed in the same order as the rows of the Advanced tab's
    // property list, so a row index is also an index into this table. The same
    // name is used for the copy embedded in the exe and the copy on GitHub.
    // Any index outside the table, including kDetailsIntroPage, gives the
    // introduction page.
    inline const char* DetailsPageName(int index) {
        static const char* const names[] = {
            "Name",
            "Game mode",
            "Score limit",
            "Time limit",
            "Modifier 1",
            "Modifier 2",
            "Modifier 3",
            "Modifier 4",
            "Modifier 5",
            "Team play",
            "Auto team balance",
            "Friendly fire",
            "Friendly fire penalty",
            "Number of lives",
            "Respawn time",
            "Respawn time growth",
            "Suicide penalty",
            "Health",
            "Shields",
            "Odd man out",
            "Invisible players",
            "Weapon set",
            "Starting equipment",
            "Infinite grenades",
            "Vehicle respawn time",
            "Team0 vehicle set",
            "Team0 Warthogs",
            "Team0 Ghosts",
            "Team0 Scorpions",
            "Team0 Rocket Warthogs",
            "Team0 Banshees",
            "Team0 Gun Turrets",
            "Team1 vehicle set",
            "Team1 Warthogs",
            "Team1 Ghosts",
            "Team1 Scorpions",
            "Team1 Rocket Warthogs",
            "Team1 Banshees",
            "Team1 Gun Turrets",
            "Objectives indicator",
            "Enable motion tracker",
            "All players on motion tracker",
            "Friendly indicators on screen",
            "Trait with ball",
            "Trait without ball",
            "Ball type",
            "Ball spawn count",
        };
        const int count = static_cast<int>(sizeof(names) / sizeof(names[0]));
        return (index >= 0 && index < count) ? names[index] : "Advanced view";
    }
}
