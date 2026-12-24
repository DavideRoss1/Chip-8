#ifndef PLATFORM_H
#define PLATFORM_H

#include <SDL.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    SDL_Window *window; //identifica la finestra sul desktop (titolo, posizione sullo schermo e comportamenti della finestra)
    SDL_Renderer *renderer;//strumento che disegna immagine nella window 
    SDL_Texture *texture; //dati dell'immagine 

} Platform;


// Inizializza SDL2, finestra, renderer e texture 64x32 scalata 
bool platform_init(Platform *plat, const char *title, int scale);

// Aggiorna la texture dal buffer display (64 * 32 byte: 0 o 1) e disegna 
void platform_render(Platform *plat, const uint8_t *display);

// Aggiorna keypad dagli eventi SDL2; restituisce true su chiusura finestra o ESC.
bool platform_process_input(uint8_t keypad[16]);

// Distrugge texture, renderer, finestra e chiude SDL2 
void platform_destroy(Platform *plat);

#endif
