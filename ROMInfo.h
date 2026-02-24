#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>
#include "ROMAmount.h"
#include "publishers.h"

#define input_rom "Testing ROMs/pocket.gb"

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
		int start = 0x0134, end = 0x0143;
		int dumpLength = end - start;
		char dump[dumpLength];

		// start reading the file from where the title is
		fseek(rom, start, SEEK_SET);

		for (int i = 0; i != dumpLength; i++)
			// get the character and add it to the char array
			dump[i] = fgetc(rom);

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

	void closeROM() {
		fclose(rom);
	}
};