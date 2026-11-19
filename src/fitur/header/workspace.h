#ifndef WORKSPACE_H
#define WORKSPACE_H

#include "adt/header/sederhana/page.h"
#include "adt/header/sederhana/block.h"
#include "adt/header/sederhana/tag.h"
#include "adt/header/sederhana/idcounter.h"
#include "adt/header/tree/tree.h"
#include "adt/header/graph/graph.h"
#include "adt/header/multilist/multilist.h"
#include "adt/header/linkedlist/linkedlist.h"

/* Node penyimpanan Page */
typedef struct PageEntry {
    Page data;
    struct PageEntry *next;
} PageEntry;

/* Node penyimpanan Block */
typedef struct BlockEntry {
    Block data;
    struct BlockEntry *next;
} BlockEntry;

/* Node penyimpanan Tag */
typedef struct TagEntry {
    Tag data;
    struct TagEntry *next;
} TagEntry;

/* Menyimpan urutan blok milik satu halaman. Setiap halaman memiliki LinkedList tersendiri. */
typedef struct PageBlocks {
    int pageId;
    LinkedList blocks;
    struct PageBlocks *next;
} PageBlocks;

/* Menyimpan seluruh data jurnal NangorNotes.
   dirty bernilai true jika ada perubahan sejak jurnal dibuat, dimuat, atau disimpan. */
typedef struct {
    IDCounter counter;
    boolean dirty;

    Tree pages;
    Graph links;
    Multilist pageTags;

    PageEntry *pageStorage;
    BlockEntry *blockStorage;
    TagEntry *tagStorage;

    PageBlocks *pageBlocks;
} Workspace;


/* Menginisialisasi Workspace kosong.
   I.S. workspace tidak NULL dan belum diinisialisasi.
   F.S. Jika berhasil, seluruh ADT berada dalam kondisi awal,
        root Tree adalah P0, counter bernilai 1, dan dirty false.
        Mengembalikan true jika berhasil, false jika gagal. */
boolean workspaceInit(Workspace *workspace);

/* Membebaskan seluruh memori yang dimiliki Workspace.
   I.S. workspace tidak NULL dan sudah berhasil diinisialisasi.
   F.S. Seluruh node Tree, Graph, dan Multilist dibebaskan.
        Workspace kembali ke kondisi kosong dan counter direset. */
void workspaceDestroy(Workspace *workspace);

/* Menambahkan Page ke Workspace.
   I.S. workspace sudah diinisialisasi, page valid.
   F.S. Jika ID belum ada, parent tersedia, dan alokasi berhasil,
        Page disimpan dan didaftarkan ke Tree, Graph, serta Multilist.
        Jika gagal, Workspace tidak berubah.
   Mengembalikan true jika berhasil, false jika gagal. */
boolean workspaceAddPage(Workspace *workspace, Page page);

/* Menambahkan Block ke Workspace.
   I.S. workspace sudah diinisialisasi, block valid.
        position adalah posisi blok yang diinginkan.
   F.S. Jika ID unik, halaman tersedia, posisi valid,
        dan alokasi berhasil, Block disimpan dan
        dimasukkan ke LinkedList halaman terkait.
        Jika gagal, Workspace tidak berubah.
   Mengembalikan true jika berhasil, false jika gagal. */
boolean workspaceAddBlock(Workspace *workspace, Block block, int position);

/* Menambahkan Tag ke Workspace.
   I.S. workspace sudah diinisialisasi, tag valid.
   F.S. Jika ID dan nama tag unik serta alokasi berhasil,
        Tag disimpan dan didaftarkan ke Multilist.
        Jika gagal, Workspace tidak berubah.
   Mengembalikan true jika berhasil, false jika gagal. */
boolean workspaceAddTag(Workspace *workspace, Tag tag);

#endif
