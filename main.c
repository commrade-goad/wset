#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

static inline int parse_dword(const char *s, DWORD *out) {
    char *end = NULL;
    errno = 0;
    unsigned long val = strtoul(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || val > 0xFFFFFFFFUL) {
        return 0;
    }
    *out = (DWORD)val;
    return 1;
}

int main(int argc, char **argv) {
    FILTERKEYS fk;
    ZeroMemory(&fk, sizeof(fk));
    fk.cbSize = sizeof(fk);

    if (argc == 1) {
        /* Disable FilterKeys to restore standard Windows keyboard repeat */
        fk.dwFlags = FKF_AVAILABLE;
    } else if (argc == 3) {
        DWORD delay_ms = 0;
        DWORD repeat_per_ms = 0;
        if (!parse_dword(argv[1], &delay_ms) || !parse_dword(argv[2], &repeat_per_ms)) {
            fprintf(stderr, "Invalid numbers. Usage: keyrate <delay_ms> <repeat_per_ms>\n");
            return 1;
        }
        fk.dwFlags = FKF_FILTERKEYSON | FKF_AVAILABLE;
        fk.iWaitMSec = 0;
        fk.iDelayMSec = delay_ms;
        fk.iRepeatMSec = 1000 / repeat_per_ms;
        fk.iBounceMSec = 0;
    } else {
        fprintf(stderr,
                "Usage:\n"
                "  keyrate <delay_ms> <repeat_per_ms>   (e.g., keyrate 250 29)\n"
                "  keyrate                          (disable FilterKeys)\n");
        return 1;
    }

    if (!SystemParametersInfoA(SPI_SETFILTERKEYS, sizeof(fk), &fk, SPIF_SENDCHANGE)) {
        fprintf(stderr, "SystemParametersInfo(SPI_SETFILTERKEYS) failed: %lu\n", GetLastError());
        return 1;
    }

    if (argc == 1) {
        printf("FilterKeys disabled.\n");
    } else {
        printf("Set delay=%lu ms, repeat=%lu ms\n", (unsigned long)fk.iDelayMSec, (unsigned long)fk.iRepeatMSec);
    }
    return 0;
}
