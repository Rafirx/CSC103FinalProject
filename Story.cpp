// =====================================================================
// Story.cpp  -  PERSON B
// All story text lives here. Person A's Location class has no text
// field, so every function looks the text up by the location's NAME
// (the string given to SetLocName). Person A: use these exact names!
//
// PREMISE: You drive to the abandoned Hollowbrook Sanatorium because
// your sister Mara called you from inside, then the line went dead.
//
// LOCATION NAMES + SUGGESTED MAP (25 locations):
//  gate            -> foyer | ending_coward
//  foyer           -> reception | east_hall | west_hall | basement_door
//  reception       -> (gives "Flashlight")            -> foyer
//  east_hall       -> patient_ward | pharmacy | foyer     (jump scare)
//  west_hall       -> nurses_station | records | stairwell | foyer
//  patient_ward    -> east_hall
//  pharmacy        -> (gives "Pills", +sanity)        -> east_hall
//  nurses_station  -> (gives "Basement Key")          -> west_hall
//  records         -> west_hall
//  stairwell       -> second_floor | west_hall
//  second_floor    -> theater | chapel | office | stairwell
//  theater         -> second_floor                        (jump scare)
//  chapel          -> (+sanity)                       -> second_floor
//  office          -> rand() lock game, gives "Locket" -> second_floor
//  basement_door   -> needs "Basement Key"            -> boiler_room | foyer
//  boiler_room     -> tunnel | morgue | basement_door
//  tunnel          -> rand() run-or-hide: win -> cell | lose -> ending_caught
//  morgue          -> boiler_room | cell                  (jump scare)
//  cell            -> ritual_room | boiler_room
//  ritual_room     -> ending_escape | ending_caught | ending_keeper (needs "Locket")
//  ending_coward, ending_madness (when sanity hits 0), ending_caught,
//  ending_escape, ending_keeper
//
// Sources:
//   Story text and structure written with help from Claude (Anthropic AI);
//   cite this per the class ai-citations.md page, and feel free to
//   rewrite lines in your own words to make the story yours.
// =====================================================================

#include "Story.h"
using namespace std;

// Returns the story paragraph for one location (empty string if unknown name).
string GetStoryText(string locName) {
    if (locName == "gate") {
        return "Rain hammers the rusted gate of Hollowbrook Sanatorium, closed since 1987. "
               "Three nights ago your sister Mara called you from inside its walls. She "
               "whispered one word, your name, and then the line went dead.\n\n"
               "Her car is still parked in the weeds. The gate hangs open just wide enough "
               "to slip through.";
    } else if (locName == "foyer") {
        return "The foyer smells of mildew and old iron. A reception desk sits to your left. "
               "Hallways stretch east and west, and a door in the back wall leads down to "
               "the basement.\n\nSomewhere above you, a wheelchair creaks slowly across the floor.";
    } else if (locName == "reception") {
        return "Behind the desk you find a working flashlight and a visitor log. The last "
               "entry is dated three nights ago, in your sister's handwriting:\n\n"
               "'Basement. They are still down there.'\n\n"
               "The flashlight flickers to life in your hand.";
    } else if (locName == "east_hall") {
        return "The east hallway is lined with doors, every one of them open except the last. "
               "As you pass, the lights die. Something wet drags itself across the ceiling "
               "above you.\n\nA pale face drops into the beam of your light.";
    } else if (locName == "west_hall") {
        return "The west hallway is quiet. Too quiet. Small dark handprints climb the wall "
               "toward a door marked NURSES' STATION. Other doors lead to the records room "
               "and a stairwell going up.";
    } else if (locName == "patient_ward") {
        return "Rows of iron beds fill the patient ward, leather restraints still buckled. "
               "One sheet rises and falls like it is breathing.\n\n"
               "A chart hangs at the foot of a bed: 'Subject 13. Responding well to the "
               "Quieting.' Your heartbeat is loud in your ears.";
    } else if (locName == "pharmacy") {
        return "Glass crunches under your shoes in the old pharmacy. Most shelves are bare, "
               "but one bottle of calming tablets sits upright on the counter, as if someone "
               "left it for you.\n\nYou take a pill and your hands stop shaking.";
    } else if (locName == "nurses_station") {
        return "A nurse's skeleton slumps over the desk, still wearing her cap. A brass key "
               "on a red ribbon is tucked in her fingers. The tag reads BASEMENT.\n\n"
               "You pry it loose. Behind you, something scratches at the wall.";
    } else if (locName == "records") {
        return "Filing cabinets lean against each other like drunks. You find a folder "
               "labeled Dr. Hale, Director. Inside, his notes describe a ritual called the "
               "Quieting, performed beneath the sanatorium.\n\n"
               "The last page is a drawing of Mara's face, circled over and over in red.";
    } else if (locName == "stairwell") {
        return "The stairwell twists upward into the dark. The banister is warm under your "
               "hand, almost like skin. You decide not to think about that.\n\n"
               "Every step groans, and every groan is answered from above.";
    } else if (locName == "second_floor") {
        return "The second floor landing is split into three doors: the operating theater, "
               "a chapel, and the Director's office. A cold draft pushes you toward the "
               "theater, like the building wants you to go there first.";
    } else if (locName == "theater") {
        return "The operating theater light snaps on by itself. On the table lies a "
               "sheet-covered shape, and then the sheet slides off.\n\n"
               "It is not a body. It is something that has been waiting to meet you. "
               "It screams. You scream back.";
    } else if (locName == "chapel") {
        return "The chapel pews all face away from the altar. A single candle burns on the "
               "front row, though the room has no windows and no draft.\n\n"
               "You kneel and let the quiet wash over you. For a moment, the whispering "
               "stops.";
    } else if (locName == "office") {
        return "Dr. Hale's office is untouched by time. A heavy iron safe sits behind his "
               "desk with a three-digit dial. Scratched into the wood beside it are "
               "countless failed attempts.\n\n"
               "If Mara left something here, it is inside.";
    } else if (locName == "basement_door") {
        return "A heavy iron door blocks the way to the basement, wrapped in rusted "
               "chains. A keyhole shaped like a tear sits in the center. Cold air seeps "
               "through the cracks, carrying a faint hum.\n\n"
               "Someone is singing down there. It sounds like Mara.";
    } else if (locName == "boiler_room") {
        return "The boiler room is hot and wet, like the inside of a mouth. Pipes knock in a "
               "slow rhythm: three knocks, then silence, then three more. A narrow tunnel "
               "opens to the north, and a door marked MORGUE hangs open to the south.";
    } else if (locName == "tunnel") {
        return "The tunnel is pitch black except for your light. Behind you, something "
               "large is breathing. It is getting closer.\n\n"
               "You can run for the far door, or squeeze into a gap in the wall and hold "
               "your breath. You have seconds to choose.";
    } else if (locName == "morgue") {
        return "Steel drawers line the morgue, every one of them pulled open. Every one is "
               "empty except the last, which has a name tag reading MARA.\n\n"
               "As you lean closer, a hand shoots out of the drawer next to it.";
    } else if (locName == "cell") {
        return "A tiny cell, and in the corner sits Mara, alive, pale, humming softly. "
               "She looks up at you with tired eyes.\n\n"
               "'You came,' she whispers. 'But the door behind you is the only way out, "
               "and it is not a door.'";
    } else if (locName == "ritual_room") {
        return "A circle of candles surrounds a stone altar. Above it stands Dr. Hale, or "
               "what is left of him: a tall figure of stretched skin and too many fingers.\n\n"
               "'Give me another to quiet,' he says in a thousand voices. "
               "'One of you may leave. One of you must stay.'";
    } else if (locName == "ending_coward") {
        return "You turn the key, put the car in drive, and do not look back. The rain "
               "keeps falling.\n\n"
               "In the rearview mirror, a pale figure waves from a second floor window. "
               "Your phone buzzes. Unknown number. You never answer it.";
    } else if (locName == "ending_madness") {
        return "The whispers are laughing now, and you laugh with them. The walls are not "
               "walls. The floor is not a floor. A nurse takes your hand and leads you "
               "gently to an empty iron bed.\n\n"
               "Bed 13 has been waiting for you.";
    } else if (locName == "ending_caught") {
        return "Its fingers close around you, too many and too cold. You hear Mara "
               "screaming your name as the light shrinks to a single point.\n\n"
               "Then the singing starts again, and now there are two voices.";
    } else if (locName == "ending_escape") {
        return "You grab Mara's hand and sprint. The tunnel collapses behind you, and the "
               "sanatorium groans like a dying animal.\n\n"
               "You burst through the gate as the sun rises. Mara is shaking but alive. "
               "Hollowbrook is silent for the first time in decades.";
    } else if (locName == "ending_keeper") {
        return "You hold up Mara's locket. Dr. Hale freezes. Inside is a photo of him as a "
               "young man, smiling with his own sister.\n\n"
               "The Quieting breaks. Mara walks free into the dawn, and you stay behind "
               "to keep the doors closed. Hollowbrook has a new keeper now. "
               "It is not so lonely when you learn to listen.";
    }
    return "";   // unknown location name
}

// Returns the ending title, or "" if this location is not an ending.
string GetEndingTitle(string locName) {
    if (locName == "ending_coward") {
        return "ENDING: THE COWARD";
    } else if (locName == "ending_madness") {
        return "ENDING: BED 13";
    } else if (locName == "ending_caught") {
        return "ENDING: THE QUIETING";
    } else if (locName == "ending_escape") {
        return "ENDING: DAWN";
    } else if (locName == "ending_keeper") {
        return "SECRET ENDING: THE KEEPER";
    }
    return "";
}

// A location is an ending if it has an ending title.
bool IsEnding(string locName) {
    return GetEndingTitle(locName) != "";
}

// Locations where a jump scare should play when the player arrives.
bool IsJumpScare(string locName) {
    return locName == "east_hall" || locName == "theater" || locName == "morgue";
}
