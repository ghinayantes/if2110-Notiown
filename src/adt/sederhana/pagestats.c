#include "adt/header/sederhana/pagestats.h"

void createEmptyStats(PageStats *s) {
    s->pages = 0;
    s->blocks = 0;
    s->checklists = 0;
    s->checklistsDone = 0;
    s->depth = 0;
}

void createPageStats(PageStats *s) {
    createEmptyStats(s);
    s->pages = 1;
}

boolean addBlockToStats(PageStats *s, boolean isCheck, boolean isDone) {
    if (isDone && !isCheck) {
        return false;
    }
    s->blocks++;
    if (isCheck) {
        s->checklists++;
    }
    if (isDone) {
        s->checklistsDone++;
    }
    return true;
}

PageStats mergeStats(PageStats a, PageStats b) {
    PageStats hasil;
    hasil.pages = a.pages + b.pages;
    hasil.blocks = a.blocks + b.blocks;
    hasil.checklists = a.checklists + b.checklists;
    hasil.checklistsDone = a.checklistsDone + b.checklistsDone;
    hasil.depth = a.depth > b.depth ? a.depth : b.depth;
    return hasil;
}

PageStats liftStats(PageStats s) {
    s.depth++;
    return s;
}

int getStatsPages(const PageStats *s) {
    return s->pages;
}

int getStatsBlocks(const PageStats *s) {
    return s->blocks;
}

int getStatsChecklists(const PageStats *s) {
    return s->checklists;
}

int getStatsChecklistsDone(const PageStats *s) {
    return s->checklistsDone;
}

int getStatsDepth(const PageStats *s) {
    return s->depth;
}