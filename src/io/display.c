#define _POSIX_C_SOURCE 200809L

#include "io/header/display.h"
#include "adt/header/sederhana/string.h"

#include <stdio.h>
#include <sys/stat.h>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define DIM "\033[2m"
#define CYAN "\033[36m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define MAGENTA "\033[35m"

#define BOX_WIDTH 54
#define LABEL_WIDTH 15
#define VALUE_WIDTH (BOX_WIDTH - LABEL_WIDTH - 3)

static const char *paint(const char *code) {
    static int useColor = -1;
    struct stat info;

    if (useColor == -1) {
        useColor = fstat(fileno(stdout), &info) == 0 && S_ISCHR(info.st_mode);
    }
    return useColor ? code : "";
}

void printBanner(void) {
    static const char *logo[] = {
        "  ▄▄▄▄▄▄▄▄▄▄▄  ",
        " █▀▀▀▀▀▀▀▀▀▀▀█▄",
        " █ ▀██▄   ▀█▀ █",
        " █  ██▀█▄  █  █",
        " █  ██  ▀█▄█  █",
        " █ ▄██▄   ▀█  █",
        " █▄▄▄▄▄▄▄▄▄▄▄▄█",
        "  ▀▀▀▀▀▀▀▀▀▀▀▀ "
    };
    static const char *title[] = {
        "███╗   ██╗ ██████╗ ████████╗██╗ ██████╗ ██╗    ██╗███╗   ██╗",
        "████╗  ██║██╔═══██╗╚══██╔══╝██║██╔═══██╗██║    ██║████╗  ██║",
        "██╔██╗ ██║██║   ██║   ██║   ██║██║   ██║██║ █╗ ██║██╔██╗ ██║",
        "██║╚██╗██║██║   ██║   ██║   ██║██║   ██║██║███╗██║██║╚██╗██║",
        "██║ ╚████║╚██████╔╝   ██║   ██║╚██████╔╝╚███╔███╔╝██║ ╚████║",
        "╚═╝  ╚═══╝ ╚═════╝    ╚═╝   ╚═╝ ╚═════╝  ╚══╝╚══╝ ╚═╝  ╚═══╝"
    };
    static const char *gradient[] = {
        "\033[38;5;51m", "\033[38;5;45m", "\033[38;5;39m",
        "\033[38;5;63m", "\033[38;5;129m", "\033[38;5;201m"
    };
    size_t i;

    printf("\n");
    for (i = 0; i < sizeof(logo) / sizeof(logo[0]); i++) {
        printf(" %s%s%s", paint(BOLD), logo[i], paint(RESET));
        if (i >= 1 && i <= 6) {
            printf("   %s%s%s%s", paint(BOLD), paint(gradient[i - 1]), title[i - 1], paint(RESET));
        }
        printf("\n");
    }
    printf("\n%s                     ~ jurnal anomali kampus Jatinangor ~%s\n\n",
           paint(DIM), paint(RESET));
}

static void printBorder(const char *left, const char *right, const char *title) {
    int titleLen = (title == NULL) ? 0 : strlength(title) + 2;
    int i;

    printf("%s%s─", paint(CYAN), left);
    if (title != NULL) printf(" %s%s%s%s ", paint(BOLD), title, paint(RESET), paint(CYAN));
    for (i = 1 + titleLen; i < BOX_WIDTH; i++) printf("─");
    printf("%s%s\n", right, paint(RESET));
}

static void printRow(const char *label, const char *value, const char *valueColor) {
    char shown[VALUE_WIDTH + 1];
    int length = strlength(value);

    if (length > VALUE_WIDTH) {
        snprintf(shown, sizeof(shown), "%.*s...", VALUE_WIDTH - 3, value);
    } else {
        snprintf(shown, sizeof(shown), "%s", value);
    }

    printf("%s│%s %s%-*s%s %s%-*s%s %s│%s\n",
           paint(CYAN), paint(RESET),
           paint(BOLD), LABEL_WIDTH, label, paint(RESET),
           paint(valueColor), VALUE_WIDTH, shown, paint(RESET),
           paint(CYAN), paint(RESET));
}

void printLoadSuccess(const JournalSummary *s) {
    char value[128];
    int checkTotal = s->checkDoneCount + s->checkTodoCount;
    int blockTotal = s->textBlockCount + checkTotal;

    printf("%s✔ Konfigurasi berhasil dimuat.%s\n\n", paint(GREEN), paint(RESET));
    printBorder("┌", "┐", "Ringkasan Jurnal");

    printRow("Folder", s->folder, YELLOW);

    if (s->pageCount == 0) {
        snprintf(value, sizeof(value), "belum ada halaman");
    } else {
        snprintf(value, sizeof(value), "%d halaman, kedalaman %d tingkat",
                 s->pageCount, s->maxDepth);
    }
    printRow("Halaman", value, "");

    if (blockTotal == 0) {
        snprintf(value, sizeof(value), "belum ada blok");
    } else {
        snprintf(value, sizeof(value), "%d blok (%d teks, %d checklist)",
                 blockTotal, s->textBlockCount, checkTotal);
    }
    printRow("Blok", value, "");

    if (checkTotal == 0) {
        snprintf(value, sizeof(value), "belum ada checklist");
    } else {
        snprintf(value, sizeof(value), "%d/%d selesai (%d%%), %d belum",
                 s->checkDoneCount, checkTotal,
                 s->checkDoneCount * 100 / checkTotal, s->checkTodoCount);
    }
    printRow("Progres", value, (checkTotal > 0 && s->checkTodoCount == 0) ? GREEN : "");

    if (s->tagCount == 0) {
        snprintf(value, sizeof(value), "belum ada tag");
    } else {
        snprintf(value, sizeof(value), "%d tag, terpasang %d kali",
                 s->tagCount, s->tagUseCount);
    }
    printRow("Tag", value, "");

    if (s->linkCount == 0) {
        snprintf(value, sizeof(value), "belum ada link");
    } else {
        snprintf(value, sizeof(value), "%d link antarhalaman", s->linkCount);
    }
    printRow("Link", value, "");

    snprintf(value, sizeof(value), "P%d, B%d, T%d", s->nextPage, s->nextBlock, s->nextTag);
    printRow("ID berikutnya", value, DIM);

    printBorder("└", "┘", NULL);
    printf("\nKetik %sHELP;%s untuk melihat daftar perintah.\n\n", paint(BOLD), paint(RESET));
}

void printPrompt(void) {
    printf("%s%snotiown >%s ", paint(BOLD), paint(MAGENTA), paint(RESET));
    fflush(stdout);
}

void printGoodbye(void) {
    printf("\n%sSampai jumpa!%s\n", paint(CYAN), paint(RESET));
}
