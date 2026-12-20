#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "chip8.h"



static void test_init(void) {
    chip8 cpu; 

    memset(&cpu, 0xFF, sizeof(cpu)); 

    chip8_init(&cpu); 

    assert(cpu.pc==0x200);  //check del pc a 0x200


    //controllo azzeramento aree principali ram

    assert(cpu.memory[0x000]==0x00); //inizio memoria (0)
    assert(cpu.memory[0x0200]==0x00); //inizio area programmi 512 
    assert(cpu.memory[0x0FFF]==0x00); //fine memoria (4095)


    //check confini effettivi del fontset (0x50-0x9F)
    assert(cpu.memory[0x050] == 0xF0); // Primo byte del fontset: inizio carattere '0' (80)
    assert(cpu.memory[0x09F] == 0x80); // Ultimo byte del fontset: fine carattere 'F' (159)
}

static void test_load_rom(void){

    chip8 cpu; 
    chip8_init(&cpu); 

    const char *valid_file= "tmp_valid_rom.ch8"; 
    const uint8_t sample_rom[]={0x00,0xE0,0x60,0x0A,0x12,0x00}; 

    FILE *f =fopen(valid_file, "wb");

    assert(f!=NULL); //verifichiamo che l'os abbia concesso apertura 

    assert(fwrite(sample_rom, 1, sizeof(sample_rom), f) == sizeof(sample_rom)); //controllo l'effettiva scrittura di 6 elementi del array 
    fclose(f); 


    assert(chip8_load_rom(&cpu, valid_file) == 0); //esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0//esecuzione della funzione e controllo che restituisca 0

    assert(memcmp(&cpu.memory[0x200], sample_rom, sizeof(sample_rom)) == 0); //controllo dellinserimento se i contennuti sono identici al bit restituisce 0 
    
    remove(valid_file); //eliminato il file temp appena creato 

    assert(chip8_load_rom(&cpu, "rom_che_non_esiste.ch8") == -1);//file inesistente 


}





int main(void)
{
    test_init();
    test_load_rom(); 
    printf("Tutti i tests superati \n"); 
    return 0;
}
