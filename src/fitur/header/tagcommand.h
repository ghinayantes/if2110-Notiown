#ifndef TAGCOMMAND_H
#define TAGCOMMAND_H

#include "fitur/header/tagfitur.h"

/* Perintah F07. Setiap perintah meminta masukannya sendiri lewat Mesin Kata
   (diakhiri ';') dan mencetak hasil atau pesan kesalahan. Masukan tidak
   valid tidak mengubah data.
   Perintah yang dapat mengubah data mengembalikan true jika data berubah */

boolean commandTagAdd(TagState *s, IDCounter *counter);

boolean commandTagDelete(TagState *s);

void commandTagList(const TagState *s);

boolean commandTag(TagState *s, const Tree *pages);

boolean commandUntag(TagState *s, const Tree *pages);

void commandPageTags(const TagState *s, const Tree *pages);

void commandTagPages(const TagState *s, const Tree *pages);

#endif
