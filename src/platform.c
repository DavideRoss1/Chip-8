#include "platform.h"
#include <stdio.h>
#include <string.h>

#define CHIP8_WIDTH 64
#define CHIP8_HEIGHT 32

bool platform_init(Platform *plat, const char *title, int scale){

    if(!plat || !title || scale<= 0){ //verifica che plat e title non siano nulli e che scale sia positivo 
        return false; 
    }

    memset(plat,0,sizeof(*plat)); //azzera la struct plat 

    if(SDL_Init(SDL_INIT_VIDEO)!= 0){ //accensione sotto sistema video di SDL 
        fprintf(stderr,"Errore SDL_Init: %s \n", SDL_GetError()); 
        return false; 
    }


    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"nearest"); //usare campionamento nearest

    plat->window = SDL_CreateWindow( //creazione della finestra centrata sullo schermo 
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        CHIP8_WIDTH * scale, //larghezza
        CHIP8_HEIGHT * scale, //altezza
        SDL_WINDOW_RESIZABLE //ridimensionabile 
    );

    if (!plat->window) { //check della corretta costruzione  
        fprintf(stderr, "Errore SDL_CreateWindow: %s\n", SDL_GetError());
        platform_destroy(plat);
        return false;
    }

    plat->renderer = SDL_CreateRenderer( //crea il contesto di disegno 2D associato a plat->window
        plat->window,
        -1, //scelta del primo driver disponibile che supporta i flag sotto 
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!plat->renderer) { //check della creazione del render 
        fprintf(stderr, "Errore SDL_CreateRenderer: %s\n", SDL_GetError());
        platform_destroy(plat);
        return false;
    }
    //fissa una risoluzione logica indip dalla finestra reale + check
    if (SDL_RenderSetLogicalSize(plat->renderer, CHIP8_WIDTH, CHIP8_HEIGHT) != 0) {
        fprintf(stderr, "Errore SDL_RenderSetLogicalSize: %s\n", SDL_GetError());
        platform_destroy(plat);
        return false;
    }

    plat->texture = SDL_CreateTexture( //alloca la tela 64x32 in formato ARGB888
        plat->renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        CHIP8_WIDTH,
        CHIP8_HEIGHT
    );

    if (!plat->texture) { //check dell'allocazione 
        fprintf(stderr, "Errore SDL_CreateTexture: %s\n", SDL_GetError());
        platform_destroy(plat);
        return false;
    }

    return true;

}



void platform_render(Platform *plat, const uint8_t *display){
    if(!plat || !display){ //verifica che piattaforma e display siano validi
        return; 
    }

    uint32_t pixels[CHIP8_WIDTH*CHIP8_HEIGHT]; //buffer temporaneo di 2048 pixel da 4 byte

    //converte gli 0 e 1 del display in colori ARGB8888 (8 bit per canale)
    for (size_t i=0; i<CHIP8_WIDTH * CHIP8_HEIGHT; i++){
        
        if(display[i] != 0){
            pixels[i] =0xFFFFFFFFU; //pixel acceso, bianco opaco
        }else{
            pixels[i]=0xFF000000U; //pixel spento, nero opaco
        }
    }

    SDL_UpdateTexture( //copia i pixel nella texture
        plat->texture,
        NULL, //aggiorna tutta la texture
        pixels,
        CHIP8_WIDTH * (int)sizeof(uint32_t) //pitch, 64 pixel x 4 byte = 256 byte per riga
    );

    SDL_SetRenderDrawColor(plat->renderer, 0, 0, 0, 255); //imposta il nero opaco
    SDL_RenderClear(plat->renderer); //riempie di nero il backbuffer prima di ogni fotogramma

    //i due NULL copiano tutta la texture sull'intera area di disegno, rispettando scala e centratura
    SDL_RenderCopy(plat->renderer, plat->texture, NULL, NULL);
    SDL_RenderPresent(plat->renderer); //mostra a schermo il fotogramma completo

}

bool platform_process_input(void){
    SDL_Event event; //contiene l'evento appena estratto dalla coda
    while (SDL_PollEvent(&event)) { //legge un evento alla volta finché la coda non è vuota
        if (event.type == SDL_QUIT) {
            return true; //segnala al ciclo principale la richiesta di chiusura
        }
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) { //controlla prima il tipo di evento, poi il codice del tasto
            return true; //esce anche con Esc
        }
    }
    return false; //nessuna richiesta di uscita, l'emulatore continua
}

void platform_destroy(Platform *plat){
    if (!plat) { //evita di accedere ai campi se plat è NULL
        return;
    }
    if (plat->texture) { //se platform_init fallisce, libera solo le risorse già create
        SDL_DestroyTexture(plat->texture); //libera la texture prima del renderer
        plat->texture = NULL; //azzera il puntatore per evitare di riusare memoria già liberata
    }
    if (plat->renderer) {
        SDL_DestroyRenderer(plat->renderer); //libera il renderer e le eventuali texture rimaste
        plat->renderer = NULL;
    }
    if (plat->window) {
        SDL_DestroyWindow(plat->window); //chiude la finestra per ultima, in ordine inverso alla creazione
        plat->window = NULL;
    }
    SDL_Quit(); //chiude i sottosistemi SDL attivi, inclusi video ed eventi
}

