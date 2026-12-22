#ifdef BUILD_OSIC1P

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>
#include "vid.h"
#include "../platform-specific/graphics.h"
#include "../platform-specific/util.h"
#include "../misc.h"

// The bottom row is the status bar; the 24x24 screen keeps the row above it
// for the rest of a long result
#define STATUS_Y (HEIGHT - 1)
#define PLAY_ROWS (HEIGHT - STATUS_LINES)

extern uint16_t port_ticks(void);

// Cards are drawn whole, never overlapped
bool always_render_full_cards = 1;

// 0 shows the 630's color (when it is there), 1 doesn't
unsigned char colorMode;

uint8_t cycleNextColor()
{
  if (vid_board)
  {
    colorMode = !colorMode;
    vid_set_color(colorMode == 0);
  }
  return colorMode;
}

void setColorMode(unsigned char mode)
{
  colorMode = mode;
}

void enableDoubleBuffer()
{
  vid_direct(false);
}

void disableDoubleBuffer()
{
  vid_flush();
  vid_direct(true);
}

void drawBuffer()
{
  vid_flush();
}

void drawTextAt(unsigned char col, unsigned char row, const char *text)
{
  vid_text(col, row, text, C_PLAIN);
}

void drawText(unsigned char col, unsigned char row, const char *text)
{
  vid_text(col, row, text, C_PLAIN);
}

void clearStatusBar()
{
  static uint8_t row;

  for (row = PLAY_ROWS; row < HEIGHT; row++)
    vid_fill(0, row, WIDTH, ' ', C_CYAN);
}

// The server sends its text in lower case
static void capitalize(unsigned char col, unsigned char row, const char *text)
{
  if (text[0] >= 'a' && text[0] <= 'z')
    vid_put(col, row, text[0] - 32, C_CYAN);
}

void drawStatusTextAt(unsigned char col, const char *text)
{
  vid_text(col, STATUS_Y, text, C_CYAN);
  capitalize(col, STATUS_Y, text);
}

#if STATUS_LINES > 1
// Where a status text breaks onto the second line: at a \n, or else at the
// last space that leaves a line of WIDTH; its length when it fits on one
static uint8_t status_cut(const char *text, uint8_t len)
{
  static uint8_t cut;

  for (cut = 0; text[cut] && text[cut] != '\n'; cut++)
    ;
  if (text[cut] == '\n')
    return cut;
  if (len <= WIDTH)
    return len;
  cut = WIDTH;
  while (cut > 0 && text[cut] != ' ')
    cut--;
  return cut ? cut : WIDTH;
}
#endif

// Does it fit the bar?
static bool status_fits(const char *text, uint8_t len)
{
#if STATUS_LINES > 1
  static uint8_t cut;

  cut = status_cut(text, len);
  if (cut < len)
    cut++;
  return len - cut <= WIDTH;
#else
  (void)text;
  return len <= WIDTH;
#endif
}

// A result too long for the bar ("... won with four of a kind, nines, kicker
// king") loses clauses from its end, at the commas
static char trimmed[82];

// Text too long for the bar goes on a second line when there is one, at a \n
// or else broken at a space
void drawStatusText(const char *text)
{
  static uint8_t len, cut;

  clearStatusBar();
  len = (uint8_t)strlen(text);
  if (!status_fits(text, len) && len < sizeof(trimmed))
  {
    strcpy(trimmed, text);
    while (!status_fits(trimmed, len))
    {
      for (cut = len; cut > 0 && trimmed[cut] != ','; cut--)
        ;
      if (cut == 0)
        break;
      trimmed[cut] = 0;
      len = cut;
    }
    text = trimmed;
  }
#if STATUS_LINES > 1
  cut = status_cut(text, len);
  if (cut < len)
  {
    for (len = 0; len < cut && len < WIDTH; len++)
      vid_put(len, STATUS_Y - 1, (uint8_t)text[len], C_CYAN);
    capitalize(0, STATUS_Y - 1, text);
    text += cut;
    if (*text == ' ' || *text == '\n')
      text++;
    // The rest of the sentence: no capital
    vid_text(0, STATUS_Y, text, C_CYAN);
    return;
  }
#endif
  drawStatusTextAt(0, text);
}

void drawStatusTimer()
{
}

#ifdef drawMoveTimer
// The countdown, at the right of the line above the moves
void osiMoveTimer(const char *text)
{
  vid_text((unsigned char)(WIDTH - strlen(text)), STATUS_Y - 1, text, C_CYAN);
}
#endif

void drawChip(unsigned char col, unsigned char row)
{
  vid_put(col, row, '$', C_YELLOW);
}

void drawBlank(unsigned char col, unsigned char row)
{
  vid_put(col, row, ' ', C_PLAIN);
}

void osiTextCursor(unsigned char col, unsigned char row)
{
  vid_put(col, row, G_BLOCK, C_PLAIN);
}

// No inverse video: the active player's name is yellow and bracketed by
// arrows on whichever sides have room
void osiActiveName(unsigned char col, unsigned char row, unsigned char width)
{
  vid_recolor(col, row, width, C_YELLOW);
  if (col > 0 && vid_get(col - 1, row) == ' ')
    vid_put(col - 1, row, '>', C_YELLOW);
  if (col + width < WIDTH && vid_get(col + width, row) == ' ')
    vid_put(col + width, row, '<', C_YELLOW);
}

static void frame(unsigned char col, unsigned char row, unsigned char width, unsigned char height)
{
  static unsigned char idx;

  vid_put(col, row, G_TL, C_GREEN);
  vid_fill(col + 1, row, width, G_TOP, C_GREEN);
  vid_put(col + width + 1, row, G_TR, C_GREEN);
  for (idx = 1; idx <= height; idx++)
  {
    vid_put(col, row + idx, G_LEFT, C_GREEN);
    vid_put(col + width + 1, row + idx, G_RIGHT, C_GREEN);
  }
  vid_put(col, row + height + 1, G_BL, C_GREEN);
  vid_fill(col + 1, row + height + 1, width, G_BOTTOM, C_GREEN);
  vid_put(col + width + 1, row + height + 1, G_BR, C_GREEN);
}

void drawBox(unsigned char col, unsigned char row, unsigned char width, unsigned char height)
{
  frame(col, row, width, height);
}

// Leaves the status bar, which a screen may set before clearing the table
void resetScreen()
{
  static unsigned char row;

  for (row = 0; row < PLAY_ROWS; row++)
    vid_fill(0, row, WIDTH, ' ', C_PLAIN);
}

static unsigned char suit_glyph(char letter)
{
  switch (letter)
  {
  case 'h':
    return G_HEART;
  case 'd':
    return G_DIAMOND;
  case 'c':
    return G_CLUB;
  }
  return G_SPADE;
}

// A card is a tile of its color, red for hearts and diamonds and white (grey
// on the 630) for clubs and spades, with a gap after it: on 48x12 one row, the
// rank and the suit; on 24x24 two rows, the rank at the top left and the suit
// at the bottom right. A face-down card is a blue checkerboard. Without a 630
// the tiles don't show and a card is its two glyphs.
void drawCard(unsigned char col, unsigned char row, unsigned char partial, const char *card, unsigned char isHidden)
{
  static uint8_t rank, suit, color;

  (void)partial;
  (void)isHidden;

  if (card[0] == '?')
  {
    vid_fill(col, row, 2, G_BACK, C_BLUE);
#if OSI_LAYOUT != 48
    vid_fill(col, row + 1, 2, G_BACK, C_BLUE);
#endif
    return;
  }

  switch (card[0])
  {
  case 't':
    rank = 'T';
    break;
  case 'a':
  case 'j':
  case 'q':
  case 'k':
    rank = card[0] - 32;
    break;
  default:
    rank = card[0];
  }

  suit = suit_glyph(card[1]);
  color = (suit == G_HEART || suit == G_DIAMOND) ? C_RED : C_WHITE;

  vid_put(col, row, rank, color);
#if OSI_LAYOUT == 48
  vid_put(col + 1, row, suit, color);
#else
  vid_put(col + 1, row, ' ', color);
  vid_put(col, row + 1, ' ', color);
  vid_put(col + 1, row + 1, suit, color);
#endif
}

// The move cursor on the status bar is inverted when there is color and
// bracketed when there is not; elsewhere a rule
void drawLine(unsigned char col, unsigned char row, unsigned char width)
{
  if (row != STATUS_Y)
  {
    vid_fill(col, row, width, G_RULE, C_PLAIN);
    return;
  }
  vid_recolor(col, row, width, C_CYAN | C_INVERT);
  if (col > 0 && vid_get(col - 1, row) == ' ')
    vid_put(col - 1, row, '[', C_CYAN);
  if (col + width < WIDTH && vid_get(col + width, row) == ' ')
    vid_put(col + width, row, ']', C_CYAN);
}

void hideLine(unsigned char col, unsigned char row, unsigned char width)
{
  if (row != STATUS_Y)
  {
    vid_fill(col, row, width, ' ', C_PLAIN);
    return;
  }
  vid_recolor(col, row, width, C_CYAN);
  if (col > 0 && vid_get(col - 1, row) == '[')
    vid_put(col - 1, row, ' ', C_CYAN);
  if (col + width < WIDTH && vid_get(col + width, row) == ']')
    vid_put(col + width, row, ' ', C_CYAN);
}

// The four suits in the corners of the play area
void drawBorder()
{
  vid_put(0, 0, G_SPADE, C_PLAIN);
  vid_put(WIDTH - 1, 0, G_HEART, C_RED);
  vid_put(0, PLAY_ROWS - 1, G_DIAMOND, C_RED);
  vid_put(WIDTH - 1, PLAY_ROWS - 1, G_CLUB, C_PLAIN);
}

void drawLogo()
{
  static unsigned char col, row;

#if OSI_LAYOUT == 48
  row = 1;
#else
  row = 4;
#endif
  col = WIDTH / 2 - 12;
  frame(col, row, 22, 2);
  vid_text(col + 5, row + 1, "F U J I N E T", C_YELLOW);
  vid_text(col + 5, row + 2, "TEXAS HOLD'EM", C_PLAIN);
  vid_put(col + 2, row + 1, G_SPADE, C_PLAIN);
  vid_put(col + 21, row + 1, G_HEART, C_RED);
  vid_put(col + 2, row + 2, G_DIAMOND, C_RED);
  vid_put(col + 21, row + 2, G_CLUB, C_PLAIN);
}

void initGraphics()
{
  vid_init();
  vid_set_color(colorMode == 0);
}

void resetGraphics()
{
  vid_exit();
}

// The C1P has no vertical sync: frames are 1000/60 ms of the card's clock.
// Its keyboard is a matrix nothing scans but the program, so every frame
// looks: cc65's kbhit() keeps the key it finds for the next cgetc().
void waitvsync()
{
  static uint16_t last;
  static uint8_t phase, len;

  vid_flush();
  kbhit();
  len = phase == 2 ? 16 : 17;
  while ((uint16_t)(port_ticks() - last) < len)
    ;
  last = port_ticks();
  phase = phase == 2 ? 0 : phase + 1;
}

#endif /* BUILD_OSIC1P */
