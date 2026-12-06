BYGGA
  Kräver kursens RISC-V-verktyg (riscv32-unknown-elf-gcc) och dtekv-tools.
  I projektmappen:
    make

  Ooptimerad version (för prestandamätning):
    make CFLAGS="-Wall -nostdlib -O0 -mabi=ilp32 -march=rv32imzicsr -fno-builtin"

KÖRA
  1. Anslut DTEK-V-kortet via USB och en skärm via VGA.
  2. Tryck KEY0 (reset).
  3. Från mappen dtekv-tools:
       ./dtekv-run <sökväg till projektet>/main.bin
SPELA
  SW9  starta / starta om (slå om switchen)
  SW0  gå vänster
  SW1  gå höger
  KEY1 hoppa
  7-segment: sekunder kvar. Lysdioder: insamlade mynt.

BENCHMARK (prestandaanalys)
  Ha SW8 nere när programmet laddas. Slå upp SW8 efter
  välkomstmeddelandet. Resultaten skrivs ut i terminalen