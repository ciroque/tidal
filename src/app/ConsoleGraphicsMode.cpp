//
// Created by ciroque on 2026-12-27.
//

#include "ConsoleGraphicsMode.h"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>

#include <fcntl.h>
#include <linux/kd.h>
#include <sys/ioctl.h>
#include <unistd.h>

int ConsoleGraphicsMode::ttyFd = -1;

bool ConsoleGraphicsMode::Enter(const std::string& ttyPath) {
    if (ttyFd >= 0) {
        return true;
    }

    int fd = open(ttyPath.c_str(), O_RDWR | O_NOCTTY | O_CLOEXEC);
    if (fd < 0) {
        std::cerr << "ConsoleGraphicsMode: cannot open " << ttyPath << ": " << std::strerror(errno)
                  << "; console text may overwrite the display" << std::endl;
        return false;
    }

    if (ioctl(fd, KDSETMODE, KD_GRAPHICS) < 0) {
        std::cerr << "ConsoleGraphicsMode: cannot switch " << ttyPath << " to graphics mode: "
                  << std::strerror(errno) << "; console text may overwrite the display" << std::endl;
        close(fd);
        return false;
    }

    ttyFd = fd;
    std::atexit(Restore);
    std::cout << "ConsoleGraphicsMode: " << ttyPath << " switched to graphics mode" << std::endl;
    return true;
}

void ConsoleGraphicsMode::Restore() {
    if (ttyFd < 0) {
        return;
    }

    ioctl(ttyFd, KDSETMODE, KD_TEXT);
    close(ttyFd);
    ttyFd = -1;
}
