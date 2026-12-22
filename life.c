#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum { ALIVE = 1 };

int width, height;           // board size in cells
unsigned char *cells, *next; // width * height: 1 is alige, 0 is dead
int cur_x, cur_y;            // cursor
int running = 1;
int generation;

#define CELL(x, y) cells[(y) * width + (x)]

int neighbours(int x, int y) {
  int count = 0;
  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {
      if (dx == 0 && dy == 0)
        continue;
      int nx = (x + dx + width) % width;
      int ny = (y + dy + height) % height;
      count += CELL(nx, ny);
    }
  }
  return count;
}

void step(void) {
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int n = neighbours(x, y);
      next[y * width + x] = n == 3 || (CELL(x, y) && n == 2);
    }
  }
  memcpy(cells, next, width * height);
  generation++;
}

void randomize(void) {
  for (int i = 0; i < width * height; i++)
    cells[i] = rand() % 4 == 0;
}

void handle_key(int key) {
  if (key == KEY_LEFT && cur_x > 0)
    cur_x--;
  if (key == KEY_RIGHT && cur_x < width - 1)
    cur_x++;
  if (key == KEY_UP && cur_y > 0)
    cur_y--;
  if (key == KEY_DOWN && cur_y < height - 1)
    cur_y++;
  if (key == ' ')
    running = !running;
  if (key == 'x')
    CELL(cur_x, cur_y) = !CELL(cur_x, cur_y);
  if (key == 'r')
    randomize();
  if (key == 'c')
    memset(cells, 0, width * height);
}

void draw(void) {
  erase();
  attron(A_REVERSE | COLOR_PAIR(ALIVE));
  for (int y = 0; y < height; y++)
    for (int x = 0; x < width; x++)
      if (CELL(x, y))
        mvaddstr(y + 1, 2 * x, "  ");
  attroff(A_REVERSE | COLOR_PAIR(ALIVE));
  mvaddstr(cur_y + 1, 2 * cur_x, "[]");
  mvprintw(0, 0, "gen %-5d space: %s  x: flip  r: random  c: clear  q: quit",
           generation, running ? "pause" : "run  ");
  refresh();
}

int main(void) {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);
  timeout(60);
  start_color();
  use_default_colors();
  init_pair(ALIVE, COLOR_GREEN, -1);
  srand(time(NULL));
  width = COLS / 2;
  height = LINES - 1;
  cells = calloc(width * height, 1);
  next = calloc(width * height, 1);
  cur_x = width / 2;
  cur_y = height / 2;
  randomize();
  int key;
  while ((key = getch()) != 'q') {
    handle_key(key);
    if (running)
      step();
    draw();
  }
  endwin();
  free(cells);
  free(next);
  return 0;
}
