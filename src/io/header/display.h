#ifndef DISPLAY_H
#define DISPLAY_H

/* Warna hanya aktif jika stdout adalah terminal, sehingga output yang
   dialihkan ke file atau pipe tetap bersih dari kode ANSI */

typedef struct {
    const char *folder;
    int pageCount;
    int maxDepth;
    int textBlockCount;
    int checkDoneCount;
    int checkTodoCount;
    int tagCount;
    int tagUseCount;
    int linkCount;
    int nextPage;
    int nextBlock;
    int nextTag;
} JournalSummary;

void printBanner(void);

void printLoadSuccess(const JournalSummary *summary);

void printPrompt(void);

void printGoodbye(void);

#endif
