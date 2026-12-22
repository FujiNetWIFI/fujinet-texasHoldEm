# Texas Hold'em on the Ohio Scientific Challenger 1P

`src/osic1p` is the client for the C1P (and Superboard II) with the FujiNet card.
It draws with the character ROM's own glyphs: the four suits, line pieces for the
frames, a checkerboard for face-down cards, lower case. A 630 color board, when
the card's CONFIG has color on, colors the screen: the 630 draws a cell's
background as a dim version of its color, so text is color 0 (white on black)
and the cards are tiles, red for hearts and diamonds, grey for clubs and spades.

One source, two programs, `OSI_LAYOUT=24` (the stock 24x24 screen: 2x2 cards, two
columns of four seats, the board across the middle) and `48` (the Series 2's 48x12:
one-row cards, three bands of seats, the board in the middle one). `boot.s` is the
disk's track 0: it asks the card for the layout CONFIG saved and loads that program
(24x24 when no card answers). The Superboard III's 32x28 runs the 24x24 one.

    make osic1p-dist        build/osic1p/texas.65d       (FUJINET_LIB = fujinet-lib with the osic1p target)
    make osic1p-rig         build/osic1p/texas-rig.65d   for the private server below

Keys: `,` `.` left and right, `U` `D` up and down (the raise), RETURN, ESC (menu),
RUB OUT. The program loads at $1000 and needs the card's RAM at $2000-$7FFF (an 8K
C1P). There is no lobby on the C1P: Q at the table list puts CONFIG back as drive A
and restarts the ROM, whose D boots it.

## The rig

`rig.sh STEPS OUTDIR` plays a scenario in FujiNet Go OSI's headless runner
(`osi_headless` of ~/Workspace/fujinet-go-osi-desktop: the C1P, the card and the
in-process FujiNet) against a private Texas Hold'em server in a network namespace,
never the live server: a disk is refused unless it was built for
`http://127.0.0.1:8100/` (`make osic1p-rig`). The rig's disk lists the server's dev
tables, a table for every count of bots (7 bots, the first, seats eight).
`PREFS=N` is CONFIG's saved screen: 0 24x24, 1 48x12, 2 24x24 in color, 3 48x12 in
color. `scenarios/boot.inc` boots the disk from CONFIG; `shot @/NAME.ppm` in a
scenario writes OUTDIR/NAME.png.

    scenarios/title    the title and the name prompt
    scenarios/hand     a whole hand at the 8-seat table, a picture each street   (real speed: minutes)
    scenarios/screens  help, the in-game menu, leaving the table, quitting to the ROM
    scenarios/quit     quitting on to CONFIG

`boot.s` and `mkdisk.py` come from the card's `client/boot.s` and `tools/mk65d.py`.
