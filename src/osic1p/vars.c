#ifdef BUILD_OSIC1P

#include "vars.h"

// Seat 0 is the player. The rest follow the table round: up the left side and
// over the top, then down the right. playerX is the first card's column (a
// right-hand seat's cards run leftward from it); playerY its row. Above it are
// the name and the purse, and the bet is at playerY + playerBetY + 1, with
// the last move on the row above it.
#if OSI_LAYOUT == 48

// Bands of 16 columns: left seats at 0, the centre ones at 16 and right ones
// at 45, whose name and purse end in column 46, under the second card's suit.
// The move and the bet sit by the purse and name rows, beside the name.
unsigned char playerXMaster[] = { 16, 0, 0, 0, 16, 45, 45, 45 };
unsigned char playerYMaster[] = { 10, 10, 6, 2, 2, 2, 6, 10 };

char playerDirMaster[] = { 1, 1, 1, 1, 1, -1, -1, -1 };
char playerBetXMaster[] = { 10, 10, 10, 10, 10, -7, -7, -7 };
char playerBetYMaster[] = { -2, -2, -2, -2, -2, -2, -2, -2 };

#else

// Two columns of four, 12 columns each. The hole cards take 5 columns: the
// left seats' at 0-4, the right ones' at 19-23. The move and the bet are
// beside the cards, toward the middle of the table (a bet of four digits
// reaches column 10 or 13).
unsigned char playerXMaster[] = { 0, 0, 0, 0, 22, 22, 22, 22 };
unsigned char playerYMaster[] = { 20, 16, 6, 2, 2, 6, 16, 20 };

char playerDirMaster[] = { 1, 1, 1, 1, -1, -1, -1, -1 };
char playerBetXMaster[] = { 6, 6, 6, 6, -4, -4, -4, -4 };
char playerBetYMaster[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

#endif

// Seats to use for each player count, indexes into the arrays above
//                               2                3                4
char playerCountIndex[] = {0,4,0,0,0,0,0,0, 0,2,6,0,0,0,0,0, 0,2,4,6,0,0,0,0,
// 5                6                 7                8
   0,2,3,5,6,0,0,0, 0,2,3,4,5,6,0,0,  0,2,3,4,5,6,7,0, 0,1,2,3,4,5,6,7};

#endif /* BUILD_OSIC1P */
