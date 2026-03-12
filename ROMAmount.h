#include <cstdint>
#include <string>
#include <utility>

using namespace std;

class ROMAmount {
  public:
	pair<uint32_t, int> getROMSize(char c) {
		switch (c) {
			case 0x00:
				return {32768, 2};	// 32 KiB
			case 0x01:
				return {65536, 4};	// 64 KiB
			case 0x02:
				return {131072, 8};	 // 128 KiB
			case 0x03:
				return {262144, 16};  // 256 KiB
			case 0x04:
				return {524288, 32};  // 512 KiB
			case 0x05:
				return {1048576, 64};  // 1024 KiB
			case 0x06:
				return {2097152, 128};	// 2048 KiB
			case 0x07:
				return {4194304, 256};	// 4096 KiB
			case 0x08:
				return {8388608, 512};	// 8192 KiB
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