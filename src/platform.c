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
    if (!plat->renderer) { //fallback a renderer software se l'accelerazione hardware non è disponibile
        plat->renderer = SDL_CreateRenderer(plat->window, -1, SDL_RENDERER_SOFTWARE);
    }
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

//Associa i tasti fisici alla disposizione CHIP-8: 1 2 3 4 / Q W E R / A S D F / Z X C V.
static int chip8_key_from_sdl(SDL_Keycode key) {
    switch (key) {
        case SDLK_1: return 0x1;
        case SDLK_2: return 0x2;
        case SDLK_3: return 0x3;
        case SDLK_4: return 0xC;
        case SDLK_q: return 0x4;
        case SDLK_w: return 0x5;
        case SDLK_e: return 0x6;
        case SDLK_r: return 0xD;
        case SDLK_a: return 0x7;
        case SDLK_s: return 0x8;
        case SDLK_d: return 0x9;
        case SDLK_f: return 0xE;
        case SDLK_z: return 0xA;
        case SDLK_x: return 0x0;
        case SDLK_c: return 0xB;
        case SDLK_v: return 0xF;
        default: return -1;
    }
}

bool platform_process_input(uint8_t keypad[16]){
    if (!keypad) {
        return false;
    }

    SDL_Event event; //contiene l'evento appena estratto dalla coda
    while (SDL_PollEvent(&event)) { //legge un evento alla volta finché la coda non è vuota
        if (event.type == SDL_QUIT) {
            return true; //segnala al ciclo principale la richiesta di chiusura
        }
        //Evita di lasciare tasti bloccati se la finestra perde il focus mentre sono premuti.
        if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            memset(keypad, 0, 16);
        }
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) { //controlla prima il tipo di evento, poi il codice del tasto
            return true; //esce anche con Esc
        }
        //KEYDOWN imposta il tasto CHIP-8 come premuto; KEYUP lo rilascia.
        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            int key = chip8_key_from_sdl(event.key.keysym.sym);
            if (key >= 0) {
                keypad[key] = (event.type == SDL_KEYDOWN) ? 1 : 0;
            }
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

