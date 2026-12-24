#include "platform.h"
#include "chip8.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define CYCLES_PER_TICK 10 // 10 istruzioni per tick a 60 Hz (~600 Hz CPU)

int main(int argc, char **argv){
    const char *rom_path;

    if (argc > 1) {
        rom_path = argv[1]; //percorso della ROM passato da terminale
    } else {
        rom_path = "roms/IBM Logo.ch8"; //ROM predefinita se non si passa un percorso
    }

    srand((unsigned int)time(NULL)); //inizializza il generatore casuale per l'opcode CXNN

    chip8 cpu;
    chip8_init(&cpu); //inizializza la CPU e carica i caratteri in memoria

    if (chip8_load_rom(&cpu, rom_path) != 0) { //carica la ROM a partire da 0x200
        return 1;
    }

    Platform plat;
    if (!platform_init(&plat, "CHIP-8 Emulator", 15)) { //apre la finestra con scala 15x
        return 1;
    }

    //Temporizzazione a passo fisso (60 Hz) indipendente dal refresh rate del monitor.
    const uint64_t perf_freq = SDL_GetPerformanceFrequency();
    const uint64_t tick_step = (perf_freq >= 60) ? (perf_freq / 60) : 1;
    const uint64_t max_delta = (perf_freq >= 4) ? (perf_freq / 4) : tick_step; //limita il recupero a 250 ms
    uint64_t prev_time = SDL_GetPerformanceCounter();
    uint64_t accumulator = tick_step; //esegue e disegna subito il primo fotogramma

    while (!platform_process_input(cpu.keypad)) { //aggiorna la tastiera e controlla Esc/chiusura
        uint64_t now = SDL_GetPerformanceCounter();
        uint64_t delta = now - prev_time;
        prev_time = now;

        if (delta > max_delta) {
            delta = max_delta;
        }
        accumulator += delta;

        bool updated = false;
        while (accumulator >= tick_step) {
            for (int i = 0; i < CYCLES_PER_TICK; i++) {
                chip8_cycle(&cpu);
            }
            chip8_tick(&cpu); //decrementa il delay timer a 60 Hz
            accumulator -= tick_step;
            updated = true;
        }

        if (updated) {
            platform_render(&plat, cpu.display); //mostra il display aggiornato
        } else {
            SDL_Delay(1); //evita busy-wait su schermi ad alto refresh o senza VSYNC
        }
    }

    platform_destroy(&plat); //libera le risorse e chiude SDL
    return 0;
}
