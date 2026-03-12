#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <string>
#include "ROMAmount.h"
#include "publishers.h"

#define input_rom "Testing ROMs/pokemon.gb"
// #define input_rom "Testing ROMs/balls.txt"
using namespace std;

class ROMInfo {
  public:
	FILE* rom;
	uint32_t daROMSize = 0;

	void openROM() {
		rom = fopen(input_rom, "rb");
		if (rom == NULL)
			cout << "shit";
	}

	/* void nintendoLogo(int start, int end) {
		int dumpLength = end - start;
		char dump[dumpLength];

		fseek(rom, start, SEEK_SET);

		for (int i = 0; i != dumpLength; i++)
		// get the character and add it to the char array
		dump[i] = fgetc(rom);
	}
	*/

	void title() {
		uint16_t start = 0x0134, end = 0x0143;
		uint16_t dumpLength = end - start;
		char dump[dumpLength];

		// start reading the file from where the title is
		fseek(rom, start, SEEK_SET);

		// gets the bytes in that range and puts them to a string
		fgets(dump, dumpLength, rom);

		// print them bad boys
		printf("Title: %s\n", dump);
	}

	void publisher() {
		publisherInfo pubInfo;
		string pubName;

		// start reading the file from where we want it
		fseek(rom, 0x014B, SEEK_SET);

		// store character at that byte into a variable
		char c = fgetc(rom);

		pubName = pubInfo.getPubName(c);

		// if 014B is $33, we must refer to the new licensee codes
		if (pubName == "0") {
			char newCode[3];
			// start reading the file from where we want it
			fseek(rom, 0x0144, SEEK_SET);

			// gets the bytes in that range and puts them to a string
			fgets(newCode, 3, rom);

			// assign publisher name from new list to pubName
			pubName = pubInfo.getPubName(newCode);
		}
		cout << "Publisher: " << pubName << '\n';
	}

	void ROMSize() {
		ROMAmount variableName;

		// start reading the file from where we want it
		fseek(rom, 0x0148, SEEK_SET);

		// store character at that byte into a variable
		char c = fgetc(rom);

		// get the ROM size and number of ROM banks
		pair<int, int> sizeNBank = variableName.getROMSize(c);

		// store ROM size in bytes
		this->daROMSize = get<0>(sizeNBank);

		// print them bad boys
		printf("ROM Size: %d bytes\n", this->daROMSize);
		printf("Number of ROM banks: %d\n", get<1>(sizeNBank));
	}

	void getCartType() {
		cartType variableName;

		// start reading the file from where we want it
		fseek(rom, 0x0147, SEEK_SET);

		// store character at that byte into a variable
		char c = fgetc(rom);

		printf("Cartridge Type: %s\n", variableName.getType(c).c_str());
	}

	void headerChecksum() {
		uint8_t checksum = 0;
		uint16_t start = 0x0134, end = 0x014C;
		char yum;

		// start reading the file from where the title is
		fseek(rom, start, SEEK_SET);

		for (int i = start; i <= end; i++) {
			yum = fgetc(rom);
			checksum = checksum - yum - 1;
		}

		char match = fgetc(rom);

		printf("Header Checksum: 0x%X\n", checksum);
		printf("Header Checksum Verification: %s",
			   checksum == match ? "\u2713\n" : "\u274C\n");
	}

	void globalChecksum() {
		// char checksumBytes[3];
		uint16_t ROMByteSum = 0;
		char c;

		uint16_t start = 0x0, end = 0x014E;
		uint16_t dumpLength = end - start;
		char dump[dumpLength];

		// WE CAN FIND HOW BIG THE FILE IS BASED OFF THE ROM SIZE FROM the
		// ROMSize() function

		// put bytes 0x0-0x14E and 0x0150-EOF into a char array and then sum the
		// sum of the array

		// ensures we start at the start of the file
		rewind(rom);

		// filePos = ftell(rom);

		// while (filePos < daROMSize) {
		/*
		for (uint32_t i = 0; i < this->daROMSize + 1; i++) {
			// cout << "looking at byte " << i << endl;
			if (i == 0x14E) {
				// skip over $014E and $014F
				cout << "skipped" << endl;
				fseek(rom, 0x0150, SEEK_SET);
				i += 2;
				continue;
			}
			c = fgetc(rom);
			ROMByteSum += c;
			// filePos = ftell(rom);
		}
			*/

		fgets(dump, daROMSize, rom);

		dump[0x014E] = 0;
		dump[0x014F] = 0;

		int n = sizeof(dump) / sizeof(dump[0]);
		uint16_t balls = reduce(dump, dump + n, 0);

		

		// start reading the file from where we want it
		fseek(rom, 0x014E, SEEK_SET);
		c = fgetc(rom);

		uint16_t byte1, byte2;
		byte1 = c;

		c = fgetc(rom);
		byte2 = c;

		uint16_t checker = (byte1 << 16) | (byte2 << 8);

		printf("0x%X and 0x%X\n", byte1, byte2);

		printf("Global Checksum: 0x%u\n", ROMByteSum);
		printf("it should be 0x%X\n", checker);
	}

	void checksums() {
		headerChecksum();
		globalChecksum();
	}

	void closeROM() {
		fclose(rom);
	}
};