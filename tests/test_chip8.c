#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "chip8.h"

static void run_opcode(chip8 *cpu, uint16_t opcode) {
    cpu->memory[cpu->pc] = (uint8_t)(opcode >> 8);
    cpu->memory[cpu->pc + 1] = (uint8_t)opcode;
    chip8_cycle(cpu);
}

static void test_init(void) {
    chip8 cpu;
    memset(&cpu, 0xFF, sizeof(cpu));

    chip8_init(&cpu);

    assert(cpu.pc == 0x200);
    assert(cpu.I == 0);
    assert(cpu.sp == 0);
    assert(cpu.delay_timer == 0);

    // Controllo azzeramento aree principali RAM
    assert(cpu.memory[0x000] == 0x00);
    assert(cpu.memory[0x200] == 0x00);
    assert(cpu.memory[0xFFF] == 0x00);

    // Check confini effettivi del fontset (0x50-0x9F)
    assert(cpu.memory[0x050] == 0xF0); // Primo byte del fontset: carattere '0'
    assert(cpu.memory[0x09F] == 0x80); // Ultimo byte del fontset: carattere 'F'

    chip8_init(NULL);
}

static void test_load_rom(void) {
    chip8 cpu;
    chip8_init(&cpu);

    const char *valid_file = "tmp_valid_rom.ch8";
    const uint8_t sample_rom[] = {0x00, 0xE0, 0x60, 0x0A, 0x12, 0x00};

    FILE *f = fopen(valid_file, "wb");
    assert(f != NULL);
    assert(fwrite(sample_rom, 1, sizeof(sample_rom), f) == sizeof(sample_rom));
    fclose(f);

    assert(chip8_load_rom(&cpu, valid_file) == 0);
    assert(memcmp(&cpu.memory[0x200], sample_rom, sizeof(sample_rom)) == 0);
    remove(valid_file);

    // File vuoto rifiutato
    const char *empty_file = "tmp_empty_rom.ch8";
    f = fopen(empty_file, "wb");
    assert(f != NULL);
    fclose(f);
    assert(chip8_load_rom(&cpu, empty_file) == -1);
    remove(empty_file);

    // ROM esattamente della dimensione massima (3584 byte) accettata
    const char *max_file = "tmp_max_rom.ch8";
    uint8_t max_buf[4096 - 0x200];
    memset(max_buf, 0xAB, sizeof(max_buf));
    f = fopen(max_file, "wb");
    assert(f != NULL);
    assert(fwrite(max_buf, 1, sizeof(max_buf), f) == sizeof(max_buf));
    fclose(f);
    assert(chip8_load_rom(&cpu, max_file) == 0);
    assert(cpu.memory[0xFFF] == 0xAB);
    remove(max_file);

    // ROM troppo grande (3585 byte) rifiutata
    const char *oversized_file = "tmp_oversized_rom.ch8";
    f = fopen(oversized_file, "wb");
    assert(f != NULL);
    assert(fwrite(max_buf, 1, sizeof(max_buf), f) == sizeof(max_buf));
    assert(fputc(0xCD, f) == 0xCD);
    fclose(f);
    assert(chip8_load_rom(&cpu, oversized_file) == -1);
    remove(oversized_file);

    assert(chip8_load_rom(&cpu, "rom_che_non_esiste.ch8") == -1);
    assert(chip8_load_rom(NULL, valid_file) == -1);
    assert(chip8_load_rom(&cpu, NULL) == -1);
}

static void test_flow_and_skips(void) {
    chip8 cpu;
    chip8_init(&cpu);

    // 0NNN ignorato (avanza solo PC di 2)
    run_opcode(&cpu, 0x0123);
    assert(cpu.pc == 0x202);

    // 1NNN: JP 0x300
    run_opcode(&cpu, 0x1300);
    assert(cpu.pc == 0x300);

    // 2NNN / 00EE: CALL 0x400 e RET
    run_opcode(&cpu, 0x2400);
    assert(cpu.pc == 0x400 && cpu.sp == 1 && cpu.stack[0] == 0x302);
    run_opcode(&cpu, 0x00EE);
    assert(cpu.pc == 0x302 && cpu.sp == 0);

    // 3XNN / 4XNN / 5XY0 / 9XY0
    cpu.V[1] = 0x42;
    cpu.V[2] = 0x42;
    cpu.V[3] = 0x99;

    cpu.pc = 0x200;
    run_opcode(&cpu, 0x3142); // V1 == 0x42 -> skip
    assert(cpu.pc == 0x204);

    run_opcode(&cpu, 0x4142); // V1 != 0x42 -> no skip
    assert(cpu.pc == 0x206);

    run_opcode(&cpu, 0x4100); // V1 != 0x00 -> skip
    assert(cpu.pc == 0x20A);

    run_opcode(&cpu, 0x5120); // V1 == V2 -> skip
    assert(cpu.pc == 0x20E);

    run_opcode(&cpu, 0x9130); // V1 != V3 -> skip
    assert(cpu.pc == 0x212);

    // BNNN: JP V0 + NNN (con wrap a 12 bit)
    cpu.V[0] = 0x10;
    run_opcode(&cpu, 0xBFFF);
    assert(cpu.pc == 0x000F);
}

static void test_alu_and_registers(void) {
    chip8 cpu;
    chip8_init(&cpu);

    run_opcode(&cpu, 0x6105); // LD V1, 5
    assert(cpu.V[1] == 5);

    cpu.V[1] = 250;
    run_opcode(&cpu, 0x710A); // ADD V1, 10 (wrap, VF intatto)
    assert(cpu.V[1] == 4 && cpu.V[0xF] == 0);

    cpu.V[2] = 0xAA;
    run_opcode(&cpu, 0x8120); // LD V1, V2
    assert(cpu.V[1] == 0xAA);

    cpu.V[1] = 0xF0;
    cpu.V[2] = 0x0F;
    run_opcode(&cpu, 0x8121); // OR
    assert(cpu.V[1] == 0xFF);

    cpu.V[1] = 0xF0;
    cpu.V[2] = 0x3C;
    run_opcode(&cpu, 0x8122); // AND
    assert(cpu.V[1] == 0x30);

    cpu.V[1] = 0xFF;
    cpu.V[2] = 0x0F;
    run_opcode(&cpu, 0x8123); // XOR
    assert(cpu.V[1] == 0xF0);

    cpu.V[1] = 200;
    cpu.V[2] = 100;
    run_opcode(&cpu, 0x8124); // ADD V1, V2 (carry)
    assert(cpu.V[1] == 44 && cpu.V[0xF] == 1);

    cpu.V[1] = 10;
    cpu.V[2] = 20;
    run_opcode(&cpu, 0x8125); // SUB V1, V2 (borrow -> VF=0)
    assert(cpu.V[1] == 246 && cpu.V[0xF] == 0);

    cpu.V[1] = 0x05;
    run_opcode(&cpu, 0x8106); // SHR V1 (LSB=1)
    assert(cpu.V[1] == 0x02 && cpu.V[0xF] == 1);

    cpu.V[1] = 10;
    cpu.V[2] = 25;
    run_opcode(&cpu, 0x8127); // SUBN V1, V2 (25 - 10, no borrow -> VF=1)
    assert(cpu.V[1] == 15 && cpu.V[0xF] == 1);

    cpu.V[1] = 0x81;
    run_opcode(&cpu, 0x810E); // SHL V1 (MSB=1)
    assert(cpu.V[1] == 0x02 && cpu.V[0xF] == 1);

    // ANNN e CXNN (mascheratura a 0 -> sempre 0)
    run_opcode(&cpu, 0xA345);
    assert(cpu.I == 0x345);
    cpu.V[4] = 0xFF;
    run_opcode(&cpu, 0xC400);
    assert(cpu.V[4] == 0x00);
}

static void test_display_and_draw(void) {
    chip8 cpu;
    chip8_init(&cpu);

    // FX29: sprite per cifra '0' a 0x50
    cpu.V[0] = 0x0;
    run_opcode(&cpu, 0xF029);
    assert(cpu.I == 0x50);

    // DXYN: disegna uno sprite 1 riga (0xF0 = 4 pixel accesi) a (2, 3)
    cpu.V[1] = 2;
    cpu.V[2] = 3;
    run_opcode(&cpu, 0xD121);
    assert(cpu.V[0xF] == 0);
    assert(cpu.display[3 * 64 + 2] == 1);
    assert(cpu.display[3 * 64 + 5] == 1);
    assert(cpu.display[3 * 64 + 6] == 0);

    // Ridisegnare sullo stesso punto spegne i pixel e segnala collisione (VF=1)
    run_opcode(&cpu, 0xD121);
    assert(cpu.V[0xF] == 1);
    assert(cpu.display[3 * 64 + 2] == 0);

    // Disegno con clipping sul bordo destro (x=62) e poi 00E0 CLS
    cpu.V[1] = 62;
    cpu.V[2] = 0;
    run_opcode(&cpu, 0xD121);
    assert(cpu.display[62] == 1 && cpu.display[63] == 1);
    assert(cpu.display[0] == 0); // nessun wrap orizzontale oltre il bordo destro

    run_opcode(&cpu, 0x00E0); // CLS
    assert(cpu.display[62] == 0 && cpu.display[63] == 0);
}

static void test_keypad_and_memory(void) {
    chip8 cpu;
    chip8_init(&cpu);

    // EX9E / EXA1
    cpu.V[0] = 0xA;
    cpu.keypad[0xA] = 1;
    cpu.pc = 0x200;
    run_opcode(&cpu, 0xE09E); // tasto premuto -> skip
    assert(cpu.pc == 0x204);

    run_opcode(&cpu, 0xE0A1); // tasto premuto -> no skip
    assert(cpu.pc == 0x206);

    cpu.keypad[0xA] = 0;
    run_opcode(&cpu, 0xE0A1); // tasto non premuto -> skip
    assert(cpu.pc == 0x20A);

    // FX0A: attesa tasto bloccante finché nessun tasto è premuto
    cpu.pc = 0x220;
    run_opcode(&cpu, 0xF50A);
    assert(cpu.pc == 0x220); // resta sull'istruzione FX0A

    cpu.keypad[0x3] = 1;
    cpu.keypad[0x7] = 1;
    run_opcode(&cpu, 0xF50A);
    assert(cpu.pc == 0x222 && cpu.V[5] == 0x3); // salva l'indice più basso premuto

    // FX1E, FX33, FX55, FX65
    cpu.I = 0x300;
    cpu.V[0] = 0x12;
    cpu.V[1] = 0x34;
    run_opcode(&cpu, 0xF155); // salva V0..V1
    assert(cpu.memory[0x300] == 0x12 && cpu.memory[0x301] == 0x34);
    assert(cpu.I == 0x302);

    cpu.V[0] = cpu.V[1] = 0;
    cpu.I = 0x300;
    run_opcode(&cpu, 0xF165); // carica V0..V1
    assert(cpu.V[0] == 0x12 && cpu.V[1] == 0x34);
    assert(cpu.I == 0x302);

    cpu.V[2] = 0x10;
    run_opcode(&cpu, 0xF21E); // ADD I, V2
    assert(cpu.I == 0x312);

    cpu.I = 0x400;
    cpu.V[3] = 231;
    run_opcode(&cpu, 0xF333); // BCD 231
    assert(cpu.memory[0x400] == 2 && cpu.memory[0x401] == 3 && cpu.memory[0x402] == 1);

    // Protezione fuori RAM per FX55/FX65
    cpu.I = 0xFFF;
    cpu.V[0] = 0x99;
    cpu.V[1] = 0x88;
    run_opcode(&cpu, 0xF155); // fuori range -> ignorato
    assert(cpu.I == 0xFFF);
}

static void test_timers_and_fx18(void) {
    chip8 cpu;
    chip8_init(&cpu);

    // FX15 e FX07 sul delay timer
    cpu.V[1] = 2;
    run_opcode(&cpu, 0xF115);
    assert(cpu.delay_timer == 2);

    run_opcode(&cpu, 0xF207);
    assert(cpu.V[2] == 2);

    // FX18 riconosciuto come no-op (audio e sound timer omessi per scelta)
    uint16_t pc_before = cpu.pc;
    cpu.V[3] = 0x20;
    run_opcode(&cpu, 0xF318);
    assert(cpu.pc == (uint16_t)(pc_before + 2));
    assert(cpu.delay_timer == 2);
    assert(cpu.V[3] == 0x20);

    // chip8_tick decrementa solo il delay timer fino a zero senza underflow
    chip8_tick(&cpu);
    assert(cpu.delay_timer == 1);

    chip8_tick(&cpu);
    assert(cpu.delay_timer == 0);

    chip8_tick(&cpu);
    assert(cpu.delay_timer == 0);

    chip8_tick(NULL); // un puntatore nullo non deve causare accessi invalidi
}

int main(void) {
    test_init();
    test_load_rom();
    test_flow_and_skips();
    test_alu_and_registers();
    test_display_and_draw();
    test_keypad_and_memory();
    test_timers_and_fx18();
    printf("Tutti i tests superati\n");
    return 0;
}
