#ifndef BLOCK_H
#define BLOCK_H

#include "adt/header/sederhana/id.h"
#include "adt/header/sederhana/string.h"

typedef enum {
    BLOCK_TEXT,
    BLOCK_CHECK
} BlockType;

/* blockId, pageId, dan type tidak berubah sejak Block dibuat.
   checked: false = TODO, true = DONE, selalu false untuk BLOCK_TEXT */
typedef struct Block {
    ID blockId;
    ID pageId;
    BlockType type;
    char text[MAX_LEN + 1];
    boolean checked;
} Block;

/* Prekondisi: text tidak NULL, berakhir dengan '\0' */
/* Mengembalikan true jika text tidak kosong, bukan hanya karakter blank,
   panjangnya <= MAX_LEN, dan tidak berisi '\n' */
boolean isBlockTextValid(const char *text);

/* Prekondisi: text dan hasil tidak NULL, text berakhir dengan '\0' */
/* Mengembalikan true dan mengisi *hasil jika: blockId berprefix 'B' dan angka >= 1,
   pageId berprefix 'P' dan angka >= 1, type adalah BLOCK_TEXT atau BLOCK_CHECK,
   dan text valid (isBlockTextValid). Field checked selalu diisi false.
   Mengembalikan false jika salah satu syarat tidak terpenuhi,
   *hasil tidak diubah */
boolean createBlock(ID blockId, ID pageId, BlockType type, const char *text, Block *hasil);

/* Prekondisi: b dan text tidak NULL, text berakhir dengan '\0' */
/* Mengembalikan true dan mengganti teks jika text valid (isBlockTextValid).
   Mengembalikan false jika tidak valid, teks lama tidak berubah.
   Hanya text yang bisa berubah, field lain tidak disentuh */
boolean setBlockText(Block *b, const char *text);

/* Prekondisi: b tidak NULL */
/* Mengembalikan true dan mengisi checked dengan status jika b bertipe
   BLOCK_CHECK, termasuk jika status sama dengan sebelumnya (DONE ke DONE).
   Mengembalikan false jika b bertipe BLOCK_TEXT, checked tidak berubah */
boolean setBlockChecked(Block *b, boolean status);

/* Prekondisi: b tidak NULL */
/* Mengembalikan true jika b bertipe BLOCK_CHECK */
boolean isCheckBlock(const Block *b);

/* Prekondisi: s dan hasil tidak NULL, s berakhir dengan '\0' */
/* Mengembalikan true dan mengisi *hasil jika s tepat "TEXT" atau "CHECK"
   (huruf besar, tanpa spasi). Mengembalikan false untuk lainnya,
   *hasil tidak diubah */
boolean parseBlockType(const char *s, BlockType *hasil);

/* Prekondisi: s dan hasil tidak NULL, s berakhir dengan '\0' */
/* Mengembalikan true dan mengisi *hasil jika s tepat "TODO" (false) atau
   "DONE" (true) (huruf besar, tanpa spasi). Mengembalikan false untuk
   lainnya, *hasil tidak diubah */
boolean parseBlockStatus(const char *s, boolean *hasil);

/* Selektor */
/* Prekondisi untuk semua selektor: b tidak NULL */
ID getBlockId(const Block *b);

ID getBlockPageId(const Block *b);

BlockType getBlockType(const Block *b);

/* Mengembalikan pointer ke buffer internal, tidak disalin.
   Pointer valid selama b hidup, dan isinya berubah jika setBlockText dipanggil */
const char *getBlockText(const Block *b);

/* Mengembalikan true jika DONE, false jika TODO (selalu false untuk BLOCK_TEXT) */
boolean isBlockChecked(const Block *b);

#endif