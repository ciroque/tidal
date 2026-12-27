//
// Created by ciroque on 2026-12-27.
//

#ifndef TIDAL_CONSOLEGRAPHICSMODE_H
#define TIDAL_CONSOLEGRAPHICSMODE_H

#include <string>

// tidal draws straight into the framebuffer, which the kernel's text console (fbcon) also draws on.
// Putting the display's virtual terminal into KD_GRAPHICS mode stops the kernel from rendering
// any text there (tidal's own output, kernel and network messages, the login prompt, the cursor),
// so only tidal's pixels are shown. The terminal is put back into KD_TEXT mode when tidal exits.
class ConsoleGraphicsMode {
public:
    // Returns false, after logging why, if the terminal can't be opened or switched;
    // tidal still runs, but console text may overwrite the display.
    static bool Enter(const std::string& ttyPath);

    // Restores text mode. Safe to call more than once; also registered with atexit by Enter.
    static void Restore();

private:
    static int ttyFd;
};

#endif //TIDAL_CONSOLEGRAPHICSMODE_H
