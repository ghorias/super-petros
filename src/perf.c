/* perf.c – läser processorns nio prestandaräknare (CSR).
   Författare: Kristian Gharios.*/
#include "game.h"
#include "../dtekv-lib.h"   /* print och print_dec, ligger i projektets rot */

/* csrr = läs ett CSR-register, csrw ... x0 = skriv 0 till det */
#define CSR_READ(name, var) asm volatile ("csrr %0, " #name : "=r"(var))
#define CSR_ZERO(name)      asm volatile ("csrw " #name ", x0")

/* Nollställer alla nio räknare, precis innan det vi vill mäta */
void perf_reset(void) {
  CSR_ZERO(mcycle);
  CSR_ZERO(minstret);
  CSR_ZERO(mhpmcounter3);
  CSR_ZERO(mhpmcounter4);
  CSR_ZERO(mhpmcounter5);
  CSR_ZERO(mhpmcounter6);
  CSR_ZERO(mhpmcounter7);
  CSR_ZERO(mhpmcounter8);
  CSR_ZERO(mhpmcounter9);
}

/* Läser alla nio räknare, direkt efter det vi mätt */
void perf_read(PerfCounters *pc) {
  CSR_READ(mcycle,       pc->cycles);        /* klockcykler */
  CSR_READ(minstret,     pc->instret);       /* utförda instruktioner */
  CSR_READ(mhpmcounter3, pc->mem_instr);     /* load/store-instruktioner */
  CSR_READ(mhpmcounter4, pc->icache_miss);   /* missar i instruktionscachen */
  CSR_READ(mhpmcounter5, pc->dcache_miss);   /* missar i datacachen */
  CSR_READ(mhpmcounter6, pc->icache_stall);  /* stopp p.g.a. I-cachemiss */
  CSR_READ(mhpmcounter7, pc->dcache_stall);  /* stopp p.g.a. D-cachemiss */
  CSR_READ(mhpmcounter8, pc->hazard_stall);  /* stopp p.g.a. datahazards */
  CSR_READ(mhpmcounter9, pc->alu_stall);     /* stopp p.g.a. division */
}

/* Lägger ihop en mätning i en summa, så vi kan summera 600 frames */
void perf_add(PerfCounters *sum, const PerfCounters *pc) {
  sum->cycles       += pc->cycles;
  sum->instret      += pc->instret;
  sum->mem_instr    += pc->mem_instr;
  sum->icache_miss  += pc->icache_miss;
  sum->dcache_miss  += pc->dcache_miss;
  sum->icache_stall += pc->icache_stall;
  sum->dcache_stall += pc->dcache_stall;
  sum->hazard_stall += pc->hazard_stall;
  sum->alu_stall    += pc->alu_stall;
}

static void print_line(char *name, unsigned int value) {
  print(name);
  print_dec(value);
  print("\n");
}

/* Skriver ut alla värden i terminalen, en rad per räknare */
void perf_print(char *label, const PerfCounters *pc) {
  print("\n=== ");
  print(label);
  print(" ===\n");
  print_line("cykler:         ", pc->cycles);
  print_line("instruktioner:  ", pc->instret);
  print_line("minnesinstr:    ", pc->mem_instr);
  print_line("I-cachemissar:  ", pc->icache_miss);
  print_line("D-cachemissar:  ", pc->dcache_miss);
  print_line("I-cachestall:   ", pc->icache_stall);
  print_line("D-cachestall:   ", pc->dcache_stall);
  print_line("hazardstall:    ", pc->hazard_stall);
  print_line("ALU-stall:      ", pc->alu_stall);
}