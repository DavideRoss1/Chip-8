#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // per memset

// aggiungo la definizione del fontset usando un array
// globale perché è una costante che non cambia e che deve essere accessibile in
// tutto il programma
static const uint8_t chip8_fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2

    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
 
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F

};

//funzione di inizializzazione del chip 
void chip8_init(chip8 *chip8) {

  //controllo che il puntatore non sia nullo 
  if(!chip8){
    return; 
  }

  // Azzeriamo tutti i campi della struct
  memset(chip8, 0, sizeof(*chip8));

  chip8->pc = 0x200; // il pc ha inzio all'indirizzo 0x200 

  // carichiamo il fontset nella memoria iniziando dall'indirizzo 0x50 
  for (size_t i = 0; i < 80; ++i) {
  //controllo che il puntatore non sia nullo {
    chip8->memory[0x50 + i] = chip8_fontset[i];
  }

}

// la funzione apre il file formato binario, legge e carica il contenuto
// all'indirizzo di memoria 0x200, che è dove inizia il programma nel chip8,
// returna 0 se tutto va bene, -1 se c'è un errore nell'apertura del file o
// nella lettura
int chip8_load_rom(chip8 *cpu, const char *filename) {

  FILE *rom = fopen(filename, "rb");
  if (rom==NULL) {
    printf("errore nella apertura della rom!");
    return -1;
  }

  // lettura della rom iniziando da 0x200
  size_t bytes_read =
      fread(&cpu->memory[0x200], 1, sizeof(cpu->memory) - 0x200,
            rom); // in bytes_read è il numero esatto di bytes letti

  if (bytes_read > 0) {
    return 0;

  } else return -1;
    

  fclose(rom);
}

// la funzione esegue un ciclo intero della cpu chip8

// FETCH (lettura della istruzione dalla memoria(2 bytes di upcode) al program
// counter)

// DECODE: determina quale istruzione

// ExECUTE: esecuzione della istruzione

// TIMERS: aggiornamento dei ritardi e dei timer dei suoni

void chip8_cycle(chip8 *cpu) {}
