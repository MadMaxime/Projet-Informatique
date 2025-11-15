#include "header.h"
#include "allegro.h"

#include "canard.h"
t_joueurGlobal Joueur1;
t_joueurGlobal Joueur2;


// initialisation liées au menu
int character_x = 200;
int character_y = 200;
int character2_x = 300;
int character2_y = 300;
int speed = 3; // Vitesse de déplacement du personnage

int max_global_score;

//score globale
int score_globale_1=0,score_globale_2=0;


// intitalisation lié au jeu de taupe
int gagnant_taupe;

#define TAILLE_X 640
#define TAILLE_Y 480
#define T_X 800
#define T_Y 500
// les score des jeux
int score_jeu1_joueur1=0,score_jeu1_joueur2=0,score_jeu2_joueur1=0,score_jeu2_joueur2=0;



void init() {
    allegro_init();

    install_keyboard();
    install_mouse();// création d'une fenêtre
    install_timer();

    set_color_depth(desktop_color_depth());
    set_gfx_mode(GFX_AUTODETECT_WINDOWED, TAILLE_X, TAILLE_Y, 0, 0);
}

void deinit(BITMAP *character, BITMAP *map, BITMAP *collision_map, BITMAP *page) {
    destroy_bitmap(character);
    destroy_bitmap(map);
    destroy_bitmap(collision_map);
    destroy_bitmap(page);
}

int is_collision_left(int x, int y, BITMAP *collision_map, BITMAP *character) {
    if (getpixel(collision_map, x - speed, y) == makecol(0, 0, 0) ||
        getpixel(collision_map, x - speed, y + character->h) == makecol(0, 0, 0)) {
        return 1;
    }
    return 0;
}

int is_collision_right(int x, int y, BITMAP *collision_map, BITMAP *character) {
    if (getpixel(collision_map, x + character->w + speed, y) == makecol(0, 0, 0) ||
        getpixel(collision_map, x + character->w + speed, y + character->h) == makecol(0, 0, 0)) {
        return 1;
    }
    return 0;
}

int is_collision_up(int x, int y, BITMAP *collision_map, BITMAP *character) {
    if (getpixel(collision_map, x, y - speed) == makecol(0, 0, 0) ||
        getpixel(collision_map, x + character->w, y - speed) == makecol(0, 0, 0)) {
        return 1;
    }
    return 0;
}

int is_collision_down(int x, int y, BITMAP *collision_map, BITMAP *character) {
    if (getpixel(collision_map, x, y + character->h + speed) == makecol(0, 0, 0) ||
        getpixel(collision_map, x + character->w, y + character->h + speed) == makecol(0, 0, 0)) {
        return 1;
    }
    return 0;
}

void move_character(BITMAP *page, BITMAP *character, BITMAP *map, BITMAP *collision_map) {
    if (key[KEY_UP] && !is_collision_up(character_x, character_y, collision_map, character)) {
        character_y -= speed;
    }
    if (key[KEY_DOWN] && !is_collision_down(character_x, character_y, collision_map, character)) {
        character_y += speed;
    }
    if (key[KEY_LEFT] && !is_collision_left(character_x, character_y, collision_map, character)) {
        character_x -= speed;
    }
    if (key[KEY_RIGHT] && !is_collision_right(character_x, character_y, collision_map, character)) {
        character_x += speed;
    }

    // Show position on screen
    textprintf_ex(page, font, 10, 10, makecol(255, 255, 255), -1, "x: %d, y: %d", character_x, character_y);
}
void move_character2(BITMAP *page, BITMAP *character2, BITMAP *map, BITMAP *collision_map) {
    if (key[KEY_UP] && !is_collision_up(character2_x, character2_y, collision_map, character2)) {
        character2_y -= speed;
    }
    if (key[KEY_DOWN] && !is_collision_down(character2_x, character2_y, collision_map, character2)) {
        character2_y += speed;
    }
    if (key[KEY_LEFT] && !is_collision_left(character2_x, character2_y, collision_map, character2)) {
        character2_x -= speed;
    }
    if (key[KEY_RIGHT] && !is_collision_right(character2_x, character2_y, collision_map, character2)) {
        character2_x += speed;
    }

    // Show position on screen
    textprintf_ex(page, font, 10, 10, makecol(255, 255, 255), -1, "x: %d, y: %d", character2_x, character2_y);
}



void Statistiques(BITMAP *page )
{
    //allegro_init();
    BITMAP *statistique;

    set_gfx_mode(GFX_AUTODETECT_WINDOWED, TAILLE_X, TAILLE_Y, 0, 0);

    statistique = load_bitmap("../images/statistique.bmp", NULL);
    if (!statistique) {
        allegro_message("Error loading p1.bmp");
        exit(1);
    }
    clear_bitmap(page);

    draw_sprite(page, statistique, 0, 0);

    //clear_to_color(page, makecol(255, 255, 255));
    draw_sprite(screen, statistique, TAILLE_X, TAILLE_Y);

    textprintf_ex(page, font, 114, 45, makecol(255, 255, 255), -1, "%s",Joueur1.nom);
    textprintf_ex(page, font, 73, 92, makecol(255, 255, 255), -1, "Jeu de Canard : %d ", player1_score);
    textprintf_ex(page, font, 73, 122, makecol(255, 255, 255), -1, "Jeu de Taupes : %d ", joueursTaupes[0].score);
    textprintf_ex(page, font, 73, 152, makecol(255, 255, 255), -1, "score globale : %d ", joueursTaupes[0].score+player1_score);
    textprintf_ex(page, font, 73, 182, makecol(255, 255, 255), -1, "tcikets restant : %d ", Joueur1.ticket);

    textprintf_ex(page, font, 448, 45, makecol(255, 255, 255), -1, "%s",Joueur2.nom);
    textprintf_ex(page, font, 411, 92, makecol(255, 255, 255), -1, "Jeu de Canard : %d ", player2_score);
    textprintf_ex(page, font, 411, 122, makecol(255, 255, 255), -1, "Jeu de Taupes : %d ", joueursTaupes[1].score);
    textprintf_ex(page, font, 411, 152, makecol(255, 255, 255), -1, "score globale : %d ", joueursTaupes[1].score+player2_score);
    textprintf_ex(page, font, 411, 182, makecol(255, 255, 255), -1, "tcikets restant : %d ", Joueur2.ticket);


    //classement

    if (joueursTaupes[0].score+player1_score>=joueursTaupes[1].score+player2_score){
    textprintf_ex(page, font, 245, 341, makecol(255, 255, 255), -1, "1  |  %s ", Joueur1.nom);
    textprintf_ex(page, font, 245, 371, makecol(255, 255, 255), -1, "2  |  %s ", Joueur2.nom);}
    else{
        textprintf_ex(page, font, 245, 341, makecol(255, 255, 255), -1, "1  |  %s ", Joueur2.nom);
        textprintf_ex(page, font, 245, 371, makecol(255, 255, 255), -1, "2  |  %s ", Joueur1.nom);}




    // fichier text
    FILE *fichier = fopen("statistique.txt", "w");

    if (fichier != NULL)
    {
        fprintf(fichier, "\"Joueur 1\");\n");
        fprintf(fichier, "\"score de Jeu 1 : %d \"\n",player1_score);
        fprintf(fichier, "\"secore de Jeu 2 : %d \"\n",joueursTaupes[0].score);
        fprintf(fichier, " \"score globale : %d \"\n",joueursTaupes[0].score+player1_score);
        fprintf(fichier, "\"tciket restant : %d \"\n",Joueur1.ticket);

        fprintf(fichier, "\n");

        fprintf(fichier, "\"Joueur 2\");\n");
        fprintf(fichier, "\"score de Jeu 1 : %d \"\n",player2_score);
        fprintf(fichier, "\"secore de Jeu 2 : %d \"\n",joueursTaupes[1].score);
        fprintf(fichier, " \"score globale : %d \"\n",joueursTaupes[1].score+player2_score);
        fprintf(fichier, "\"tciket restant : %d \"\n",Joueur2.ticket);
        fclose(fichier);

    }
    else
    {
        printf("Erreur lors de l'ouverture du fichier.\n");
    }




    int messagePosX = TAILLE_X / 2;
    int messagePosY = TAILLE_Y - text_height(font) - 10;
    textout_centre_ex(page, font, "Appuyez sur Espace pour quitter", messagePosX, 470, makecol(255, 255, 255), -1);

    blit(page, screen, 0, 0, 0, 0, TAILLE_X, TAILLE_Y);

    //readkey();
    while (!key[KEY_SPACE]) {  // Quitte la boucle lorsque la touche "Espace" est enfoncée
        rest(1);
    }
    rest(1000);
    destroy_bitmap(statistique);


    //destroy_bitmap(page);

    //allegro_exit();
}

int gagner(int gagnant){
    if (gagnant ==0){
        Joueur1.ticket++;
        Joueur2.ticket--;
    }
    else {
        Joueur2.ticket++;
        Joueur1.ticket--;


    }

}


int main() {
    // Ouverture du mode graphique
    printf("Veuillez saisir une chaîne de caractères : ");
    scanf("%s", Joueur1.nom);
    printf("Veuillez saisir une chaîne de caractères : ");
    scanf("%s", Joueur2.nom);
    joueurs(Joueur1.nom,Joueur2.nom);
    joueurs2(Joueur1.nom,Joueur2.nom);



    init();




    // Initialisation des images
    BITMAP *character;

    BITMAP *character2;

    BITMAP *map;
    BITMAP *collision_map;
    BITMAP *page;


    // Chargement des images
    character2 = load_bitmap("../menu/spider1.bmp", NULL);
    if (!character2) {
        allegro_message("Error loading caracter3.bmp");
        exit(1);
    }

    character = load_bitmap("../menu/caracter3.bmp", NULL);
    map = load_bitmap("../menu/map.bmp", NULL);
    collision_map = load_bitmap("../menu/collision_map.bmp", NULL);
    page = create_bitmap(TAILLE_X, TAILLE_Y);


    bool TOUR=true;
    // Initialisation des tickets
    Joueur1.ticket = 5;
    Joueur2.ticket = 5;

    while (!key[KEY_ESC]) {

        clear_bitmap(page);

        // Affichage de la map et du personnage
        blit(map, page, 0, 0, 0, 0, map->w, map->h);
        draw_sprite(page, character, character_x, character_y);
        draw_sprite(page, character2, character2_x, character2_y);

        // Mouvement du personnage
        //move_character(page, character, map, collision_map);



        //
        rectfill(page, 5, 5, 170, 60, makecol(165, 42, 42));
        textprintf_ex(page, font, 10, 25, makecol(255, 255, 255), -1, "%s : %d Tickets",Joueur1.nom, Joueur1.ticket);
        textprintf_ex(page, font, 10, 45, makecol(255, 255, 255), -1, "%s : %d Tickets",Joueur2.nom, Joueur2.ticket);

        //TOUR DE CHOISI LE JEU


        // Afficher une bounding box rouge autour de 231 < x < 281 && 57 < y < 107
        //rect(page, 231, 57, 281, 107, makecol(255, 255, 255));
        //rectfill(page, 231, 57, 281, 107, makecol(165, 42, 42));
        textprintf_ex(page, font, 210, 115, makecol(0, 0, 0), -1, "Jeu de Taupes");

        //rect(page, 420, 312, 470, 362, makecol(255, 255, 255));
        //rectfill(page, 420, 312, 470, 362, makecol(165, 42, 42));
        textprintf_ex(page, font, 95, 275, makecol(0, 0, 0), -1, "Jeu de Canard");

        //rect(page, 10, 350, 70, 400, makecol(255, 255, 255));
        //rectfill(page, 155, 338, 205, 388, makecol(165, 42, 42));
        textprintf_ex(page, font, 70, 360, makecol(0, 0, 0), -1, "Statistiques");

        //rect(page, 252,420 , 302, 470, makecol(255, 255, 255));
        rectfill(page, 279, 450, 319, 480, makecol(165, 42, 42));
        textprintf_ex(page, font, 276, 435, makecol(255, 0, 0), -1, "Quitter");
        if (TOUR){
        rectfill(page, 235, 5, 480, 22, makecol(165, 42, 42));
        textprintf_ex(page, font, 245, 10, makecol(255, 255, 255), -1, "Tour de choix de jeu: %s ",Joueur1.nom);
        move_character(page, character, map, collision_map);}
        else {
            rectfill(page, 235, 5, 480, 22, makecol(165, 42, 42));
            textprintf_ex(page, font, 245, 10, makecol(255, 255, 255), -1, "Tour de choix de jeu: %s ",Joueur2.nom);
            move_character2(page, character2, map, collision_map);}


        // Vérifier la position du personnage pour lancer le jeu de taupe
        if (character_x >= 231 && character_x <= 281 && character_y >= 57 && character_y <= 107) {

            // Réinitialiser les positions du personnage
            character_x = 250;
            character_y = 200;
            if (Joueur1.ticket>=1 && Joueur2.ticket>=1){
            // Lancer le jeu de taupe
            gagnant_taupe = main_Taupe(page);
            gagner(gagnant_taupe);}
            TOUR =!TOUR;

            //reset_allegro();

        }
        if (character_x >= 85 && character_x <= 100 && character_y >= 220 && character_y <= 240) {

            // Réinitialiser les positions du personnage
           character_x = 250;
           character_y = 200;

            // Lancer le jeu de canarad
            if (Joueur1.ticket>=1 && Joueur2.ticket>=1){


            gagnant_taupe =canard(page);
            gagner(gagnant_taupe);}
            TOUR =!TOUR;


            //reset_allegro();

        }

        if (character_x >= 100 && character_x <= 130 && character_y >= 370 && character_y <= 400) {

            // Réinitialiser les positions du personnage
            character_x = 250;
            character_y = 200;

            Statistiques(page );


            //reset_allegro();

        }
        if (character_x >=280 && character_x <= 315 && character_y >= 450 && character_y <= 480) {

            // Réinitialiser les positions du personnage
            character_x = 250;
            character_y = 200;

            allegro_exit();

        }
        if (character2_x >=231 && character2_x <= 281 && character2_y >= 57 && character2_y <= 107) {

            // Réinitialiser les positions du personnage
            character2_x = 300;
            character2_y = 300;

            if (Joueur1.ticket>=1 && Joueur2.ticket>=1){
                // Lancer le jeu de taupe
                gagnant_taupe = main_Taupe(page);
                gagner(gagnant_taupe);}
                TOUR =!TOUR;

        }
        if (character2_x >= 85 && character2_x <= 100 && character2_y >= 220 && character2_y <= 240) {

            // Réinitialiser les positions du personnage
            character2_x = 300;
            character2_y = 300;

            // Lancer le jeu de taupe
            if (Joueur1.ticket>=1 && Joueur2.ticket>=1){


                gagnant_taupe =canard(page);
                gagner(gagnant_taupe);}
               TOUR =!TOUR;


            //reset_allegro();

        }

        if (character2_x >= 100 && character2_x <= 130 && character2_y >= 370 && character2_y <= 400) {

            // Réinitialiser les positions du personnage
            character2_x = 300;
            character2_y = 300;

            Statistiques(page );


            //reset_allegro();

        }
        if (character2_x >=280 && character2_x <= 315 && character2_y >= 450 && character2_y <= 480) {

            // Réinitialiser les positions du personnage
            character2_x = 300;
            character2_y = 300;

            allegro_exit();

        }

        blit(page, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);


        // Si un des joueurs n'a plus de tickets alors le jeu s'arrête en affichant le gagnant
        if (Joueur1.ticket == 0 || Joueur2.ticket == 0) {
            if (Joueur1.ticket == 0) {
                textprintf_ex(page, font, 10, 100, makecol(255, 0, 0), -1, "Le gagnant est %s", Joueur2.nom);
            } else {
                textprintf_ex(page, font, 10, 100, makecol(255, 0, 0), -1, "Le gagnant est %s", Joueur1.nom);
            }
            blit(page, screen, 0, 0, 0, 0, page->w, page->h);

            rest(5000);

            break;
        }


        rest(10); // Attendre un peu pour ralentir le jeu
    }

    deinit(character, map, collision_map, page);

    return 0;

} END_OF_MAIN();
