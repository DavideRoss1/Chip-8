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
void chip8_init(chip8 *cpu) {
  //controllo che il puntatore non sia nullo
  if (!cpu) {
    return;
  }

  // Azzeriamo tutti i campi della struct
  memset(cpu, 0, sizeof(*cpu));

  cpu->pc = 0x200; // il pc ha inizio all'indirizzo 0x200

  // carichiamo il fontset nella memoria iniziando dall'indirizzo 0x50
  for (size_t i = 0; i < 80; ++i) {
    cpu->memory[0x50 + i] = chip8_fontset[i];
  }
}

// la funzione apre il file formato binario, legge e carica il contenuto
// all'indirizzo di memoria 0x200, che è dove inizia il programma nel chip8,
// returna 0 se tutto va bene, -1 se c'è un errore nell'apertura del file o
// nella lettura
int chip8_load_rom(chip8 *cpu, const char *filename) {
  if (!cpu || !filename) {
    return -1;
  }

  FILE *rom = fopen(filename, "rb");
  if (rom == NULL) {
    fprintf(stderr, "Errore nella apertura della ROM: %s\n", filename);
    return -1;
  }

  size_t available_space = sizeof(cpu->memory) - 0x200;

  // lettura della rom iniziando da 0x200
  size_t bytes_read = fread(&cpu->memory[0x200], 1, available_space, rom); // numero esatto di bytes letti
  int read_error = ferror(rom);

  // Se c'è ancora almeno un byte da leggere, la ROM supera i 3584 byte disponibili
  int extra_byte = fgetc(rom);
  fclose(rom);

  if (read_error || bytes_read == 0 || extra_byte != EOF) {
    fprintf(stderr, "Errore: ROM vuota, illeggibile o troppo grande per la memoria\n");
    return -1;
  }
  return 0;
}

// la funzione esegue un ciclo intero della cpu chip8
void chip8_cycle(chip8 *cpu) {
  //per evitare di leggere fuori dall'array se pc dovesse arrivare all'ultimo byte
  if(!cpu || cpu->pc >= (uint16_t) (sizeof(cpu->memory)-1)){
    return;
  }

  //fetch: lettura dei 2 byte big endian e avanzamento del PC
  uint8_t msb=cpu->memory[cpu->pc];
  uint8_t lsb=cpu->memory[cpu->pc+1];

  //ricostruzione del opcode con shift e or
  uint16_t opcode= (uint16_t)(((uint16_t) msb << 8) | (uint16_t) (lsb));
  cpu->pc +=2;

  //decode: estrazione dei campi opcode

  uint16_t nnn = opcode & 0x0FFF; //indirizzo della RAM (12 bit)

  uint8_t nn   = (uint8_t)(opcode & 0x00FF); //valore numerico 1 byte

  uint8_t n    = (uint8_t)(opcode & 0x000F); //nibble, numero a 4 bit

  uint8_t x    = (uint8_t)((opcode & 0x0F00) >> 8); //indice del primo registro

  uint8_t y    = (uint8_t)((opcode & 0x00F0) >> 4); //indice del secondo registro

  //execute: esecuzione degli opcode

  switch (opcode & 0xF000){
    case 0x0000:
      if(opcode==0x00E0){ //istruzione CLS clear screen, azzera tutto lo schermo
        memset (cpu->display,0,sizeof(cpu->display));
      }else if (opcode==0x00EE){ //istruzione RET (ritorno da subroutine)
        if(cpu->sp>0){
          cpu->sp--;
          cpu->pc=cpu->stack[cpu->sp];
        }else{
          fprintf(stderr, "Stack underflow\n");
        }
      } else { // 0NNN: SYS (chiamata a routine di sistema)
        // SYS appartiene alle versioni CHIP-8 originali e non è usato nei CHIP-8 moderni.
        // L'istruzione viene quindi ignorata senza modificare lo stato della CPU.
      }

      break;

    case 0x1000: //istruzione JP jump
      cpu->pc=nnn;  //salta direttamente all'indirizzo nnn in memoria
      break;

    case 0x2000://istruzione CALL (uguale a JP soltanto che ricorda dove ritornare)
      if(cpu->sp<16){
        cpu->stack[cpu->sp]= cpu->pc; //salvato il valore attuale di pc nella prima cella libera dello stack
        cpu->sp++;
        cpu->pc=nnn; //sovrascritto pc con la destinazione nnn (salto alla subroutine)
      }else{
        fprintf(stderr,"Stack overflow\n");
      }
      break;

    case 0x3000: //istruzione Skip if Equal

      if(cpu->V[x]==nn){ //se il registro V[x] è uguale al valore immediato nn
        cpu->pc+=2;  //salta la prossima istruzione
      }
      break;

    case 0x4000: //istruzione Skip if not Equal 
      if(cpu->V[x]!=nn){
        cpu->pc+=2;
      }
      break;

    case 0x5000://SE Vx,Vy
      if(n==0){
        if (cpu->V[x]==cpu->V[y]){
          cpu->pc+=2; 
        }
      } else{
      fprintf(stderr, "Opcode sconosciuto: 0x%04X\n",opcode); 

    }
    break; 
    
    case 0x6000: //istruzione LD set
      cpu->V[x]=nn;  //copia il numero NN nel registro Vx
      break;

    case 0x7000: //istruzione ADD
      cpu->V[x]+= nn; //somma NN a Vx senza aggiornare VF
      break;

    case 0x8000: //istruzioni ALU

      switch(n){ //operazione scelta dall'ultimo nibble 
        case 0x0: 
          cpu->V[x]=cpu->V[y];//assegna V[y] a V[x]
          break; 
        
        case 0x1:
          cpu->V[x] |= cpu->V[y]; //OR bit a bit tra V[x] e V[y], risultato in V[x]
          break; 

        case 0x2:
          cpu->V[x] &= cpu->V[y]; //AND bit a bit tra V[x] e V[y], risultato in V[x]
          break; 

        case 0x3: 
          cpu->V[x] ^= cpu->V[y]; //XOR bit a bit tra V[x] e V[y], risultato in V[x]
          break; 

        case 0x4: { //ADD Vx, Vy con carry in VF
          uint16_t sum = (uint16_t)cpu->V[x] + (uint16_t)cpu->V[y];
          uint8_t flag = (sum > 0xFF) ? 1 : 0; //1 se la somma supera 255 (carry), 0 altrimenti
          cpu->V[x] = (uint8_t)(sum & 0xFF); //salva gli 8 bit bassi del risultato in V[x]
          cpu->V[0xF] = flag; //aggiorna VF per ultimo per gestire anche il caso x == 0xF
          break;
        }

        case 0x5: { //SUB Vx, Vy con flag di prestito in VF
          uint8_t flag = (cpu->V[x] >= cpu->V[y]) ? 1 : 0; //1 se non c'è prestito, 0 se c'è
          cpu->V[x] = (uint8_t)(cpu->V[x] - cpu->V[y]); //sottrazione V[x] - V[y], risultato in V[x]
          cpu->V[0xF] = flag;
          break;
        }

        case 0x6: { //SHR Vx (shift a destra di 1 bit)
          uint8_t val = cpu->V[x];
          uint8_t flag = val & 0x1; //bit meno significativo (LSB) prima dello shift
          cpu->V[x] = (uint8_t)(val >> 1);
          cpu->V[0xF] = flag;
          break;
        }

        case 0x7: { //SUBN Vx, Vy (V[y] - V[x]) con flag di prestito in VF
          uint8_t flag = (cpu->V[y] >= cpu->V[x]) ? 1 : 0; //1 se non c'è prestito, 0 se c'è
          cpu->V[x] = (uint8_t)(cpu->V[y] - cpu->V[x]); //sottrazione V[y] - V[x], risultato in V[x]
          cpu->V[0xF] = flag;
          break;
        }

        case 0xE: { //SHL Vx (shift a sinistra di 1 bit)
          uint8_t val = cpu->V[x];
          uint8_t flag = (uint8_t)((val >> 7) & 0x1); //bit più significativo (MSB) prima dello shift
          cpu->V[x] = (uint8_t)(val << 1);
          cpu->V[0xF] = flag;
          break;
        }

        default:
          fprintf(stderr, "Opcode ALU sconosciuto: 0x%04X\n", opcode);
          break; 
      }
      break; 

    case 0x9000:  //SNE Vx,Vy
      if(n==0){
        if (cpu->V[x]!=cpu->V[y]){
          cpu->pc+=2; 
        }

      }else{
        fprintf(stderr, "Opcode sconosciuto: 0x%04X\n", opcode);
      }
      break; 

    case 0xA000: //istruzione LD set index
      cpu->I=nnn; //carica l'indirizzo nnn nel registro indice I
      break;

    case 0xB000: //istruzione JP V0, addr (salto con offset V[0])
      cpu->pc = (uint16_t)((nnn + cpu->V[0]) & 0x0FFF); //salta a nnn + V[0] restando entro i 4 KB di RAM
      break;

    case 0xC000: //istruzione RND Vx, NN (byte casuale mascherato con NN)
      cpu->V[x] = (uint8_t)((rand() & 0xFF) & nn); //genera un byte casuale (0-255), fa AND bit a bit con nn e lo salva in V[x]
      break;


    case 0xD000:  /*istruzione DRAW --> legge n byte dalla ram a partire da i lasciando i invariato e disegna uno sprite 8xN pixel alle cordinate Vx e Vy in XOR. Mette VF=1 se almenno un pixel passa da acceso a spento, 0 altrimenti */
      {
        uint8_t start_x =cpu->V[x] % 64;
        uint8_t start_y =cpu->V[y] % 32;

        cpu->V[0xF]=0; //registro flag--> spia di collisione impostato a zero

        for (uint8_t row=0; row<n;row ++){ //ciclo esterno scende una riga alla volta

          uint8_t py=(uint8_t) (start_y +row); //calcola in quale riga vera dello schermo disegnare

          if(py>=32){
            break; //clipping bordo inferiore (interruzione disegno)
          }

          if((size_t) cpu->I + row >= sizeof(cpu->memory)){
            break; //prevenzione da lettura fuori dalla RAM
          }

          uint8_t sprite_byte =cpu->memory[cpu->I + row]; //recupera dalla ram gli 8 bit della riga che deve disegnare

          for (uint8_t col = 0; col < 8; col++) { //percorsa la riga un quadretto alla volta (da sx a dx)

            uint8_t px = (uint8_t)(start_x + col); //calcola in quale colonna vera dello schermo disegnare
            if (px >= 64) {
              break; // Clipping bordo destro
            }

            if ((sprite_byte & (0x80 >> col)) != 0) { //controlla se il pixel è acceso o spento

              //aggiornamento dello schermo
              uint16_t idx = (uint16_t)(py * 64 + px);
              if (cpu->display[idx] == 1) {
                cpu->V[0xF] = 1;
              }
              cpu->display[idx] ^= 1;
            }
          }
        }
        break;
      }

    case 0xE000: { //OPCODE DELLA TASTIERA
      uint8_t key= cpu->V[x] & 0x0F; //isolati gli ultimi 4 bit di V[x] per ottenere numero tra 0 e 15 
     
      switch (nn){
        case 0x9E: //EX9E: salta la prossima istruzione se il tasto key è premuto

        if(cpu->keypad[key]){
          cpu->pc+=2; 
        }
          break; 
        case 0xA1: //EXA1: salta la prossima istruzione se il tasto key NON è premuto 

        if(!cpu->keypad[key]){
          cpu->pc+=2; 
        }
          break; 
        
        default:
          fprintf(stderr, "Opcode tastiera sconosciuto: 0x%04X\n", opcode);
          break; 
      }
      break; 
    }

    case 0xF000:
      switch (nn) {
        case 0x07: // FX07: LD Vx, DT (copia delay_timer dentro V[x])
            cpu->V[x]=cpu->delay_timer;  
            break;

        case 0x0A: { //aspetta la pressione di un tasto e ne salva l'indice (0-15) in V[x]

            uint8_t pressed=0; 

            for(uint8_t i=0; i<16; i++){ //ciclo per scorrere i tasti 

              if(cpu->keypad[i]){
                cpu->V[x]=i; 
                pressed=1; 
                break; 
              }
            }

            if(!pressed){
              cpu->pc -=2; //nessun tasto premuto, riesegue FX0A al prossimo ciclo 
            }
            break; 
        }

        case 0x15: // FX15: LD DT, Vx
            cpu->delay_timer=cpu->V[x]; 
            break;

        case 0x18: // FX18: LD ST, Vx (audio e sound timer omessi per scelta: no-op)
            break;

        case 0x1E: // FX1E: ADD I, Vx
          cpu->I = (uint16_t)(cpu->I + cpu->V[x]);
          break;

        case 0x29: // FX29: LD F, Vx (ogni cifra del fontset vale 5 byte e il Fontset parte da 0x50)
            cpu->I= (uint16_t)(0x50 + ((cpu->V[x]& 0x0F) * 5)); 
          break;

        case 0x33: {

            if((size_t)cpu->I +2 < sizeof(cpu->memory)){
              uint8_t val=cpu->V[x]; 

              cpu->memory[cpu->I]     = (uint8_t) (val / 100);  
              cpu->memory[cpu->I + 1] = (uint8_t) ((val / 10) % 10); 
              cpu->memory[cpu->I + 2] = (uint8_t) (val % 10);
            
            }else{
              fprintf(stderr, "Errore FX33: indirizzo fuori memoria\n");
            }
            break; 
          }
        case 0x55: // FX55: LD [I], Vx (salva in memoria i registri da V0 a Vx)
            // Controlla che l'intero intervallo di destinazione rientri nella RAM.
            if ((size_t)cpu->I + x >= sizeof(cpu->memory)) {
              fprintf(stderr, "Errore FX55: indirizzo fuori memoria\n");
              break;
            }
            // Copia i registri in memoria a partire dall'indirizzo contenuto in I.
            for (uint8_t i = 0; i <= x; ++i) {
              cpu->memory[cpu->I + i] = cpu->V[i];
            }
            // Avanza I oltre l'ultimo byte scritto.
            cpu->I = (uint16_t)(cpu->I + x + 1);
            break; 

        case 0x65: // FX65: LD Vx, [I] (carica nei registri da V0 a Vx i valori in memoria)
            // Controlla che l'intero intervallo sorgente rientri nella RAM.
            if ((size_t)cpu->I + x >= sizeof(cpu->memory)) {
              fprintf(stderr, "Errore FX65: indirizzo fuori memoria\n");
              break;
            }
            // Copia in ordine i byte della memoria nei registri.
            for (uint8_t i = 0; i <= x; ++i) {
              cpu->V[i] = cpu->memory[cpu->I + i];
            }
            // Avanza I oltre l'ultimo byte letto.
            cpu->I = (uint16_t)(cpu->I + x + 1);
            break; 

        
        default:
            fprintf(stderr, "Opcode F sconosciuto: 0x%04X\n", opcode);
            break;
    }
    break;


    default:
      fprintf(stderr, "Opcode sconosciuto: 0x%04X\n", opcode);
  }
}

//Decrementa il delay timer CHIP-8 una volta; il ciclo principale chiama questa funzione a 60 Hz.
void chip8_tick(chip8 *cpu) {
  if (!cpu) {
    return;
  }

  //Il timer si ferma a zero e non fa wrap-around.
  if (cpu->delay_timer > 0) {
    cpu->delay_timer--;
  }
}
