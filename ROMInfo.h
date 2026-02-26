#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include "ROMAmount.h"
#include "publishers.h"

#define input_rom "Testing ROMs/tetris.gb"

using namespace std;

class ROMInfo {
  public:
	FILE* rom;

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

		// print them bad boys
		printf("ROM Size: %d KiB\n", (get<0>(sizeNBank)));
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
		int ROMByteSum = 0;
		char c;
		long filePos = 0;

		// find end of file and assign its location to an int
		fseek(rom, SEEK_END - 1, SEEK_SET);
		long eof = 32768;

		// ensures we start at the start of the file
		rewind(rom);

		filePos = ftell(rom);

		while (filePos < eof) {
			if (filePos == 0x14E) {
				filePos += 2;
				continue;
			}
			c = fgetc(rom);
			ROMByteSum += c;
			filePos = ftell(rom);
		}

		// start reading the file from where we want it
		fseek(rom, 0x014E, SEEK_SET);

		printf("Global Checksum: 0x%X", ROMByteSum);
	}

	void checksums() {
		headerChecksum();
		globalChecksum();
	}

	void closeROM() {
		fclose(rom);
	}
};