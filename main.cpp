#include "ROMInfo.h"

using namespace std;

ROMInfo com;

int main() {
	com.openROM();
	com.title();
	com.publisher();
	com.ROMSize();
	com.getCartType();
	com.checksums();
	com.closeROM();

	return 67;
}
