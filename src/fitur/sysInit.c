#include "fitur/header/sysInit.h"
#include "adt/header/mesin/mesinkarakter.h"
#include "adt/header/sederhana/string.h"
#include "adt/header/sederhana/id.h"
#include "io/header/display.h"
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>

#define MAX_PATH 512

boolean isFolderFound(const char *path) {
    struct stat info;

    if (path == NULL || stat(path, &info) != 0) {
        return false;
    }

    return S_ISDIR(info.st_mode);
}

boolean isConfigComplete(const char *path) {
    const char *files[] = {
        "workspace.csv",
        "pages.csv",
        "blocks.csv",
        "links.csv",
        "tags.csv",
        "page_tags.csv"
    };

    char fullPath[MAX_PATH];
    int i;
    int length;
    FILE *file;

    if (!isFolderFound(path)) {
        return false;
    }

    for (i = 0; i < 6; i++) {
        length = snprintf(fullPath, sizeof(fullPath),
                          "%s/%s", path, files[i]);

        if (length < 0 || length >= (int)sizeof(fullPath)) {
            return false;
        }

        file = fopen(fullPath, "r");

        if (file == NULL) {
            return false;
        }

        fclose(file);
    }

    return true;
}

boolean readConfigPath(char *path) {
    int length = 0;
    boolean overflow = false;

    if (path == NULL) {
        return false;
    }

    START();

    while (currentChar == '\n' || currentChar == '\r') {
        START();
    }

    while (!EOP) {
        if (currentChar == '\n' || currentChar == '\r') {
            path[0] = '\0';
            return false;
        }

        if (length < MAX_CONFIG_PATH - 1) {
            path[length++] = (char)currentChar;
        } else {
            overflow = true;
        }

        ADV();
    }

    path[length] = '\0';

    if (currentChar != MARK) {
        return false;
    }
    if (!FINISHLINE()) {
        return false;
    }

    if (length == 0 || overflow) {
        return false;
    }


    return true;
}


boolean loadWorkspaceCounterStream(
    FILE *file,
    Workspace *workspace
) {
    const char *headers[4] = {
        "schema_version",
        "next_page_id",
        "next_block_id",
        "next_tag_id"
    };

    CSVField field;
    CSVStatus status;
    int values[4];
    int i;
    IDCounter tempCounter;
    boolean valid = true;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    STARTFILE(file);

    for (i = 0; i < 4 && valid; i++) {
        status = READCSVFIELD(&field);

        if (!strequal(field.contents, headers[i]) ||
            (i < 3 && status != CSV_COMMA) ||
            (i == 3 && status != CSV_EOL &&
             status != CSV_EOF)) {
            valid = false;
        }
    }

    for (i = 0; i < 4 && valid; i++) {
        status = READCSVFIELD(&field);

        if ((i < 3 && status != CSV_COMMA) ||
            (i == 3 && status != CSV_EOL &&
             status != CSV_EOF) ||
            !strtoint(field.contents, &values[i])) {
            valid = false;
        }
    }

    if (valid && !EOP) {
        valid = false;
    }

    if (valid) {
        valid = createCounter(
            values[0], values[1],
            values[2], values[3],
            &tempCounter
        );
    }

    if (!valid) {
        return false;
    }

    workspace->counter = tempCounter;
    return true;
}

boolean loadWorkspaceCounter(
    const char *path,
    Workspace *workspace
) {
    char fullPath[MAX_CONFIG_PATH];
    FILE *file;
    int length;
    boolean valid;

    if (path == NULL || workspace == NULL) {
        return false;
    }

    length = snprintf(
        fullPath, sizeof(fullPath),
        "%s/workspace.csv", path
    );

    if (length < 0 ||
        length >= (int)sizeof(fullPath)) {
        return false;
    }

    file = fopen(fullPath, "r");

    if (file == NULL) {
        return false;
    }

    valid = loadWorkspaceCounterStream(
        file, workspace
    );

    if (fclose(file) != 0) {
        valid = false;
    }

    return valid;
}


typedef struct PendingPage {
    Page page;
    struct PendingPage *next;
} PendingPage;

static void clearPendingPages(PendingPage *head) {
    while (head != NULL) {
        PendingPage *next = head->next;
        free(head);
        head = next;
    }
}

static boolean readPageField(CSVField *field,
                             CSVStatus expected,
                             boolean last) {
    CSVStatus status = READCSVFIELD(field);

    if (!last) {
        return status == expected;
    }

    return status == CSV_EOL || status == CSV_EOF;
}

boolean loadWorkspacePages(const char *path, Workspace *workspace) {
    return loadWorkspacePagesDetailed(path, workspace, NULL);
}

boolean loadWorkspacePagesStream(
    FILE *file,
    Workspace *workspace,
    LoadStatus *status
) {
    CSVField field;
    CSVField idField, parentField, titleField;
    CSVStatus csvstatus;
    PendingPage *pending = NULL;
    PendingPage *node;
    PendingPage **link;
    ID pageId, parentId;
    Page page;
    int remaining = 0;
    int inserted;
    boolean valid = true;
    LoadStatus result = LOAD_PAGES_ERROR;

    if (file == NULL || workspace == NULL) {
        if (status != NULL) {
            *status = LOAD_INVALID_ARGUMENT;
        }
        return false;
    }

    STARTFILE(file);

    valid = readPageField(&field, CSV_COMMA, false) &&
            strequal(field.contents, "page_id");

    if (valid) {
        valid = readPageField(&field, CSV_COMMA, false) &&
                strequal(field.contents, "parent_id");
    }

    if (valid) {
        valid = readPageField(&field, CSV_EOL, true) &&
                strequal(field.contents, "title");
    }

    while (valid && !EOP) {
        csvstatus = READCSVFIELD(&idField);
        if (csvstatus != CSV_COMMA) {
            valid = false;
            break;
        }

        csvstatus = READCSVFIELD(&parentField);
        if (csvstatus != CSV_COMMA) {
            valid = false;
            break;
        }

        csvstatus = READCSVFIELD(&titleField);
        if ((csvstatus != CSV_EOL && csvstatus != CSV_EOF) || !titleField.quoted) {
            valid = false;
            break;
        }

        if (!parseID(idField.contents, &pageId) ||
            !parseID(parentField.contents, &parentId) ||
            !createPage(pageId, parentId,
                        titleField.contents, &page) ||
            !isIDBelowCounter(&workspace->counter, pageId)) {
            valid = false;
            break;
        }

        node = malloc(sizeof(PendingPage));
        if (node == NULL) {
            valid = false;
            break;
        }

        node->page = page;
        node->next = pending;
        pending = node;
        remaining++;
    }

    while (valid && remaining > 0) {
        inserted = 0;
        link = &pending;

        while (*link != NULL) {
            node = *link;

            if (findNode(workspace->pages,
                         node->page.parentId.angka) != NULL) {

                if (!workspaceAddPage(workspace, node->page)) {
                    valid = false;
                    break;
                }

                *link = node->next;
                free(node);
                remaining--;
                inserted++;
            } else {
                link = &node->next;
            }
        }

        if (valid && inserted == 0 && remaining > 0) {
            result = LOAD_PAGE_RELATION_ERROR;
            valid = false;
        }
    }

    clearPendingPages(pending);

    if (status != NULL) {
        *status = valid ? LOAD_OK : result;
    }

    return valid;
}

boolean loadWorkspacePagesDetailed(
    const char *path,
    Workspace *workspace,
    LoadStatus *status
) {
    char fullPath[MAX_CONFIG_PATH];
    FILE *file;
    int length;
    boolean valid;

    if (path == NULL || workspace == NULL) {
        if (status != NULL) {
            *status = LOAD_INVALID_ARGUMENT;
        }
        return false;
    }

    length = snprintf(
        fullPath,
        sizeof(fullPath),
        "%s/pages.csv",
        path
    );

    if (length < 0 || length >= (int)sizeof(fullPath)) {
        return false;
    }

    file = fopen(fullPath, "r");
    if (file == NULL) {
        return false;
    }

    valid = loadWorkspacePagesStream(
        file, workspace, status
    );

    if (fclose(file) != 0) {
        valid = false;
        if (status != NULL) {
            *status = LOAD_PAGES_ERROR;
        }
    }

    return valid;
}

typedef boolean (*CSVRecordHandler)(CSVField fields[],
                                    void *context);


static boolean readCSVRecordsStream(
    FILE *file,
    const char *headers[],
    int columnCount,
    CSVRecordHandler handler,
    void *context
) {
    CSVField fields[6];
    CSVStatus status;
    int i;
    boolean valid = true;

    if (file == NULL || headers == NULL ||
        handler == NULL ||
        columnCount < 1 || columnCount > 6) {
        return false;
    }

    STARTFILE(file);

    for (i = 0; i < columnCount && valid; i++) {
        status = READCSVFIELD(&fields[i]);

        if (!strequal(fields[i].contents, headers[i])) {
            valid = false;
        } else if (i < columnCount - 1) {
            valid = (status == CSV_COMMA);
        } else {
            valid = (status == CSV_EOL ||
                     status == CSV_EOF);
        }
    }

    while (valid && !EOP) {
        for (i = 0; i < columnCount && valid; i++) {
            status = READCSVFIELD(&fields[i]);

            if (i < columnCount - 1) {
                valid = (status == CSV_COMMA);
            } else {
                valid = (status == CSV_EOL ||
                         status == CSV_EOF);
            }
        }

        if (valid) {
            valid = handler(fields, context);
        }
    }

    return valid;
}

static boolean readCSVRecords(
    const char *path,
    const char *filename,
    const char *headers[],
    int columnCount,
    CSVRecordHandler handler,
    void *context
) {
    char fullPath[MAX_CONFIG_PATH];
    FILE *file;
    int length;
    boolean valid;

    if (path == NULL || filename == NULL ||
        headers == NULL || handler == NULL ||
        columnCount < 1 || columnCount > 6) {
        return false;
    }

    length = snprintf(fullPath, sizeof(fullPath),
                      "%s/%s", path, filename);

    if (length < 0 || length >= (int)sizeof(fullPath)) {
        return false;
    }

    file = fopen(fullPath, "r");
    if (file == NULL) {
        return false;
    }

    valid = readCSVRecordsStream(
        file, headers, columnCount, handler, context
    );

    if (fclose(file) != 0) {
        valid = false;
    }

    return valid;
}


static boolean processTag(CSVField fields[], void *context) {
    Workspace *workspace = (Workspace *)context;
    ID tagId;

    if (!fields[1].quoted) {
        return false;
    }

    if (!parseID(fields[0].contents, &tagId) ||
        !isIDBelowCounter(&workspace->counter, tagId)) {
        return false;
    }

    return restoreTag(&workspace->tags, tagId, fields[1].contents) == TAG_OK;
}

boolean loadWorkspaceTags(const char *path, Workspace *workspace) {
    const char *headers[] = {"tag_id", "name"};

    if (workspace == NULL) {
        return false;
    }

    return readCSVRecords(path, "tags.csv",
                          headers, 2, processTag, workspace);
}

static boolean processLink(CSVField fields[], void *context) {
    Workspace *workspace = (Workspace *)context;
    ID source, target;

    if (!parseID(fields[0].contents, &source) ||
        !parseID(fields[1].contents, &target)) {
        return false;
    }

    if (source.prefix != 'P' || target.prefix != 'P' ||
        source.angka <= 0 || target.angka <= 0) {
        return false;
    }

    return addEdge(&workspace->links,
                   source.angka, target.angka);
}

boolean loadWorkspaceLinks(const char *path, Workspace *workspace) {
    const char *headers[] = {"source_id", "target_id"};

    if (workspace == NULL) {
        return false;
    }

    return readCSVRecords(path, "links.csv",
                          headers, 2, processLink, workspace);
}

static boolean processPageTag(CSVField fields[], void *context) {
    Workspace *workspace = (Workspace *)context;
    ID pageId, tagId;

    if (!parseID(fields[0].contents, &pageId) ||
        !parseID(fields[1].contents, &tagId)) {
        return false;
    }

    return attachTag(&workspace->tags, &workspace->pages,
                     pageId, tagId) == TAG_OK;
}

boolean loadWorkspacePageTags(
    const char *path,
    Workspace *workspace
) {
    const char *headers[] = {"page_id", "tag_id"};

    if (workspace == NULL) {
        return false;
    }

    return readCSVRecords(path, "page_tags.csv",
                          headers, 2,
                          processPageTag, workspace);
}

typedef struct PendingBlock {
    Block block;
    int position;
    struct PendingBlock *next;
} PendingBlock;

typedef struct {
    Workspace *workspace;
    PendingBlock *pending;
} BlockLoadContext;

static void clearPendingBlocks(PendingBlock *head) {
    while (head != NULL) {
        PendingBlock *next = head->next;
        free(head);
        head = next;
    }
}

static boolean processBlock(CSVField fields[], void *context) {
    BlockLoadContext *ctx = (BlockLoadContext *)context;
    PendingBlock *node;
    ID blockId, pageId;
    BlockType type;
    Block block;
    int position, checked;

    if (!fields[4].quoted) {
        return false;
    }

    if (!parseID(fields[0].contents, &blockId) ||
        !parseID(fields[1].contents, &pageId) ||
        !strtoint(fields[2].contents, &position) ||
        !parseBlockType(fields[3].contents, &type) ||
        !strtoint(fields[5].contents, &checked)) {
        return false;
    }

    if (position < 1 || checked > 1 ||
        !isIDBelowCounter(&ctx->workspace->counter, blockId) ||
        !createBlock(blockId, pageId, type,
                     fields[4].contents, &block)) {
        return false;
    }

    if (type == BLOCK_TEXT && checked != 0) {
        return false;
    }

    if (type == BLOCK_CHECK &&
        !setBlockChecked(&block, checked == 1)) {
        return false;
    }

    node = malloc(sizeof(PendingBlock));
    if (node == NULL) {
        return false;
    }

    node->block = block;
    node->position = position;
    node->next = ctx->pending;
    ctx->pending = node;

    return true;
}

boolean loadWorkspaceBlocks(
    const char *path,
    Workspace *workspace
) {
    const char *headers[] = {
        "block_id", "page_id", "position",
        "type", "text", "checked"
    };

    BlockLoadContext ctx;
    PendingBlock **link;
    PendingBlock *node;
    PageBlocks *pageBlocks;
    int inserted;
    boolean valid;

    if (workspace == NULL) {
        return false;
    }

    ctx.workspace = workspace;
    ctx.pending = NULL;

    valid = readCSVRecords(path, "blocks.csv", headers, 6,
                           processBlock, &ctx);

    while (valid && ctx.pending != NULL) {
        inserted = 0;
        link = &ctx.pending;

        while (*link != NULL) {
            node = *link;

            pageBlocks = workspace->pageBlocks;
            while (pageBlocks != NULL &&
                   pageBlocks->pageId != node->block.pageId.angka) {
                pageBlocks = pageBlocks->next;
            }

            if (pageBlocks == NULL) {
                valid = false;
                break;
            }

            if (node->position ==
                listLength(pageBlocks->blocks) + 1) {

                if (!workspaceAddBlock(workspace,
                                       node->block,
                                       node->position)) {
                    valid = false;
                    break;
                }

                *link = node->next;
                free(node);
                inserted++;
            } else {
                link = &node->next;
            }
        }

        if (inserted == 0 && ctx.pending != NULL) {
            valid = false;
        }
    }

    clearPendingBlocks(ctx.pending);
    return valid;
}

boolean loadWorkspaceTagsStream(FILE *file, Workspace *workspace) {
    const char *headers[] = {"tag_id", "name"};

    if (file == NULL || workspace == NULL) {
        return false;
    }

    return readCSVRecordsStream(
        file, headers, 2, processTag, workspace
    );
}

boolean loadWorkspaceLinksStream(FILE *file, Workspace *workspace) {
    const char *headers[] = {"source_id", "target_id"};

    if (file == NULL || workspace == NULL) {
        return false;
    }

    return readCSVRecordsStream(
        file, headers, 2, processLink, workspace
    );
}

boolean loadWorkspacePageTagsStream(FILE *file, Workspace *workspace) {
    const char *headers[] = {"page_id", "tag_id"};

    if (file == NULL || workspace == NULL) {
        return false;
    }

    return readCSVRecordsStream(
        file, headers, 2, processPageTag, workspace
    );
}

boolean loadWorkspaceBlocksStream(FILE *file, Workspace *workspace) {
    const char *headers[] = {
        "block_id", "page_id", "position",
        "type", "text", "checked"
    };

    BlockLoadContext ctx;
    PendingBlock **link;
    PendingBlock *node;
    PageBlocks *pageBlocks;
    int inserted;
    boolean valid;

    if (file == NULL || workspace == NULL) {
        return false;
    }

    ctx.workspace = workspace;
    ctx.pending = NULL;

    valid = readCSVRecordsStream(
        file, headers, 6, processBlock, &ctx
    );

    while (valid && ctx.pending != NULL) {
        inserted = 0;
        link = &ctx.pending;

        while (*link != NULL) {
            node = *link;

            pageBlocks = workspace->pageBlocks;
            while (pageBlocks != NULL &&
                   pageBlocks->pageId != node->block.pageId.angka) {
                pageBlocks = pageBlocks->next;
            }

            if (pageBlocks == NULL) {
                valid = false;
                break;
            }

            if (node->position ==
                listLength(pageBlocks->blocks) + 1) {

                if (!workspaceAddBlock(
                        workspace, node->block, node->position)) {
                    valid = false;
                    break;
                }

                *link = node->next;
                free(node);
                inserted++;
            } else {
                link = &node->next;
            }
        }

        if (inserted == 0 && ctx.pending != NULL) {
            valid = false;
        }
    }

    clearPendingBlocks(ctx.pending);
    return valid;
}

boolean loadWorkspaceFromFolder(
    const char *path,
    Workspace *workspace
) {
    return loadWorkspaceFromFolderDetailed(path, workspace, NULL);
}

boolean loadWorkspaceFromFolderDetailed(
    const char *path,
    Workspace *workspace,
    LoadStatus *status
) {
    Workspace temp;
    Workspace old;
    LoadStatus result = LOAD_OK;

    if (path == NULL || workspace == NULL) {
        result = LOAD_INVALID_ARGUMENT;
        goto failed;
    }

    if (!isConfigComplete(path)) {
        result = LOAD_INCOMPLETE_CONFIG;
        goto failed;
    }

    if (!workspaceInit(&temp)) {
        result = LOAD_MEMORY_ERROR;
        goto failed;
    }

    if (!loadWorkspaceCounter(path, &temp)) {
        result = LOAD_COUNTER_ERROR;
    } else if (!loadWorkspacePagesDetailed(path, &temp, &result)) {
        //udah diisi
    } else if (!loadWorkspaceTags(path, &temp)) {
        result = LOAD_TAGS_ERROR;
    } else if (!loadWorkspaceBlocks(path, &temp)) {
        result = LOAD_BLOCKS_ERROR;
    } else if (!loadWorkspaceLinks(path, &temp)) {
        result = LOAD_LINKS_ERROR;
    } else if (!loadWorkspacePageTags(path, &temp)) {
        result = LOAD_PAGE_TAGS_ERROR;
    }

    if (result != LOAD_OK) {
        workspaceDestroy(&temp);
        goto failed;
    }

    old = *workspace;
    *workspace = temp;
    workspaceDestroy(&old);

    if (status != NULL) {
        *status = LOAD_OK;
    }

    return true;

failed:
    if (status != NULL) {
        *status = result;
    }

    return false;
}

static void collectSummary(const Workspace *workspace, const char *folder,
                           JournalSummary *summary) {
    const BlockEntry *block;
    const GraphVertex *vertex;
    const GraphEdge *edge;
    int i;

    summary->folder = folder;
    summary->pageCount = subtreeSize(workspace->pages, 0);
    summary->maxDepth = subtreeDepth(workspace->pages, 0);
    summary->textBlockCount = 0;
    summary->checkDoneCount = 0;
    summary->checkTodoCount = 0;
    summary->tagCount = tagCount(&workspace->tags);
    summary->tagUseCount = 0;
    summary->linkCount = 0;
    summary->nextPage = getNextPage(&workspace->counter);
    summary->nextBlock = getNextBlock(&workspace->counter);
    summary->nextTag = getNextTag(&workspace->counter);

    for (block = workspace->blockStorage; block != NULL; block = block->next) {
        if (!isCheckBlock(&block->data)) {
            summary->textBlockCount++;
        } else if (isBlockChecked(&block->data)) {
            summary->checkDoneCount++;
        } else {
            summary->checkTodoCount++;
        }
    }

    for (i = 0; i < summary->tagCount; i++) {
        summary->tagUseCount += countPagesOfTag(&workspace->tags,
                                                getTagId(getTagAt(&workspace->tags, i)));
    }

    for (vertex = firstVertex(workspace->links); vertex != NULL; vertex = nextVertex(vertex)) {
        for (edge = firstEdge(vertex); edge != NULL; edge = nextEdge(edge)) {
            summary->linkCount++;
        }
    }
}

boolean initializeNotes(Workspace *workspace) {
    char path[MAX_CONFIG_PATH];
    JournalSummary summary;

    if (workspace == NULL) {
        return false;
    }

    printBanner();

    while (true) {
        printf("Masukkan folder konfigurasi:\n>>> ");
        fflush(stdout);

        if (!readConfigPath(path)) {
            if (feof(stdin)) {
                puts("\nInput berakhir.");
                return false;
            }

            puts("Input path tidak valid.");
            continue;
        }

        if (!isFolderFound(path)) {
            puts("Pemuatan gagal: folder tidak ditemukan.");
            continue;
        }

        if (!isConfigComplete(path)) {
            puts("Pemuatan gagal: file konfigurasi tidak lengkap.");
            continue;
        }

        if (!loadWorkspaceFromFolder(path, workspace)) {
            puts("Pemuatan gagal: data konfigurasi tidak valid.");
            continue;
        }

        collectSummary(workspace, path, &summary);
        printLoadSuccess(&summary);

        return true;
    }
}
