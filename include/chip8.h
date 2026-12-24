#ifndef CHIP8_H
#define CHIP8_H

#include <stdint.h>

typedef struct {

  uint8_t memory[4096]; // la memoria nel chip 8 ha 4kb di ram

  uint8_t V[16];        // 16 registri da 8 bit V0-VF (per calcoli/coordinate/contatori)

  uint16_t I; // index register per puntare alle celle della memoria contenenti dati 
    //avanza soltanto quando un opcode lo cambia 


  uint16_t pc; // program counter registro che punta alla prossima istruzione (opcode) che la cpu deve leggere
               // a ogni ciclo viene aumentato di 2 byte 

  uint16_t stack[16]; /* array di 16 indirizzi da 16 bit dentro la cpu 
  serve a salvare l'indirizzo del PC quando il programma entra in una subroutine 
  essendo separato dalla ram non rischia di venire sovrascritto */

  uint8_t sp; // registro nella CPU che fa semplicemente da indice dell'array stack 

  uint8_t delay_timer; // TIMER di ritardo (60 Hz)

  uint8_t display[64 * 32]; // SCHERMO MONOCROMATICO (1=acceso, 0= spento)

  uint8_t keypad[16]; //stato dei 16 tasti 


/*
1 2 3 C 
4 5 6 D
7 8 9 E
A 0 B F
*/





} chip8;


//funzione di inizializzazione del chip
void chip8_init(chip8 *cpu);

//funzione di caricamento delle rom 
int chip8_load_rom(chip8 *cpu, const char *filename);

//esegue un singolo ciclo della cpu
void chip8_cycle(chip8 *cpu);

//decrementa il delay timer CHIP-8 di un tick (da chiamare a 60 Hz)
void chip8_tick(chip8 *cpu);

#endif
