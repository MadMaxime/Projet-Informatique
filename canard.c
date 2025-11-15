#include <allegro.h>
//#include <allegro/codec.h>
#include <allegro/font.h>

//#include <allegro/allegro_ttf.h>

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>

// Constants
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define FPS 60
#define TIMER_TICKS (1000 / FPS)

// Global variables and data structures


//SAMPLE *capture_sound;
typedef struct {
    int x, y;
    int speed;
    bool is_caught;
    bool move_right;
} Duck;

BITMAP *background;
BITMAP *spider;
BITMAP *spiderman;
BITMAP *bucket_image;
BITMAP *win1;
BITMAP *win2;
BITMAP *tie;
BITMAP *page;

//install_sound(DIGI_AUTODETECT, MIDI_AUTODETECT, NULL);


Duck ducks[10];
int player1_score ;
int player2_score ;

bool player2_turn ;
bool player1_turn ;
char nom1[30],nom2[30];

int score = 0;
int Gangant;
int last_caught_duck_index = -1;
int dragged_duck_index = -1;
int caught_ducks_count = 0;
int remaining_time;
bool game_over;







FONT* font_large;

// ...

// Dans votre fonction d'initialisation

void joueurs(char joueur_1[30],char joueur_2[30]){
    strcpy(nom1,joueur_1);
    strcpy(nom2,joueur_2);
}




// Initialize Allegro and devices
void init_allegro() {
   // allegro_init();
    install_keyboard();
    install_mouse();
    install_timer();
    //install_sound(DIGI_AUTODETECT, MIDI_NONE,NULL);
    set_color_depth(32);
    set_gfx_mode(GFX_AUTODETECT_WINDOWED, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);

    //capture_sound = load_sample("../boing_spring.wav");
    srand(time(NULL));
}

// Load resources (images, sounds, etc.)
void load_resources() {

    win1 = load_bitmap("../images/p1.bmp", NULL);
    if (!win1) {
        allegro_message("Error loading p1.bmp");
        exit(1);
    }
    win2 = load_bitmap("../images/p2.bmp", NULL);
    if (!win2) {
        allegro_message("Error loading p2.bmp");
        exit(1);
    }
    tie = load_bitmap("../images/tie.bmp", NULL);
    if (!tie) {
        allegro_message("Error loading tie.bmp");
        exit(1);
    }
    background = load_bitmap("../images/newbackground.bmp", NULL);
    if (!background) {
        allegro_message("Error loading background.bmp");
        exit(1);
    }

    spider = load_bitmap("../images/spider_game.bmp", NULL);
    if (!spider) {
        allegro_message("Error loading duck.bmp");
        exit(1);
    }

    spiderman = load_bitmap("../images/noir2.bmp", NULL);
    if (!spiderman) {
        allegro_message("Error loading cursor.bmp");
        exit(1);
    }

    bucket_image = load_bitmap("../images/cube2.bmp", NULL);
    if (!bucket_image) {
        allegro_message("Error loading bucket.bmp");
        exit(1);
    }

}
// Fonctions du jeu
void create_duck(Duck *duck) {
    duck->x = rand() % (SCREEN_WIDTH - spider->w);
    duck->y = rand() % ((SCREEN_HEIGHT / 3) - spider->h);
    duck->is_caught = false;
    duck->speed = 1 + rand() % 3; // Set a random speed between 1 and 3
    duck->move_right = rand() % 2; // Set a random initial direction (true for right, false for left)
}

void draw_duck(BITMAP *page, Duck *duck) {
    if (!duck->is_caught) {
        draw_sprite(page, spider, duck->x, duck->y);
    }
}

void catch_duck(Duck *duck, int x, int y, int index) {
    if (!duck->is_caught &&
        x >= duck->x && x <= duck->x + spider->w &&
        y >= duck->y && y <= duck->y + spider->h) {
        duck->is_caught = true;
        dragged_duck_index = index;  // Start dragging the duck
        create_duck(duck);
        printf("Duck %d caught at position (%d, %d)\n", index, duck->x, duck->y);
    }
}

// Increase score in the release_duck function
void release_duck(Duck *duck, int x, int y, int index) {
    if (dragged_duck_index == index) {
        // Check if the duck was dropped in the bucket
        int bucket_x = 20;
        int bucket_y = SCREEN_HEIGHT - 200;

        if (x >= bucket_x && x <= bucket_x + bucket_image->w &&
            y >= bucket_y && y <= bucket_y + bucket_image->h) {
            if (!player2_turn) {
                player1_score++;
                score++;  // Increase score for player 1 only when the duck is dropped in the bucket
                //play_sample(capture_sound, 255, 128, 1000, false);
            } else {
                player2_score++;
                score++; // Increase score for player 2 only when the duck is dropped in the bucket
                //play_sample(capture_sound, 255, 128, 1000, false);
            }
            last_caught_duck_index = index;
        } else {
            duck->is_caught = false;  // If the duck is not dropped in the bucket, it escapes
        }
        dragged_duck_index = -1;  // Stop dragging the duck
    }
}
// reurn le score


void draw_game(BITMAP *page) {
    draw_sprite(page, background, 0, 0);

    for (int i = 0; i < 10; i++) {
        draw_duck(page, &ducks[i]);
    }

    // Draw bucket
    int bucket_x = 20;
    int bucket_y = SCREEN_HEIGHT - 200;
    draw_sprite(page, bucket_image, bucket_x, bucket_y);

    // Draw the last caught duck in the bucket
    if (last_caught_duck_index != -1) {
        int duck_in_bucket_x = bucket_x + (bucket_image->w - spider->w) / 2;
        int duck_in_bucket_y = bucket_y + (bucket_image->h - spider->h) / 2;
        draw_sprite(page, spider, duck_in_bucket_x, duck_in_bucket_y);
    }

    draw_sprite(page, spiderman, mouse_x, mouse_y-spiderman->h);

    rectfill(page, 5, 5, 170, 65, makecol(165, 42, 42));
    textprintf_ex(page, font, 10, 10, makecol(255, 255, 255), -1, "%s  | Score: %d",nom1, player1_score);
    textprintf_ex(page, font, 10, 30, makecol(255, 255, 255), -1, "%s  | Score: %d",nom2, player2_score);
    textprintf_ex(page, font, 10, 50, makecol(255, 255, 255), -1, "Temps : %d", remaining_time / FPS);


    int bucket_score_x = 120;
    int bucket_score_y = SCREEN_HEIGHT - 110;

    if (!player2_turn) {
        textprintf_ex(page, font, bucket_score_x, bucket_score_y, makecol(255, 255, 255), -1, "%d", player1_score);
        rectfill(page, 235, 5, 400, 22, makecol(165, 42, 42));
        textprintf_ex(page, font, 245, 10, makecol(255, 255, 255), -1, "Tour de : %s ",nom1);
    } else {
        textprintf_ex(page, font, bucket_score_x, bucket_score_y, makecol(255, 255, 255), -1, "%d", player2_score);
        rectfill(page, 235, 5, 400, 22, makecol(165, 42, 42));
        textprintf_ex(page, font, 245, 10, makecol(255, 255, 255), -1, "Tour de : %s ",nom2);
    }

    if (game_over) {
        int x1 = (SCREEN_W - win1->w) / 2;
        int y1 = (SCREEN_H - win1->h) / 2;

        int x2 = (SCREEN_W - win2->w) / 2;
        int y2 = (SCREEN_H - win2->h) / 2;

        int xt = (SCREEN_W - tie->w) / 2;
        int yt = (SCREEN_H - tie->h) / 2;


        if (player1_score > player2_score) {
            draw_sprite(screen, win1, x1, y1);
            // textout_centre_ex(screen, font, "Player 1 wins!", SCREEN_W / 2, SCREEN_H / 2, makecol(255, 255, 255), -1);
        } else if (player2_score > player1_score) {
           draw_sprite(screen, win2, x2, y2);
            //textout_centre_ex(screen, font, "Player 2 wins!", SCREEN_W / 2, SCREEN_H / 2, makecol(255, 255, 255), -1);
       } else {
           draw_sprite(screen, tie, xt, yt);
            //textout_centre_ex(screen, font, "It's a tie!", SCREEN_W / 2, SCREEN_H / 2, makecol(255, 255, 255), -1);
       }
        sleep(5);
        textout_centre_ex(page, font, "Game Over", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, makecol(255, 0, 0), -1);
    }
}

void update_game() {
    if (mouse_b & 1) { // Check if the left mouse button is clicked
        if (dragged_duck_index == -1) {
            for (int i = 0; i < 10; i++) {

                if (!ducks[i].is_caught) {

                    catch_duck(&ducks[i], mouse_x, mouse_y, i);
                }
            }
        } else {
            // If a duck is being dragged, move it with the cursor
            ducks[dragged_duck_index].x = mouse_x - spider->w / 2;
            ducks[dragged_duck_index].y = mouse_y - spider->h / 2;
        }
    } else if (dragged_duck_index != -1) {
        // If the mouse button is released, stop dragging the duck

        release_duck(&ducks[dragged_duck_index], mouse_x, mouse_y, dragged_duck_index);
    }

    for (int i = 0; i < 10; i++) {
        if (!ducks[i].is_caught) {
            // Always move the duck to the right
            ducks[i].x += ducks[i].speed;

            // If the duck hits the right boundary, move it back to the left boundary
            if (ducks[i].x > SCREEN_WIDTH - spider->w) {
                ducks[i].x = 0;
            }
        }
    }

    if (remaining_time > 0) {
        remaining_time--;
    } else {
        game_over = true;

    }
}

volatile int timer_counter;
void timer_callback();
void reset_game()
{
    // Réinitialiser les variables du jeu
    for (int i = 0; i < 10; i++) {
        ducks[i].x = rand() % (SCREEN_WIDTH - 32);
        ducks[i].y = rand() % (SCREEN_HEIGHT - 32);
        ducks[i].speed = 2;
        ducks[i].is_caught = false;
        ducks[i].move_right = true;
    }



    last_caught_duck_index = -1;
    dragged_duck_index = -1;
    caught_ducks_count = 0;
    remaining_time = FPS*20;
    game_over = false;
    player2_turn = false;
    player2_turn = false;
    score = 0;
}



void game_loop(BITMAP *page) {
    clear_bitmap(page);
    page = create_bitmap(SCREEN_WIDTH, SCREEN_HEIGHT);
    LOCK_VARIABLE(timer_counter);
    LOCK_FUNCTION(timer_callback);
    install_int_ex(timer_callback, MSEC_TO_TIMER(TIMER_TICKS));

    // Initialize the game
    //for (int i = 0; i < 10; i++) {
      //  create_duck(&ducks[i]);
    //}







    while (!key[KEY_ESC] && !game_over) {
        while (timer_counter > 0) {
            // Switch to player 2 after 30 seconds
            if (remaining_time <= FPS * 10 && !player2_turn) {
                player2_turn = true;
                score = 0; // Reset the score displayed on the bucket when player 2 starts playing
            }
            else {
                player1_turn = true;
                score = 0; // Reset the score displayed on the bucket when player 2 starts playing

            }
            update_game();
            timer_counter--;
        }

        draw_game(page );
        blit(page, screen, 0, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    }

    //destroy_bitmap(page);
}


// Terminer et libérer les ressources
void clean_up() {
    destroy_bitmap(background);
    destroy_bitmap(spider);
    destroy_bitmap(spiderman);
    destroy_bitmap(bucket_image);
    destroy_bitmap(win1);
    destroy_bitmap(win2);
    destroy_bitmap(tie);

    //destroy_sample(capture_sound);

}

int Gagner() {
    if (player1_score > player2_score) {
        return 0; // Joueur 1 gagne
    } else if (player2_score > player1_score) {
        return 1; // Joueur 2 gagne
    }
}


int canard(BITMAP *page ) {


    reset_game();
    init_allegro();
    load_resources();

    game_loop(page );


    clean_up();
    clear_bitmap(page);

    return 0;
}


// Fonction de rappel du timer
volatile int timer_counter = 0;

void timer_callback() {
    timer_counter++;
}
END_OF_FUNCTION(timer_callback)