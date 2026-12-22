# conways game of life in c

## steps

- basic ncurses template first
- cbreak, noecho
- a cell is 2 COLS wide, so it looks square
- CELL(x,y) tuens a col and a row into 1 index
- rand() % 4 is 0,1,2,3. 1 in 4 is 0: alive
- erase clear screen, refresh, q quit
- a space drawn with A_REVERSE if a solid block
- 2 spaces for each cell, becuase a cell is 2 cols
- dx and dy go from -1 to 1: a 3X2 square of cells
- continue skips the cell in the middle
- +width, %width: off the elft comes in on the right
- if we changes cells in place, the counts would go wrong.
- so we read from the cells and write to next
- exactly 3 neighbours: alive. Alive with 2: stays alive.
- then memcpy copies over cells
- generation goes up by one every step
- %-5d: a number in 5 palces, pushed to the left
- now we keep the key ina  var, so we can look at it
- the first key: r fills the board at random again
- running is 1 or 0, and ! flips it
- we only call step when its running is 1
- starts int he middle of the board
- we draw it last, so  its on the top of the cells
- keypad turns the arow keys into KEY_LEFT etc
- the && part keeps it on the board
- x flips one cell: ! makes 1 into 0, o into 1
- c clears: memset fills the whole grid with 0
- running ? a:b picks a while it runs, else b
- init_pair , -1 keeps the terminals own background
- srand picks wjere the random numbers start
- time is differnt on every run


