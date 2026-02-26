#include <string>
#include <utility>

using namespace std;

class ROMAmount {
  public:
	pair<int, int> getROMSize(char c) {
		switch (c) {
			case 0x00:
				return {32, 2};
			case 0x01:
				return {64, 4};
			case 0x02:
				return {128, 8};
			case 0x03:
				return {256, 16};
			case 0x04:
				return {512, 32};
			case 0x05:
				return {1024, 64};
			case 0x06:
				return {2048, 128};
			case 0x07:
				return {4096, 256};
			case 0x08:
				return {8192, 512};
		}
		return {0, 0};
	}
};

class cartType {
  public:
	string getType(char c) {
		switch (c) {
			case 0x00:
				return "ROM ONLY";
			case 0x01:
				return "MBC1";
			case 0x02:
				return "MBC1+RAM";
			case 0x03:
				return "MBC1+RAM+BATTERY";
			case 0x05:
				return "MBC2";
			case 0x06:
				return "MBC2+BATTERY";
			case 0x08:
				return "ROM+RAM";
			case 0x09:
				return "ROM+RAM+BATTERY";
			case 0x0B:
				return "MMM01";
			case 0x0C:
				return "MMM01+RAM";
			case 0x0D:
				return "MMM01+RAM+BATTERY";
			case 0x0F:
				return "MBC3+TIMER+BATTERY";
			case 0x10:
				return "MBC3+TIMER+RAM+BATTERY";
			case 0x11:
				return "MBC3";
			case 0x12:
				return "MBC3+RAM";
			case 0x13:
				return "MBC3+RAM+BATTERY";
			case 0x19:
				return "MBC5";
			case 0x1A:
				return "MBC5+RAM";
			case 0x1B:
				return "MBC5+RAM+BATTERY";
			case 0x1C:
				return "MBC5+RUMBLE";
			case 0x1D:
				return "MBC5+RUMBLE+RAM";
			case 0x1E:
				return "MBC5+RUMBLE+RAM+BATTERY";
			case 0x20:
				return "MBC6";
			case 0x22:
				return "MBC7+SENSOR+RUMBLE+RAM+BATTERY";
			case -4:
				return "POCKET CAMERA";
			case -3:
				return "BANDAI TAMA5";
			case -2:
				return "HuC3";
			case -1:
				return "HuC1+RAM+BATTERY";
		}
		return "Unknown";
	}
};