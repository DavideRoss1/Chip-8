#include "platform.h"
#include "chip8.h"

int main(int argc, char **argv){
    const char *rom_path;

    if (argc > 1) {
        rom_path = argv[1]; //percorso della ROM passato da terminale
    } else {
        rom_path = "roms/IBM Logo.ch8"; //ROM predefinita se non si passa un percorso
    }

    chip8 cpu;
    chip8_init(&cpu); //inizializza la CPU e carica i caratteri in memoria

    if (chip8_load_rom(&cpu, rom_path) != 0) { //carica la ROM a partire da 0x200
        return 1;
    }

    Platform plat;
    if (!platform_init(&plat, "CHIP-8 Emulator", 15)) { //apre la finestra con scala 15x
        return 1;
    }

    while (!platform_process_input()) { //continua finché non si preme Esc o si chiude la finestra
        for (int i = 0; i < 10; i++) { //esegue 10 istruzioni per fotogramma
            chip8_cycle(&cpu);
        }

        platform_render(&plat, cpu.display); //mostra il display aggiornato
    }

    platform_destroy(&plat); //libera le risorse e chiude SDL
    return 0;
}
