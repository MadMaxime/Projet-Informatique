
#include "header.h"
#include <time.h>
#include <unistd.h>

#define SCREEN_W 640
#define SCREEN_H 480

t_taupe taupes[10];
t_joueurTaupe joueursTaupes[2];
BITMAP* taupe_sprite;
BITMAP* taupe_frappee_sprite;
BITMAP* marteau_sprite;
BITMAP* background_sprite;
BITMAP* page1;
BITMAP *win_1;
BITMAP *win_2;
BITMAP *tieT;

int joueur_actif = 0;
int key_pressed = 0;
int nb_joueurs = 2;
int nb_taupes = 3;
int mouse_released = 0;
int temps_joueur;
char nom_1[30],nom_2[30];


void joueurs2(char joueur_1[30],char joueur_2[30]){
    strcpy(nom_1,joueur_1);
    strcpy(nom_2,joueur_2);
}

int detecte_clic_taupe(int mx, int my, t_taupe *taupe)
{
    // Vérifie si les coordonnées de la souris se trouvent dans la zone de la taupe
    return (mx >= taupe->x && mx <= taupe->x + TAUPE_WIDTH &&
            my >= taupe->y && my <= taupe->y + TAUPE_HEIGHT);
}

void init_game_taupe(int nb_joueurs, int nb_taupes)
{
    // initialise les taupes
    for (int i = 0; i < nb_taupes; i++)
    {
        taupes[i].x = TAUPE_WIDTH + rand() % (SCREEN_W - 2 * TAUPE_WIDTH);
        taupes[i].y = TAUPE_INIT_Y; // Les taupes commencent toutes au même y

        taupes[i].end_y = rand() % (SCREEN_H - TAUPE_HEIGHT); // Initialise la position y de fin de la taupe à une valeur aléatoire
        taupes[i].depx = 0;
        taupes[i].depy = 1;
        taupes[i].visible = 1;
        taupes[i].etat = 0;
        taupes[i].wait_timer = TAUPE_WAIT_TIME;
        taupes[i].joueur = -1;
        taupes[i].progress = ((float)rand()/(float)(RAND_MAX)) * M_PI; // Initialise la progression de la taupe à une valeur aléatoire
        taupes[i].timer = rand() % (3000 - 2000 + 1) + 2000; // une valeur aléatoire entre 0 et 99
    }
    temps_joueur = 10 * 1000;
}


void update_game_taupe()
{
    if (!(mouse_b & 1))
    {
        mouse_released = 1;
    }

    for (int i = 0; i < nb_taupes; i++)
    {
        if (taupes[i].visible)
        {
            if (taupes[i].etat == 0) // en train de descendre
            {

                taupes[i].y = TAUPE_INIT_Y + ((taupes[i].end_y - TAUPE_INIT_Y) * (1.0f - cos(taupes[i].progress)));
                taupes[i].progress += TAUPE_SPEED;
                if (taupes[i].progress >= M_PI)
                {
                    taupes[i].etat = 1;
                    taupes[i].progress = 0.0f; // réinitialiser le progrès pour la prochaine fois
                }
            }
            else if (taupes[i].etat == 1) // en attente
            {
                taupes[i].wait_timer--;
                if (taupes[i].wait_timer <= 0)
                {
                    taupes[i].etat = 2;
                    taupes[i].wait_timer = TAUPE_WAIT_TIME; // réinitialiser le timer d'attente pour la prochaine fois
                }
            }
            else if (taupes[i].etat == 2) // en train de remonter
            {
                taupes[i].y = taupes[i].end_y + ((TAUPE_INIT_Y - taupes[i].end_y) * (1.0f - cos(taupes[i].progress)));

                taupes[i].progress += TAUPE_SPEED;
                if (taupes[i].progress >= M_PI)
                {
                    taupes[i].visible = 0;
                    taupes[i].etat = 0; // réinitialiser l'état pour la prochaine fois
                    taupes[i].progress = 0.0f; // réinitialiser le progrès pour la prochaine fois

                    // Ajoutez cette ligne pour modifier la position finale en y après chaque remontée
                    taupes[i].end_y = rand() % (SCREEN_H - TAUPE_HEIGHT);
                    nb_taupes = rand() % 3 + 1;
                }
            }
        }
        else
        {
            taupes[i].timer--;

            if (taupes[i].timer <= 0)
            {
                taupes[i].visible = 1;

                taupes[i].timer = rand() % 2000 + 60; // une valeur aléatoire entre 60 et 179

                // Mettre à jour les coordonnées x et y de la taupe à des positions aléatoires


                taupes[i].x = TAUPE_WIDTH + rand() % (SCREEN_W - 2 * TAUPE_WIDTH);

                taupes[i].y = TAUPE_HEIGHT + rand() % (SCREEN_H - TAUPE_HEIGHT); // Choisir une hauteur aléatoire pour la taupe
            }
        }
    }
    for (int i = 0; i < nb_taupes; i++)
    {
        if (taupes[i].visible)
        {
            if (mouse_b & 1 && mouse_released && detecte_clic_taupe(mouse_x, mouse_y, &taupes[i]))
            {
                taupes[i].visible = 0;
                taupes[i].joueur = joueur_actif;
                add_score_taupe(joueur_actif);
                mouse_released = 0;
            }
        }
    }

}





void reset_game_taupe()
{
    int i;
    // remet les scores à zéro
    for (i = 0; i < nb_joueurs; i++)
    {
        joueursTaupes[i].score = 0;
    }

    // replacer les taupes à une position et vitesse aléatoire
    for (i = 0; i < nb_taupes; i++)
    {

        taupes[i].x = rand() % (SCREEN_W - TAUPE_WIDTH);

        taupes[i].y = rand() % (SCREEN_H - TAUPE_HEIGHT);

        taupes[i].depx = fmod(rand(), (2 * TAUPE_SPEED)) - TAUPE_SPEED;

        taupes[i].depy = fmod(rand(), (2 * TAUPE_SPEED)) - TAUPE_SPEED;

        taupes[i].visible = 1;
        taupes[i].joueur = -1;
    }
};


void add_score_taupe(int joueur)
{
    // Ajoute un point au score du joueur
    joueursTaupes[joueur].score++;

}

void draw_game_taupe(BITMAP *page1)
{
    // Dessinez les éléments du jeu (taupes, marteau, scores, etc.) sur le double buffer
    clear_bitmap(page1);
    blit(background_sprite, page1, 0, 0, 0, 0, SCREEN_W, SCREEN_H);

    // Dessinez les taupes
    for (int i = 0; i < nb_taupes; i++)
    {

        if (taupes[i].visible)
        {
            draw_sprite(page1, taupe_sprite, taupes[i].x, taupes[i].y);
        }
        rectfill(page1, 5, 5, 150, 65, makecol(165, 42, 42));

        textprintf_ex(page1, font, 10, 50, makecol(255, 255, 255), -1, "Temps restant: %d", temps_joueur / 1000);


    }

    // Dessinez le marteau
    draw_sprite(page1, marteau_sprite, mouse_x, mouse_y);

    // Affichez les scores des 2 joueurs
    //for (int i = 0; i < nb_joueurs; i++)

    textprintf_ex(page1, font, 10, 10 + 0 * 20, makecol(255, 255, 255), -1, "%s score: %d", nom_1,joueursTaupes[0].score);
    textprintf_ex(page1, font, 10, 10 + 1 * 20, makecol(255, 255, 255), -1, "%s score: %d", nom_2,joueursTaupes[1].score);
    if (joueur_actif==0){
        rectfill(page1, 235, 5, 400, 22, makecol(165, 42, 42));
        textprintf_ex(page1, font, 245, 10, makecol(255, 255, 255), -1, "Tour de : %s ",nom_1);
    }
    else if(joueur_actif==1){
        rectfill(page1, 235, 5, 400, 22, makecol(165, 42, 42));
        textprintf_ex(page1, font, 245, 10, makecol(255, 255, 255), -1, "Tour de : %s ",nom_2);
    }



    // Affichez le contenu du double buffer à l'écran
    blit(page1, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
}


int game_over_taupe()
{
    return joueur_actif == 0;
}

int end_game_taupe()
{
    int gagnant = 0;
    int score_max = 0;

    win_1 = load_bitmap("../images/p1.bmp", NULL);
    if (!win_1) {
        allegro_message("Error loading p1.bmp");
        exit(1);
    }
    win_2 = load_bitmap("../images/p2.bmp", NULL);
    if (!win_2) {
        allegro_message("Error loading p2.bmp");
        exit(1);
    }
    tieT = load_bitmap("../images/tie.bmp", NULL);
    if (!tieT) {
        allegro_message("Error loading tie.bmp");
        exit(1);}


        int x1 = (SCREEN_W - win_1->w) / 2;
        int y1 = (SCREEN_H - win_1->h) / 2;

        int x2 = (SCREEN_W - win_2->w) / 2;
        int y2 = (SCREEN_H - win_2->h) / 2;

        int xt = (SCREEN_W - tieT->w) / 2;
        int yt = (SCREEN_H - tieT->h) / 2;


        if (joueursTaupes[0].score > joueursTaupes[1].score) {
            draw_sprite(screen, win_1, x1, y1);
            // textout_centre_ex(screen, font, "Player 1 wins!", SCREEN_W / 2, SCREEN_H / 2, makecol(255, 255, 255), -1);
        } else if (joueursTaupes[1].score > joueursTaupes[0].score) {
            draw_sprite(screen, win_2, x2, y2);
            //textout_centre_ex(screen, font, "Player 2 wins!", SCREEN_W / 2, SCREEN_H / 2, makecol(255, 255, 255), -1);
        } else {
            draw_sprite(screen, tieT, xt, yt);
            //textout_centre_ex(screen, font, "It's a tie!", SCREEN_W / 2, SCREEN_H / 2, makecol(255, 255, 255), -1);
        }
        sleep(5);

    // Affichez un message indiquant la fin de la partie et le gagnant
    textprintf_ex(screen, font, 10, 90, makecol(255, 255, 255), -1, "Fin de la partie ! Le joueur %d a gagne avec %d points.", gagnant + 1, score_max);

    // Attendez que l'utilisateur appuie sur une touche pour quitter
    while (!keypressed())
    {
        rest(10);
    }
    return gagnant;
}


int main_Taupe(BITMAP *page1)
{
    int gagnant = 100000;
    srand(time(NULL));

    // chargement des sprites
    taupe_sprite = load_bitmap("../images/spiderman-2.bmp", NULL);

    if (!taupe_sprite) {
        allegro_message("Erreur: Impossible de charger le sprite taupe");
        return 1;
    }

    taupe_frappee_sprite = load_bitmap("../images/peter-a-mal.bmp", NULL);
    if (!taupe_frappee_sprite) {
        allegro_message("Erreur: Impossible de charger le sprite taupe frappée");
        return 1;
    }

    marteau_sprite = load_bitmap("../images/marteau-2.bmp", NULL);
    if (!marteau_sprite) {
        allegro_message("Erreur: Impossible de charger le sprite marteau");
        return 1;
    }

    background_sprite = load_bitmap("../images/zeubi.bmp", NULL);
    if (!background_sprite) {
        allegro_message("Erreur: Impossible de charger le sprite marteau");
        return 1;
    }

    // Afficher le menu et permettre à l'utilisateur de choisir le nombre de joueurs

    // boucle principale du jeu
    init_game_taupe(nb_joueurs, nb_taupes);


    if (!page1) {
        allegro_message("Erreur: Impossible de créer le double buffer");
        return 1;
    }

    int temps_precedent = clock();

    while (!key[KEY_ESC])
    {
        int temps_actuel = clock();
        int delta_temps = (temps_actuel - temps_precedent) * 1000 / CLOCKS_PER_SEC;
        temps_precedent = temps_actuel;

        update_game_taupe();
        draw_game_taupe(page1);

        temps_joueur -= delta_temps;

        if (temps_joueur <= 0)
        {
            joueur_actif = (joueur_actif + 1) % nb_joueurs;
            temps_joueur = 10 * 1000;

            if (joueur_actif == 0) // Tous les joueurs ont terminé leur tour
            {
                if (game_over_taupe())
                {
                    gagnant = end_game_taupe();
                    break;
                }
            }
        }
    }

    // Libérez les ressources (sprites, etc.) ici
    destroy_bitmap(taupe_sprite);
    destroy_bitmap(taupe_frappee_sprite);
    destroy_bitmap(marteau_sprite);
    destroy_bitmap(background_sprite);

    return gagnant;
}