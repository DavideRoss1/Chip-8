#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "chip8.h"



void test_init(void) {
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






int main(void)
{

    test_init();
    test_load_rom(); 
    printf("Tutti i tests superati \n"); 
    return 0;
}
