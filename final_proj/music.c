#include "open_interface.h"
#include "music.h"

/// Load three songs onto the iRobot
/**
 * Before calling this method, be sure to initialize the open interface by calling:
 *
 *   oi_t* sensor = oi_alloc();
 *   oi_init(sensor); 
 *
 */
void load_songs() {

    // Notes: oi_load_song takes four arguments
    // arg1 - an integer from 0 to 16 identifying this song
    // arg2 - an integer that indicates the number of notes in the song (if greater than 16, it will consume the next song index's storage space)
    // arg3 - an array of integers representing the midi note values (example: 60 = C, 61 = C sharp)
    // arg4 - an array of integers representing the duration of each note (in 1/64ths of a second)
    //
    // For a note sheet, see page 12 of the iRobot Creat Open Interface datasheet

    unsigned char rickrollNumNotes = 11;
    unsigned char rickrollNotes[11] = { 53, 55, 48, 55, 57, 60, 58, 57, 53, 55,
                                        48 };
    unsigned char rickrollDuration[11] = { 48, 64, 16, 48, 48, 8, 8, 8, 48, 64,
                                           64 };
    oi_loadSong(RICK_ROLL, rickrollNumNotes, rickrollNotes, rickrollDuration);

    //noise for bats (used when we first enter the cave)
    unsigned char batNumNotes = 12;
    unsigned char batNotes[12] = { 112, 108, 104, 31, 113, 110, 105, 101, 31,
                                   109, 105, 101 };
    unsigned char batDuration[12] = { 2, 2, 3, 8, 2, 2, 2, 3, 14, 2, 2, 3 };
    oi_loadSong(BATS, batNumNotes, batNotes, batDuration);

    unsigned char rockNumNotes = 14;
    unsigned char rockNotes[14] = { 31, 35, 41, 48, 56, 63, 67, 74, 81, 89, 97,
                                    106, 115, 125 };
    unsigned char rockDuration[14] = { 16, 14, 12, 10, 8, 8, 6, 6, 5, 4, 4, 3,
                                       2, 2 };
    oi_loadSong(ROCKS, rockNumNotes, rockNotes, rockDuration);

    unsigned char helpNumNotes = 14;
    unsigned char helpNotes[14] = { 64, 67, 65, 62, 60, 62, 64, 67, 71, 72, 72,
                                    70, 67, 64 };
    unsigned char helpDuration[14] = { 6, 8, 6, 4, 5, 5, 5, 6, 8, 12, 10, 7, 6,
                                       4 };
    oi_loadSong(HELP, helpNumNotes, helpNotes, helpDuration);

}
