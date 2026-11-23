#ifndef LINKCOMMAND_H
#define LINKCOMMAND_H

#include "fitur/header/workspace.h"

/* Perintah F06 membaca input melalui Mesin Karakter dan Mesin Kata.
   I.S. workspace sudah diinisialisasi dan valid.
   F.S. Input invalid (termasuk tanpa ';') tidak mengubah data.
        LINK/UNLINK mengembalikan true hanya jika data berubah.
        LINKS/BACKLINKS hanya menampilkan data dan selalu mengembalikan false.
        Seluruh daftar diurutkan menurut angka ID halaman. */
boolean commandLink(Workspace *workspace);
boolean commandUnlink(Workspace *workspace);
boolean commandLinks(Workspace *workspace);
boolean commandBacklinks(Workspace *workspace);

#endif
