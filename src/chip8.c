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

  if(!cpu || !filename){
    return -1; 
  }

  FILE *rom = fopen(filename, "rb");
  if (rom==NULL) {
    fprintf(stderr, "errore nella apertura della rom!");
    return -1;
  }

  size_t available_space= (sizeof(cpu->memory) - 0x200);

  // lettura della rom iniziando da 0x200
  size_t bytes_read = fread(&cpu->memory[0x200], 1, available_space,rom); //numero esatto di bytes letti

  // Se c'è ancora almeno un byte da leggere, la ROM supera i 3584 byte disponibili
    int extra_byte = fgetc(rom);
  fclose(rom);

  if (bytes_read==0 || extra_byte!= EOF ){
    fprintf(stderr, "errore: rom vuota o troppo grande per la memoria "); 
    return -1;

  } else return 0;
}

// la funzione esegue un ciclo intero della cpu chip8

// FETCH (lettura della istruzione dalla memoria(2 bytes di upcode) al program
// counter)

// DECODE: determina quale istruzione

// EXECUTE: esecuzione della istruzione

// TIMERS: aggiornamento dei ritardi e dei timer dei suoni

void chip8_cycle(chip8 *cpu) {

    //per evitare di leggere fuori dall'array se pc dovesse arrivare all'ultimo byte 
    if(!cpu || cpu->pc >= (uint16_t) (sizeof(cpu->memory)-1)){
      return; 
    }

    //fetch: lettura dei 2 byte big endian e avanzamento del PC
    uint8_t msb=cpu->pc; 
    uint8_t lsb=cpu->pc+1; 

    //ricostruzione del opcode con shift e or 
    uint16_t opcode= (uint16_t)(((uint16_t) msb >> 8) | (uint16_t) (lsb)); 
    cpu->pc +=2; 



    //decode: estrazione dei campi opcode 

    uint16_t nnn = opcode & 0x0FFF; //indirizzo della RAM (12 bit)

    uint8_t nn   = (uint8_t)(opcode & 0x00FF); //valore numerico 1 byte 

    uint8_t n    = (uint8_t)(opcode & 0x000F);

    uint8_t x    = (uint8_t)((opcode & 0x0F00) >> 8);

    uint8_t y    = (uint8_t)((opcode & 0x00F0) >> 4);

    (void)n;
    (void)y;
    



}





