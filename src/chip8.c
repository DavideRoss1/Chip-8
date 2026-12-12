#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // per memset

// aggiungo la definizione del fontset usando un array
// globale perché è una costante che non cambia e che deve essere accessibile in
// tutto il programma
uint8_t chip8_fontset[80] = {// 0
                             0xF0, 0x90, 0x90, 0x90, 0xF0,
                             // 1
                             0x20, 0x60, 0x20, 0x20, 0x70,
                             // 2
                             0xF0, 0x10, 0xF0, 0x80, 0xF0,
                             // 3
                             0xF0, 0x10, 0xF0, 0x10, 0xF0,
                             // 4
                             0x90, 0x90, 0xF0, 0x10, 0x10,
                             // 5
                             0xF0, 0x80, 0xF0, 0x10, 0xF0,
                             // 6
                             0xF0, 0x80, 0xF0, 0x90, 0xF0,
                             // 7
                             0xF0, 0x10, 0x20, 0x40, 0x40,
                             // 8
                             0xF0, 0x90, 0xF0, 0x90, 0xF0,
                             // 9
                             0xF0, 0x90, 0xF0, 0x10, 0xF0,
                             // A
                             0xF0, 0x90, 0xF0, 0x90, 0x90,
                             // B
                             0xE0, 0x90, 0xE0, 0x90, 0xE0,
                             // C
                             0xF0, 0x80, 0x80, 0x80, 0xF0,
                             // D
                             0xE0, 0x90, 0x90, 0x90, 0xE0,
                             // E
                             0xF0, 0x80, 0xF0, 0x80, 0xF0,
                             // F
                             0xF0, 0x80, 0xF0, 0x80, 0x80};

// ORA DEFINISCO LE 3 FUNZIONI CHE MI SERVONO PER GESTIRE IL CHIP8

void chip8_init(chip8 *cpu) {

  // Azzeriamo tutti i campi della struct
  memset(cpu->memory, 0, sizeof(cpu->memory));
  memset(cpu->V, 0, sizeof(cpu->V));
  memset(cpu->stack, 0, sizeof(cpu->stack));
  memset(cpu->display, 0, sizeof(cpu->display));

  cpu->sp = 0;
  cpu->I = 0;
  cpu->delay_timer = 0;
  cpu->sound_timer = 0;

  cpu->pc = 0x200; // il pc ha inzio alla locaz di memoria

  // carichiamo il fontset nella memoria ram iniziando dall'indirizzo 0x50 del
  // chip8
  for (int i = 0; i < 80; ++i) {
    cpu->memory[0x50 + i] = chip8_fontset[i];
  }
}

// la funzione apre il file formato binario, legge e carica il contenuto
// all'indirizzo di memoria 0x200, che è dove inizia il programma nel chip8,
// returna 0 se tutto va bene, -1 se c'è un errore nell'apertura del file o
// nella lettura

void chip8_load_rom(chip8 *cpu, const char *filename) {

  FILE *rom = fopen(filename, "rb");
  if (!rom) {
    printf("errore nella lettura della rom!");
    return -1;
  }

  // lettura della rom iniziando da 0x200
  size_t bytes_read =
      fread(&cpu->memory[0x200], 1, sizeof(cpu->memory) - 0x200,
            rom); // in bytes_read è il numero esatto di bytes letti

  if (bytes_read > 0) {
    return 0;

  } else
    return -1;

  fclose(rom);
}

// la funzione esegue un ciclo intero della cpu chip8

// FETCH (lettura della istruzione dalla memoria(2 bytes di upcode) al program
// counter)

// DECODE: determina quale istruzione

// ExECUTE: esecuzione della istruzione

// TIMERS: aggiornamento dei ritardi e dei timer dei suoni

void chip8_cycle(chip8 *cpu) {}
