

#ifndef PROJET_HEADER_H
#define PROJET_HEADER_H
#include <allegro.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TAUPE_WIDTH 150
#define TAUPE_HEIGHT 150
#define SCREEN_W 640
#define SCREEN_H 480

#define TAUPE_INIT_X 100
#define TAUPE_INIT_Y 0
#define TAUPE_SPEED 0.01
#define TAUPE_WAIT_TIME 3000 // temps d'attente en unité de temps

typedef struct taupe
{
    int depx, depy; // déplacement en abscisse depx et ordonnée depy
    int x; // abscisse du point haut gauche
    int y; // ordonnée du point haut gauche
    int couleur;
    int visible;
    int joueur;
    int timer;
    int etat; // 0 = en train de descendre, 1 = en attente, 2 = en train de remonter
    int wait_timer; // compte à rebours pour l'attente
    float progress; // progrès du mouvement actuel, varie de 0 à M_PI
    int end_y;
} t_taupe;

typedef struct joueurTaupe
{
    int x, y; // position du marteau du joueur
    int visible;
    int score;
} t_joueurTaupe;

typedef struct joueurGlobal
{
    char nom[30];
    int ticket;

} t_joueurGlobal;




extern t_taupe taupes[10];
extern t_joueurTaupe joueursTaupes[2];
extern BITMAP* taupe_sprite;
extern BITMAP* taupe_frappee_sprite;
extern BITMAP* marteau_sprite;
extern BITMAP* background_sprite;
extern int joueur_actif;
extern int key_pressed;


// Prototypes des fonctions
void joueurs2(char joueur_1[30],char joueur_2[30]);
void key_callback();
int display_menu();
void add_score_taupe(int joueur);
void draw_game_taupe();
int game_over_taupe();
int end_game_taupe();
void init_game_taupe(int nb_joueurs, int nb_taupes);
void update_game_taupe();
void reset_game_taupe();
int main_Taupe(BITMAP *page);

#endif
