#include "publishers.h"
#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>
#include <typeinfo>
#include <variant>
#define input_rom "Testing ROMs/pocket.gb"
using namespace std;

class ROMInfo {
  public:
    FILE *rom;
    void openROM() {
        rom = fopen(input_rom, "rb");
        if (rom == NULL)
            cout << "shit";
    };

    /* void nintendoLogo(int start, int end) {
        int dumpLength = end - start;
        char dump[dumpLength];

        fseek(rom, start, SEEK_SET);

        for (int i = 0; i != dumpLength; i++)
        // get the character and add it to the char array
        dump[i] = fgetc(rom);
    }
    */

    void title(int start, int end) {
        int dumpLength = end - start;
        char dump[dumpLength];

        // start reading the file from where the title is
        fseek(rom, start, SEEK_SET);

        for (int i = 0; i != dumpLength; i++)
            // get the character and add it to the char array
            dump[i] = fgetc(rom);

        printf("Title: %s\n", dump);
    };

    void publisher() {
        publisherInfo pubInfo;
        char c;
        string pubName;

        // start reading the file from where we want it
        fseek(rom, 0x014B, SEEK_SET);

        // store character at that byte into a variable
        c = fgetc(rom);

        pubName = pubInfo.getPubName(c);

        // if 014B is $33, we must refer to the new licensee codes
        if (pubName == "0") {
            char c1, c2;
            // start reading the file from where we want it
            fseek(rom, 0x0144, SEEK_SET);

            // add 0x0144 to the newCode string
            c1 = fgetc(rom);
            // add 0x0145 to the newCode string
            c2 = fgetc(rom);

            // put those two ASCII characters into a string
            string newCode = {c1, c2};
            // assign publisher name from new list to pubName
            pubName = pubInfo.getPubName(newCode);
        }
        cout << "Publisher: " << pubName << '\n';
    };

    void closeROM() {
        fclose(rom);
    };
};