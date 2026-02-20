#include <cstdio>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>

#define input_rom "Testing ROMs/tetris.gb"
// #define input_rom "Testing ROMs/pokemon red.gb"

using namespace std;

void openROM();
void title(int start, int end);
void nintendoLogo(int start, int end);
void publisher();
void closeROM();

FILE *rom;

int main() {
    openROM();

    fseek(rom, 1, 0x33);
    cout << fgetc(rom) << '\n';

    // nintendoLogo(0x0104, 0x0133);
    title(0x0134, 0x0143);
    closeROM();

    return 0;
}

void openROM() {
    rom = fopen(input_rom, "rb");
    if (rom == NULL)
        cout << "shit";
}

void nintendoLogo(int start, int end) {
    int dumpLength = end - start;
    char dump[dumpLength];

    fseek(rom, start, SEEK_SET);

    for (int i = 0; i != dumpLength; i++)
        // get the character and add it to the char array
        dump[i] = fgetc(rom);
}

void title(int start, int end) {
    int dumpLength = end - start;
    char dump[dumpLength];

    // start reading the file from where the title is
    fseek(rom, start, SEEK_SET);

    for (int i = 0; i != dumpLength; i++)
        // get the character and add it to the char array
        dump[i] = fgetc(rom);

    printf("Title: %s\n", dump);
}

void closeROM() {
    fclose(rom);
}
