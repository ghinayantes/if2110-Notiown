#include "fitur/header/save.h"
#include "adt/header/sederhana/idcounter.h"
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#define SAVE_PATH_SIZE 1024
#define SAVE_FILE_COUNT 6

boolean writeWorkspaceCSV(FILE *file, const Workspace *workspace) {
    const IDCounter *counter;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    counter = &workspace->counter;

    if (fprintf(file,
                "schema_version,next_page_id,next_block_id,next_tag_id\n") < 0) {
        return false;
    }

    if (fprintf(file, "%d,%d,%d,%d\n",
                getSchemaVersion(counter),
                getNextPage(counter),
                getNextBlock(counter),
                getNextTag(counter)) < 0) {
        return false;
    }

    return true;
}

static boolean writeQuotedCSV(FILE *file, const char *text) {
    const char *p;

    if (file == NULL || text == NULL) {
        return false;
    }

    if (fputc('"', file) == EOF) {
        return false;
    }

    for (p = text; *p != '\0'; p++) {
        if (*p == '"' && fputc('"', file) == EOF) {
            return false;
        }

        if (fputc(*p, file) == EOF) {
            return false;
        }
    }

    return fputc('"', file) != EOF;
}

boolean writePagesCSV(FILE *file, const Workspace *workspace) {
    const PageEntry *entry;
    const Page *page;
    ID pageId, parentId;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    if (fprintf(file, "page_id,parent_id,title\n") < 0) {
        return false;
    }

    for (entry = workspace->pageStorage;
         entry != NULL;
         entry = entry->next) {

        page = &entry->data;
        pageId = getPageId(page);
        parentId = getParentId(page);

        if (fprintf(file, "P%d,P%d,",
                    pageId.angka, parentId.angka) < 0) {
            return false;
        }

        if (!writeQuotedCSV(file, getPageTitle(page))) {
            return false;
        }

        if (fputc('\n', file) == EOF) {
            return false;
        }
    }

    return true;
}

boolean writeBlocksCSV(FILE *file, const Workspace *workspace) {
    const PageBlocks *pageBlocks;
    const LinkedListNode *node;
    const Block *block;
    ID blockId, pageId;
    int position;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    if (fprintf(file,
                "block_id,page_id,position,type,text,checked\n") < 0) {
        return false;
    }

    for (pageBlocks = workspace->pageBlocks;
         pageBlocks != NULL;
         pageBlocks = pageBlocks->next) {

        position = 1;

        for (node = pageBlocks->blocks.first;
             node != NULL;
             node = node->next) {

            block = node->block;
            blockId = getBlockId(block);
            pageId = getBlockPageId(block);

            if (fprintf(file, "B%d,P%d,%d,%s,",
                        blockId.angka,
                        pageId.angka,
                        position,
                        isCheckBlock(block) ? "CHECK" : "TEXT") < 0) {
                return false;
            }

            if (!writeQuotedCSV(file, getBlockText(block))) {
                return false;
            }

            if (fprintf(file, ",%d\n",
                        isBlockChecked(block) ? 1 : 0) < 0) {
                return false;
            }

            position++;
        }
    }

    return true;
}

boolean writeTagsCSV(FILE *file, const Workspace *workspace) {
    const Tag *tag;
    int i;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    if (fprintf(file, "tag_id,name\n") < 0) {
        return false;
    }

    for (i = 0; i < tagCount(&workspace->tags); i++) {
        tag = getTagAt(&workspace->tags, i);

        if (fprintf(file, "T%d,", getTagId(tag).angka) < 0) {
            return false;
        }

        if (!writeQuotedCSV(file, getTagName(tag))) {
            return false;
        }

        if (fputc('\n', file) == EOF) {
            return false;
        }
    }

    return true;
}

boolean writeLinksCSV(FILE *file, const Workspace *workspace) {
    const GraphVertex *vertex;
    const GraphEdge *edge;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    if (fprintf(file, "source_id,target_id\n") < 0) {
        return false;
    }

    for (vertex = firstVertex(workspace->links);
         vertex != NULL;
         vertex = nextVertex(vertex)) {

        for (edge = firstEdge(vertex);
             edge != NULL;
             edge = nextEdge(edge)) {

            if (fprintf(file, "P%d,P%d\n",
                        vertexId(vertex),
                        edgeTargetId(edge)) < 0) {
                return false;
            }
        }
    }

    return true;
}

boolean writePageTagsCSV(FILE *file, const Workspace *workspace) {
    const Multilist *relations;
    const MultilistPage *page;
    const MultilistRelation *relation;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    relations = &workspace->tags.relations;

    if (fprintf(file, "page_id,tag_id\n") < 0) {
        return false;
    }

    for (page = getFirstPageHeader(relations);
         page != NULL;
         page = getNextPageHeader(page)) {

        for (relation = getFirstRelationOfPage(page);
             relation != NULL;
             relation = getNextRelationInPage(relation)) {

            if (fprintf(file, "P%d,T%d\n",
                        getRelationPageId(relation).angka,
                        getRelationTagId(relation).angka) < 0) {
                return false;
            }
        }
    }

    return true;
}

typedef boolean (*CSVWriter)(FILE *, const Workspace *);

static const char *SAVE_FILES[SAVE_FILE_COUNT] = {
    "workspace.csv",
    "pages.csv",
    "blocks.csv",
    "tags.csv",
    "links.csv",
    "page_tags.csv"
};

static const CSVWriter SAVE_WRITERS[SAVE_FILE_COUNT] = {
    writeWorkspaceCSV,
    writePagesCSV,
    writeBlocksCSV,
    writeTagsCSV,
    writeLinksCSV,
    writePageTagsCSV
};

static boolean buildSavePath(char *result, const char *folder,
                             const char *filename) {
    int length = snprintf(result, SAVE_PATH_SIZE,
                          "%s/%s", folder, filename);

    return length >= 0 && length < SAVE_PATH_SIZE;
}

static void cleanupSaveFolder(const char *path, int createdCount) {
    char filename[SAVE_PATH_SIZE];
    int i;

    for (i = 0; i < createdCount; i++) {
        if (buildSavePath(filename, path, SAVE_FILES[i])) {
            remove(filename);
        }
    }

    rmdir(path);
}

boolean saveWorkspaceToFolder(const char *path, Workspace *workspace) {
    char filename[SAVE_PATH_SIZE];
    struct stat info;
    FILE *file;
    int i;
    int createdCount = 0;
    boolean success;
    boolean newFolder = false;

    if (path == NULL || workspace == NULL || path[0] == '\0') {
        return false;
    }

    if (mkdir(path, 0700) == 0) {
        newFolder = true;
    } else {
        if (errno != EEXIST ||
            stat(path, &info) != 0 ||
            !S_ISDIR(info.st_mode)) {
            return false;
        }
    }

    for (i = 0; i < SAVE_FILE_COUNT; i++) {
        if (!buildSavePath(filename, path, SAVE_FILES[i])) {
            if (newFolder) {
                cleanupSaveFolder(path, createdCount);
            }
            return false;
        }

        file = fopen(filename, "w");
        if (file == NULL) {
            if (newFolder) {
                cleanupSaveFolder(path, createdCount);
            }
            return false;
        }

        if (newFolder) {
            createdCount++;
        }

        success = SAVE_WRITERS[i](file, workspace);

        if (fclose(file) != 0) {
            success = false;
        }

        if (!success) {
            if (newFolder) {
                cleanupSaveFolder(path, createdCount);
            }
            return false;
        }
    }

    workspace->dirty = false;
    return true;
}
