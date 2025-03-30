// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "game_sdl.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

/* **************************************************************** */

#define BACKGROUND "res/background.png"
#define PATH_ENDPOINT "res/endpoint.png"
#define PATH_SEGMENT "res/segment.png"
#define PATH_CORNER "res/corner.png"
#define PATH_TEE "res/tee.png"
#define PATH_CROSS "res/cross.png"
#define PATH_FONT "res/gameplay.ttf"

struct Env_t {
  SDL_Texture *background;
  SDL_Texture *EMPTY;
  SDL_Texture *ENDPOINT;
  SDL_Texture *SEGMENT;
  SDL_Texture *CORNER;
  SDL_Texture *TEE;
  SDL_Texture *CROSS;
  TTF_Font *font1;
  TTF_Font *font2;
  game game;  // Instance du jeu
  game to_restart;
  int win_w, win_h;       // Dimensions de la fenêtre
  int cell_w, cell_h;     // Dimensions d'une cellule
  int grid_x, grid_y;     // position d'origine de la grille (en pixels)
  bool show_no_solution;  // true si la dernière résolution a échoué
  int save_btn_x;
  int save_btn_y;
  int save_btn_r;
  bool show_save_msg;
  Uint32 save_message_start_time;
  int selected_x;
  int selected_y;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));
  if (!env) ERROR("Erreur allocation mémoire pour Env");

  // Charger la grille du jeu
  if (argc > 1) {
    env->game = game_load(argv[1]);
  } else {
    env->game = game_default();
  }
  env->to_restart = game_copy(env->game);
  env->show_no_solution = false;
  env->show_save_msg = false;
  env->save_message_start_time = SDL_GetTicks();  // en millisecondes
  env->selected_x = 0;
  env->selected_y = 0;

  // Dimensions fenêtre
  SDL_GetWindowSize(win, &env->win_w, &env->win_h);

  int cols = game_nb_cols(env->game);
  int rows = game_nb_rows(env->game);

  // Taille de chaque cellule
  env->cell_w = env->win_w / cols;
  env->cell_h = env->win_h / rows;

  // Calcul de la taille de la grille affichée
  int grid_width = env->cell_w * cols;
  int grid_height = env->cell_h * rows;

  // Centrage de la grille
  env->grid_x = (env->win_w - grid_width) / 2;
  env->grid_y = (env->win_h - grid_height) / 2;

  // Chargement des textures
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  env->ENDPOINT = IMG_LoadTexture(ren, PATH_ENDPOINT);
  env->SEGMENT = IMG_LoadTexture(ren, PATH_SEGMENT);
  env->CORNER = IMG_LoadTexture(ren, PATH_CORNER);
  env->TEE = IMG_LoadTexture(ren, PATH_TEE);
  env->CROSS = IMG_LoadTexture(ren, PATH_CROSS);
  env->font1 = TTF_OpenFont(PATH_FONT, 10);
  env->font2 = TTF_OpenFont(PATH_FONT, 30);

  if (!env->ENDPOINT)
    fprintf(stderr, "Erreur chargement ENDPOINT: %s\n", SDL_GetError());
  if (!env->SEGMENT)
    fprintf(stderr, "Erreur chargement SEGMENT: %s\n", SDL_GetError());
  if (!env->CORNER)
    fprintf(stderr, "Erreur chargement CORNER: %s\n", SDL_GetError());
  if (!env->TEE) fprintf(stderr, "Erreur chargement TEE: %s\n", SDL_GetError());
  if (!env->CROSS)
    fprintf(stderr, "Erreur chargement CROSS: %s\n", SDL_GetError());

  if (!env->font1)
    fprintf(stderr, "Erreur chargement de la police: %s\n", TTF_GetError());
  if (!env->font2)
    fprintf(stderr, "Erreur chargement de la grande police: %s\n",
            TTF_GetError());

  if (!env->ENDPOINT || !env->SEGMENT || !env->CORNER || !env->TEE ||
      !env->CROSS) {
    ERROR("Erreur chargement des textures SDL");
  }
  if (!env->font1 || !env->font2) {
    ERROR("Erreur chargement des polices");
  }

  return env;
}

/* **************************************************************** */

SDL_Texture *get_texture_from_shape(Env *env, shape s) {
  switch (s) {
    case ENDPOINT:
      return env->ENDPOINT;
    case SEGMENT:
      return env->SEGMENT;
    case CORNER:
      return env->CORNER;
    case TEE:
      return env->TEE;
    case CROSS:
      return env->CROSS;
    default:
      return NULL;
  }
}

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  // Obtenir dimensions actuelles de la fenêtre
  SDL_GetWindowSize(win, &env->win_w, &env->win_h);

  // Mettre à jour les polices en fonction de la hauteur de la fenêtre
  int newSize1 = env->win_h / 45;  // pour les boutons
  int newSize2 = env->win_h / 15;  // pour les messages importants
  if (env->font1) TTF_CloseFont(env->font1);
  if (env->font2) TTF_CloseFont(env->font2);
  env->font1 = TTF_OpenFont(PATH_FONT, newSize1);
  env->font2 = TTF_OpenFont(PATH_FONT, newSize2);
  if (!env->font1 || !env->font2) {
    fprintf(stderr, "Erreur rechargement des polices: %s\n", TTF_GetError());
  }

  // On définit que la zone de la grille occupe 2/3 de la hauteur totale
  int grid_area = (4 * env->win_h) / 5;

  int cols = game_nb_cols(env->game);
  int rows = game_nb_rows(env->game);

  // Taille max possible pour une cellule, en gardant la grille entière visible
  int max_cell_w = env->win_w / cols;
  int max_cell_h = grid_area / rows;

  // On choisit la taille carrée la plus petite pour éviter le débordement
  int cell_size = (max_cell_w < max_cell_h) ? max_cell_w : max_cell_h;

  env->cell_w = cell_size;
  env->cell_h = cell_size;

  // Taille réelle de la grille
  int grid_width = env->cell_w * cols;
  int grid_height = env->cell_h * rows;

  // Calcul du centrage
  env->grid_x = (env->win_w - grid_width) / 2;
  env->grid_y = (grid_area - grid_height) / 2;

  (void)win;  // On ignore win si on ne l'utilise pas directement

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  // fond noir
  SDL_RenderClear(ren);

  // Affichage du fond
  if (env->background) {
    SDL_RenderCopy(ren, env->background, NULL, NULL);
  }

  // Affichage des pièces
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      shape s = game_get_piece_shape(env->game, i, j);

      if (s == EMPTY) continue;

      SDL_Texture *tex = get_texture_from_shape(env, s);

      SDL_Rect dst = {env->grid_x + j * env->cell_w,
                      env->grid_y + i * env->cell_h, env->cell_w, env->cell_h};

      // Récupérer l'orientation
      direction orient = game_get_piece_orientation(env->game, i, j);
      float angle = 0;
      switch (orient) {
        case NORTH:
          angle = 0;
          break;
        case EAST:
          angle = 90;
          break;
        case SOUTH:
          angle = 180;
          break;
        case WEST:
          angle = 270;
          break;
        default:
          angle = 0;
          break;
      }
      if (tex)
        SDL_RenderCopyEx(ren, tex, NULL, &dst, angle, NULL, SDL_FLIP_NONE);
    }
  }

  // Quadrillage
  SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);  // gris clair
  int thickness = 6;                                // Épaisseur désirée

  for (int x = 0; x <= cols; ++x) {
    int x_pos = env->grid_x + x * env->cell_w;
    SDL_Rect line = {x_pos - thickness / 2, env->grid_y, thickness,
                     rows * env->cell_h};
    SDL_RenderFillRect(ren, &line);
  }

  for (int y = 0; y <= rows; ++y) {
    int y_pos = env->grid_y + y * env->cell_h;
    SDL_Rect line = {env->grid_x, y_pos - thickness / 2, cols * env->cell_w,
                     thickness};
    SDL_RenderFillRect(ren, &line);
  }

  // Dessin de la zone de boutons dans le tiers inférieur
  int button_area_y = grid_area;  // Début de la zone des boutons
  int button_area_height = env->win_h - grid_area;
  int num_buttons = 6;
  int button_width = env->win_w / num_buttons;

  SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

  // Fond de la zone des boutons
  SDL_SetRenderDrawColor(ren, 200, 200, 200, 128);  // gris
  SDL_Rect button_area_rect = {0, button_area_y, env->win_w,
                               button_area_height};
  SDL_RenderFillRect(ren, &button_area_rect);

  SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);

  const char *button_labels[] = {"RESTART", "UNDO",  "REDO",
                                 "SHUFFLE", "SOLVE", "RANDOM"};

  // Dessin de chaque bouton avec texte centré
  for (int i = 0; i < num_buttons; ++i) {
    // Calculer le rectangle du bouton avec une marge relative (10% de la taille
    // du bouton)
    int margin_x = (int)(button_width * 0.1);
    int margin_y = (int)(button_area_height * 0.1);
    SDL_Rect btn_rect = {i * button_width + margin_x, button_area_y + margin_y,
                         button_width - 2 * margin_x,
                         button_area_height - 2 * margin_y};

    // Remplir le bouton avec une couleur neutre (par exemple gris moyen)
    SDL_SetRenderDrawColor(ren, 80, 80, 80, 255);
    SDL_RenderFillRect(ren, &btn_rect);

    // Bouton rond "?" en bas à droite
    int radius = env->win_h / 20;  // Taille proportionnelle à la fenêtre
    int cx = radius + 10;          // Marge de 10px à gauche
    int cy = radius + 10;          // Marge de 10px en haut

    // Sauvegarde les coordonnées pour plus tard (si besoin)
    env->save_btn_x = cx;
    env->save_btn_y = cy;
    env->save_btn_r = radius;

    // Cercle noir (fond)
    SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
    for (int dy = -radius; dy <= radius; dy++) {
      for (int dx = -radius; dx <= radius; dx++) {
        if (dx * dx + dy * dy <= radius * radius) {
          SDL_RenderDrawPoint(ren, cx + dx, cy + dy);
        }
      }
    }

    // Texte "?" au centre
    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surf = TTF_RenderText_Blended(env->font2, "?", white);
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);
    int text_w, text_h;
    SDL_QueryTexture(tex, NULL, NULL, &text_w, &text_h);
    SDL_Rect dst = {cx - text_w / 2, cy - text_h / 2, text_w, text_h};
    SDL_RenderCopy(ren, tex, NULL, &dst);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);

    if (env->show_save_msg) {
      Uint32 current_time = SDL_GetTicks();
      if (current_time - env->save_message_start_time > 15000) {
        // 15 secondes passées
        env->show_save_msg = false;
      } else {
        SDL_Color msg_color = {255, 255, 0, 255};
        SDL_Surface *msg_surf = TTF_RenderText_Blended(
            env->font1, "To save your game press Ctrl + S", msg_color);
        if (msg_surf) {
          SDL_Texture *msg_tex = SDL_CreateTextureFromSurface(ren, msg_surf);
          int mw, mh;
          SDL_QueryTexture(msg_tex, NULL, NULL, &mw, &mh);
          SDL_Rect dst = {20, cy + radius + 10, mw,
                          mh};  // Affiché sous le bouton
          SDL_RenderCopy(ren, msg_tex, NULL, &dst);
          SDL_FreeSurface(msg_surf);
          SDL_DestroyTexture(msg_tex);
        }
      }
    }

    SDL_SetRenderDrawColor(ren, 255, 0, 0, 255);  // rouge
    SDL_Rect highlight = {env->grid_x + env->selected_x * env->cell_w,
                          env->grid_y + env->selected_y * env->cell_h,
                          env->cell_w, env->cell_h};
    SDL_RenderDrawRect(ren, &highlight);

    // Dessiner la bordure du bouton en blanc
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderDrawRect(ren, &btn_rect);

    // Rendu du texte du bouton
    SDL_Color textColor = {255, 255, 255, 255};  // texte blanc
    SDL_Surface *textSurface =
        TTF_RenderText_Blended(env->font1, button_labels[i], textColor);
    if (textSurface) {
      SDL_Texture *textTexture = SDL_CreateTextureFromSurface(ren, textSurface);
      if (textTexture) {
        // Centrer le texte dans le bouton
        int textW, textH;
        SDL_QueryTexture(textTexture, NULL, NULL, &textW, &textH);
        SDL_Rect textRect = {btn_rect.x + (btn_rect.w - textW) / 2,
                             btn_rect.y + (btn_rect.h - textH) / 2, textW,
                             textH};
        SDL_RenderCopy(ren, textTexture, NULL, &textRect);
        SDL_DestroyTexture(textTexture);
      }
      SDL_FreeSurface(textSurface);
    }
  }

  if (game_won(env->game)) {
    // Couleur du texte (jaune)
    SDL_Color color = {255, 255, 0, 255};

    // Créer une surface de texte avec SDL_ttf
    SDL_Surface *surf =
        TTF_RenderText_Blended(env->font2, "Congratulations!", color);
    if (!surf) {
      fprintf(stderr, "Erreur création surface texte: %s\n", TTF_GetError());
    } else {
      // Créer une texture à partir de la surface
      SDL_Texture *text_tex = SDL_CreateTextureFromSurface(ren, surf);
      SDL_FreeSurface(
          surf);  // on peut libérer la surface après création de la texture

      if (!text_tex) {
        fprintf(stderr, "Erreur création texture texte: %s\n", SDL_GetError());
      } else {
        // Récupérer la taille du texte
        int text_w, text_h;
        SDL_QueryTexture(text_tex, NULL, NULL, &text_w, &text_h);

        // Calculer la position pour le centrer
        SDL_Rect dst = {env->grid_x + (grid_width - text_w) / 2,
                        env->grid_y + (grid_height - text_h) / 2, text_w,
                        text_h};

        // Dessiner la texture du texte
        SDL_RenderCopy(ren, text_tex, NULL, &dst);

        // Nettoyer la texture
        SDL_DestroyTexture(text_tex);
      }
    }
  }
  if (env->show_no_solution) {
    SDL_Color color = {255, 255, 0, 255};  // texte jaune
    SDL_Surface *surf = TTF_RenderText_Blended(
        env->font2, "THIS GAME DOES NOT HAVE A SOLUTION!", color);
    if (!surf) {
      fprintf(stderr, "Erreur création surface texte: %s\n", TTF_GetError());
    } else {
      SDL_Texture *text_tex = SDL_CreateTextureFromSurface(ren, surf);
      SDL_FreeSurface(surf);
      if (!text_tex) {
        fprintf(stderr, "Erreur création texture texte: %s\n", SDL_GetError());
      } else {
        int text_w, text_h;
        SDL_QueryTexture(text_tex, NULL, NULL, &text_w, &text_h);
        SDL_Rect dst = {env->grid_x + (grid_width - text_w) / 2,
                        env->grid_y + (grid_height - text_h) / 2, text_w,
                        text_h};
        SDL_RenderCopy(ren, text_tex, NULL, &dst);
        SDL_DestroyTexture(text_tex);
      }
    }
  }
  SDL_RenderPresent(ren);
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  (void)win;
  (void)ren;

  if (e->type == SDL_QUIT) {
    return true;
  }

  int cols = game_nb_cols(env->game);
  int rows = game_nb_rows(env->game);

  int grid_area = (4 * env->win_h) / 5;

  /* Gestion du clic souris */
  if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    // Si le clic est dans la zone des boutons (tiers inférieur)
    if (mouse.y >= grid_area) {
      int num_buttons = 6;
      int button_width = env->win_w / num_buttons;
      int btn_index = mouse.x / button_width;
      switch (btn_index) {
        case 0:
          printf("Bouton Restart cliqué\n");
          game_delete(env->game);
          env->game = game_copy(env->to_restart);
          break;
        case 1:
          printf("Bouton Undo cliqué\n");
          game_undo(env->game);
          break;
        case 2:
          printf("Bouton Redo cliqué\n");
          game_redo(env->game);
          break;
        case 3:
          printf("Bouton Shuffle cliqué\n");
          game_shuffle_orientation(env->game);
          break;
        case 4:
          printf("Bouton Solve cliqué\n");
          game_solve(env->game);
          if (!game_solve(env->game)) {
            // Si le jeu n'a pas de solution, activer l'affichage du message
            env->show_no_solution = true;
          } else {
            env->show_no_solution = false;
          }
          break;
        case 5:
          printf("Bouton RANDOM cliqué\n");
          {
            uint r = game_nb_rows(env->game);
            uint c = game_nb_cols(env->game);
            game_delete(env->game);
            env->game = game_random(r, c, false, 0, 0);
            game_shuffle_orientation(env->game);
          }
          break;
        default:
          break;
      }
    }
    // Sinon, si le clic est dans la zone de la grille
    else if (mouse.x >= env->grid_x &&
             mouse.x < env->grid_x + cols * env->cell_w &&
             mouse.y >= env->grid_y &&
             mouse.y < env->grid_y + rows * env->cell_h) {
      int cell_x = (mouse.x - env->grid_x) / env->cell_w;
      int cell_y = (mouse.y - env->grid_y) / env->cell_h;

      env->selected_x = cell_x;
      env->selected_y = cell_y;

      if (e->button.button == SDL_BUTTON_LEFT) {
        // Rotation horaire
        printf("Clic sur la case (%d, %d) - rotation clockwise\n",
               env->selected_x, env->selected_y);
        game_play_move(env->game, cell_y, cell_x, 1);
      } else if (e->button.button == SDL_BUTTON_RIGHT) {
        // Rotation antihoraire
        printf("Clic sur la case (%d, %d) - rotation counterclockwise\n",
               env->selected_x, env->selected_y);
        game_play_move(env->game, cell_y, cell_x, -1);
      }
    }
  }

  /* Gestion des touches du clavier */
  if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_LEFT:
        if (env->selected_x > 0) env->selected_x--;
        break;
      case SDLK_RIGHT:
        if (env->selected_x < cols - 1) env->selected_x++;
        break;
      case SDLK_UP:
        if (env->selected_y > 0) env->selected_y--;
        break;
      case SDLK_DOWN:
        if (env->selected_y < rows - 1) env->selected_y++;
        break;
      case SDLK_RETURN:
      case SDLK_SPACE:
        printf("Action sur la case (%d, %d)\n", env->selected_x,
               env->selected_y);
        game_play_move(env->game, env->selected_y, env->selected_x,
                       1);  // clockwise rotation
        break;
      case SDLK_ESCAPE:
        return true;
    }
  }

  // Gestion clic sur le bouton "?"
  if (e->type == SDL_MOUSEBUTTONDOWN) {
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    int dx = mx - env->save_btn_x;
    int dy = my - env->save_btn_y;
    if (dx * dx + dy * dy <= env->save_btn_r * env->save_btn_r) {
      // On a cliqué dans le cercle
      env->show_save_msg = !env->show_save_msg;  // toggle
    }
  }

  if ((e->key.keysym.sym == SDLK_s) && (SDL_GetModState() & KMOD_CTRL)) {
    printf("Sauvegarde du jeu demandée\n");
    game_save(env->game, "saved_game.txt");
  }

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->ENDPOINT);
  SDL_DestroyTexture(env->SEGMENT);
  SDL_DestroyTexture(env->CORNER);
  SDL_DestroyTexture(env->TEE);
  SDL_DestroyTexture(env->CROSS);
  TTF_CloseFont(env->font1);
  TTF_CloseFont(env->font2);
  game_delete(env->game);
  free(env);
}
