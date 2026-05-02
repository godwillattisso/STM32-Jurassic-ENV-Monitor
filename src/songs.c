// Song definitions for buzzer
// GT-111P on PA1 (TIM2_CH2)
#include "songs.h"
#include "notes.h"

// ─── BPM and duration macros ──────────────────────────────────────────────
#define BPM        72
#define WHOLE      (4 * (60000 / BPM))
#define HALF       (2 * (60000 / BPM))
#define QUARTER    (1 * (60000 / BPM))
#define EIGHTH     (QUARTER / 2)
#define SIXTEENTH  (QUARTER / 4)
#define DOTTED_H   (HALF    + QUARTER)
#define DOTTED_Q   (QUARTER + EIGHTH)
#define DOTTED_E   (EIGHTH  + SIXTEENTH)

// ─── Jurassic Park — Main Theme — John Williams ───────────────────────────
// Full melody: C B C C B C C B C D D F F E C D B G E C D G C
//              F E E D D C B C G F C B C G F C B B C C G C B
const Note jurassic_park[] =
{
    // Phrase 1 — C B C
    {NOTE_C5,  DOTTED_Q},
    {NOTE_B4,  EIGHTH},
    {NOTE_C5,  HALF},
    {NOTE_REST, EIGHTH},

    // Phrase 2 — C B C
    {NOTE_C5,  DOTTED_Q},
    {NOTE_B4,  EIGHTH},
    {NOTE_C5,  HALF},
    {NOTE_REST, EIGHTH},

    // Phrase 3 — C B C
    {NOTE_C5,  DOTTED_Q},
    {NOTE_B4,  EIGHTH},
    {NOTE_C5,  QUARTER},
    {NOTE_REST, SIXTEENTH},

    // D D
    {NOTE_D5,  QUARTER},
    {NOTE_REST, SIXTEENTH},
    {NOTE_D5,  QUARTER},
    {NOTE_REST, SIXTEENTH},

    // F F
    {NOTE_F5,  QUARTER},
    {NOTE_REST, SIXTEENTH},
    {NOTE_F5,  QUARTER},
    {NOTE_REST, SIXTEENTH},

    // E C
    {NOTE_E5,  DOTTED_Q},
    {NOTE_C5,  EIGHTH},
    {NOTE_REST, SIXTEENTH},

    // D B
    {NOTE_D5,  DOTTED_Q},
    {NOTE_B4,  EIGHTH},
    {NOTE_REST, SIXTEENTH},

    // G
    {NOTE_G4,  HALF},
    {NOTE_REST, EIGHTH},

    // E C
    {NOTE_E5,  DOTTED_Q},
    {NOTE_C5,  EIGHTH},
    {NOTE_REST, SIXTEENTH},

    // D G
    {NOTE_D5,  DOTTED_Q},
    {NOTE_G4,  EIGHTH},
    {NOTE_REST, SIXTEENTH},

    // C — end of first half
    {NOTE_C5,  HALF},
    {NOTE_REST, EIGHTH},

};

const uint32_t jurassic_park_length = sizeof(jurassic_park) / sizeof(Note);