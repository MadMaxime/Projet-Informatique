

#ifndef PROJET_CANARD_H
#define PROJET_CANARD_H

#endif //PROJET_CANARD_H
#ifndef HEADER_FILE_H
#define HEADER_FILE_H

#include <allegro.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FPS 60
#define TIMER_TICKS (1000 / FPS)

typedef struct {
    int x, y;
    int speed;
    bool is_caught;
    bool move_right;
} Duck;

extern BITMAP *background;
extern BITMAP *spider;
extern BITMAP *spiderman;
extern BITMAP *bucket_image;
extern BITMAP *win1;
extern BITMAP *win2;
extern BITMAP *tie;

extern Duck ducks[10];
extern int player1_score;
extern int player2_score;
extern bool player2_turn;
extern bool player1_turn;
extern int score;
extern int Gagnant;
extern int last_caught_duck_index;
extern int dragged_duck_index;
extern int caught_ducks_count;
extern int remaining_time;
extern bool game_over;

extern FONT* font_large;

void init_allegro();
void load_resources();
void create_duck(Duck *duck);
void draw_duck(BITMAP *buffer, Duck *duck);
void catch_duck(Duck *duck, int x, int y, int index);
void release_duck(Duck *duck, int x, int y, int index);
void joueurs(char joueur_1[30],char joueur_2[30]);
void draw_game(BITMAP *buffer);
void update_game();
void timer_callback();
void game_loop(BITMAP *page );
void clean_up();
int Gagner();
int  getscores(int sc_jouer1,int sc_jouer2);
int gagne();
int canard(BITMAP *page  );

#endif /* HEADER_FILE_H */
