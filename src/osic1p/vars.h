#ifdef BUILD_OSIC1P

#ifndef KEYMAP_H
#define KEYMAP_H

// The Ohio Scientific Challenger 1P (and Superboard II) with the FujiNet card.
// One source, two programs: OSI_LAYOUT picks the screen the 600 board is set
// to. Both are 576 cells, so the back buffer is the same size.
//
//   24  the stock 24x24 screen (32-byte rows). Two-row cards, rank over suit,
//       in two columns of four seats, with the board across the middle. Also
//       what the Briel Superboard III's 32x28 screen runs.
//   48  the C1P Series 2's 64x16 screen, of which 48x12 shows. One-row cards,
//       a rank and a suit, in three bands: three seats over the top, three
//       along the bottom, and a seat each side of the board in the middle.
//
// The character set is a ROM of 256 glyphs, no inverse video: it has the four
// suits ($E5-$E8), lower case, line pieces and a checkerboard (src/osic1p/
// graphics.c). A 630 color board, when there is one, colors a row of cells.
#ifndef OSI_LAYOUT
#define OSI_LAYOUT 24
#endif

#define MIXED_CASE
#define STATUS_TIMER_WIDTH 0

// The rig's build (support/osic1p/build.sh rig) lists the private server's
// dev tables, which have a table for every count of bots
#ifdef DEV_TABLES
#define QUERY_SUFFIX "&dev=1"
#else
#define QUERY_SUFFIX ""
#endif

// Every seat, the player's own too, is a purse row, a name row and the cards,
// and every purse sits at the left of a left-hand seat
#define SEAT_YOU_AS_PLAYER 1
#define LEFT_JUSTIFY_PLAYER_PURSE 255

// The street-end clear covers the chip and four digits of a bet
#define BET_CLEAR_W 5

#if OSI_LAYOUT == 48

#define WIDTH 48
#define HEIGHT 12

// A card is a rank, a suit and a gap: two take 6 columns, five 15
#define HOLE_CARD_STEP 3
#define COMMUNITY_CARD_STEP 3

// Seats are 3 rows (purse, name, cards): rows 0-2, 4-6 and 8-10, in bands of
// 16 columns. The middle band holds the pot (rows 3-5), the board (row 6, by
// the side seats' cards) and the street (row 7). The status bar is row 11.
#define STATUS_LINES 1
#define COMMUNITY_X 17
#define COMMUNITY_Y 6
#define POT_X 20
#define POT_Y 3
#define STREET_X 20
#define STREET_Y 7

// The table list: a title, the header and rule, then one table to a row
#define TABLE_TITLE_ROW 0
#define TABLE_TOP 1
#define TABLE_ROW_HEIGHT 1
#define TABLE_EMPTY_ROW 4

// Rows a screen's fixed texts sit on
#define LEAVING_ROW 4
#define LEAVING_PROGRESS_ROW 6

// 12 rows: no spare line after the help's title, and the keys on one line
#define HOW_TO_PLAY_ROW_START 0
#define SKIP_FIRST_BUMP
#define HELP_TIGHT
#define HELP_KEYS ", . pick the move   U D the amount   ESC menu"

// The in-game menu's box in rows 0-10, clear of the status bar
#define MENU_Y 2

#define TABLE_HINTS "U/D-MOVE RET-JOIN R-EFRESH H-ELP N-AME Q-UIT"

#else /* 24 */

#define WIDTH 24
#define HEIGHT 24

// A card is two by two and a gap: two take 5 columns, five 14
#define HOLE_CARD_STEP 3
#define COMMUNITY_CARD_STEP 3

// Seats are 4 rows (purse, name, 2 of cards), the move and the bet beside the
// cards, in two columns of four: rows 0-3, 4-7, 14-17 and 18-21. Between the
// second and third rows of seats is the board: the street (row 8), the cards
// (rows 9-10, columns 5-18) and the pot (rows 11-13). Rows 22-23 are the
// status bar, which wraps a long result onto row 22.
#define STATUS_LINES 2
#define COMMUNITY_X 5
#define COMMUNITY_Y 9
#define POT_X 8
#define POT_Y 11
#define STREET_X 8
#define STREET_Y 8

// The table list: names in columns 1-16, the players ("1 / 2") against the
// right edge, and the "*" of a table with people at it before them
#define TABLE_LEFT 1
#define TABLE_RIGHT 24
#define TABLE_PLAYERS_HDR 17
#define TABLE_STAR 23
#define TABLE_WIDTH 23
#define TABLE_TITLE_ROW 2
#define TABLE_TOP 4
#define TABLE_ROW_HEIGHT (clientState.tables.count > 8 ? 1 : 2)
#define TABLE_EMPTY_ROW 8

#define HOW_TO_PLAY_ROW_START 1
#define HELP_NARROW

// The moves take the whole bottom line, a column apart, the countdown the line
// above (src/osic1p/graphics.c), and All-in shows as All beside a raise
#define PLAYER_MOVE_START_X 0
#define MOVE_MENU_END (WIDTH-1)
#define MOVE_GAP 1
#define ALLIN_W 3
#define drawMoveTimer osiMoveTimer
void osiMoveTimer(const char *text);

// Every seat has room for its move, the player's own at seven players too
#define MOVES_FIT_ALL_SEATS

// The status text wrapping onto the second line (a \n breaks it)
#define NARROW_STATUS

#define TABLE_HINTS "U/D-MOVE  RET-JOIN\nR-EFR H-ELP N-AME Q-UIT"

#endif /* OSI_LAYOUT */

// The keyboard has no arrows: , and . go sideways, U and D up and down (- and
// = also, for a keyboard where those are awkward). The unused codes are
// placeholders -- readCommonInput() switches on all twelve.
#define KEY_LEFT_ARROW      ','
#define KEY_LEFT_ARROW_2    '<'
#define KEY_LEFT_ARROW_3    0xF1

#define KEY_RIGHT_ARROW     '.'
#define KEY_RIGHT_ARROW_2   '>'
#define KEY_RIGHT_ARROW_3   0xF2

#define KEY_UP_ARROW        'U'
#define KEY_UP_ARROW_2      'u'
#define KEY_UP_ARROW_3      '-'

#define KEY_DOWN_ARROW      'D'
#define KEY_DOWN_ARROW_2    'd'
#define KEY_DOWN_ARROW_3    '='

#define KEY_RETURN       0x0D
#define KEY_ESCAPE       0x1B
#define KEY_ESCAPE_ALT   0x03 // CTRL-C
#define KEY_SPACE        0x20
#define KEY_BACKSPACE    0x5F // RUB OUT

// Keyboard only: readJoystick() always returns 0. cc65's <joystick.h> makes
// JOY_UP() and the rest from these masks, which the C1P target doesn't define.
#define JOY_UP_MASK    0x01
#define JOY_DOWN_MASK  0x02
#define JOY_LEFT_MASK  0x04
#define JOY_RIGHT_MASK 0x08
#define JOY_BTN_1_MASK 0x10

// The cursor in a text field is a solid block, and the active player's name
// is yellow with arrows (src/osic1p/graphics.c)
#define drawTextCursor osiTextCursor
void osiTextCursor(unsigned char col, unsigned char row);
#define drawActiveName osiActiveName
void osiActiveName(unsigned char col, unsigned char row, unsigned char width);

// The main loop listens for a key this many frames each time round (a tap
// is shorter than a call to the server)
#define POLL_KEYS_FRAMES 20

#define LINE_ENDING 0x0D
#define ALT_LETTER_START 0x0
#define ALT_LETTER_END 0x0
#define ALT_LETTER_AND 0x0

// Screen specific player/bet coordinates (src/osic1p/vars.c)
extern unsigned char playerXMaster[];
extern unsigned char playerYMaster[];

extern char playerDirMaster[];
extern char playerBetXMaster[];
extern char playerBetYMaster[];

// Hard coded arrangement of players around the table by player count: index
// positions in the Master arrays above
extern char playerCountIndex[];

#endif /* KEYMAP_H */

#endif /* BUILD_OSIC1P */
