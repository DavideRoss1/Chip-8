#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>

typedef struct {

  uint8_t memory[4096]; // la memoria nel chip 8 ha 4kb di ram
  uint8_t V[16];        // 16 registri da 8 bit
  uint16_t I; // index per puntare alle celle della memoria di 16 bit perche per
              // puntare alla cella 4000 non bastano 8 bit ma almeno 16

  uint16_t pc; // program counter dice alla cpu quale istruzione leggere
               // ogni volta che eseguiamo un comando viene aumentato di 2 OGNI
               // COMANDO E' DI 2 BYTE

  uint16_t stack[16]; // lo stack per le chiamate a funzione

  uint8_t sp; // il puntatore dello stack ha inizio all'indirizzo 0x200

  uint8_t delay_timer; // TIMER PER I RITARDI
  uint8_t sound_timer;

  uint8_t display[64 * 32]; // SCHERMO MONOCROMATICO (1=acceso, 0= spento)
  uint8_t keypad[16];

} chip8;

/*definiamo 3 funzioni una di
inizializzazione
caricamento rom
cicli del chip*/

void chip8_init(chip8 *cpu);
void chip8_load_rom(chip8 *cpu, const char *filename);
void chip8_cycle(chip8 *cpu);

#endif
