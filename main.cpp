#include "ROMInfo.h"
#include <cstdio>
#include <stdlib.h>

using namespace std;
ROMInfo computer;

// void openROM();
// void title(int start, int end);
// void nintendoLogo(int start, int end);
// void publisher();
// void closeROM();

int main() {
    computer.openROM();
    // computer.nintendoLogo(0x0104, 0x0133);
    computer.title(0x0134, 0x0143);
    computer.publisher();
    computer.closeROM();

    return 0;
}
