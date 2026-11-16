#ifndef PAGE_CMD_H
#define PAGE_CMD_H

#include "fitur/journal.h"

/* F02 ukt Manajemen Halaman.*/

/* PAGEADD: meminta ID parent lalu judul (atau membuat halaman baru) */
void cmdPageAdd(Journal *j);

/* PAGETITLE: meminta ID halaman lalu judul baru */
void cmdPageTitle(Journal *j);

/* PAGEVIEW: meminta ID halaman lalu menampilkan ID, judul, parent, lokasi,tag, blok, dan subhalaman langsung */
void cmdPageView(const Journal *j);

#endif
