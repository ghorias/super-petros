BESKRIVNING
Vi har skapat ett spel som kallas för Super Petros, ett spel där huvudkaraktären är en “super rektangel”. För att klara
spelet bör man ta Super Petros genom en bana till en röd dörr, för att ta sig in i dörren måste Super Petros samla alla
mynt som gör dörren grön. Man kan förlora spelet genom att få slut på tid eller genom att falla mellan plattformarna,
vilket slutar med att få en helt röd skärm. Spelet spelas på en VGA-skärm med upplösningen 320×240 pixlar och
8 bitars färg. DTEK-V kortet är centralt för att spela spelet, den står för att köra programmet men också för att
kontrollera Petros och annat viktigt. Petros styrs åt vänster och höger med switch 0 och 1 och hoppar med KEY1.
Spelet startar om med switch 9 och switch 8 startar benchmarkläget. DTEK-V kortets lysdioder visar på antal mynt
samlade och 7-segment displayen visar på tid kvar att ta sig igenom banan.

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