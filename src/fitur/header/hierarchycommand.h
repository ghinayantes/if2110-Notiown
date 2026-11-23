#ifndef HIERARCHYCOMMAND_H
#define HIERARCHYCOMMAND_H

#include "boolean.h"
#include "fitur/header/workspace.h"

/* Menampilkan halaman dan seluruh subhalamannya secara rekursif.
   P0 dapat digunakan untuk menampilkan seluruh jurnal.
   Tidak mengubah Workspace. */
boolean commandTree(Workspace *workspace);

/* Menampilkan jalur dari Workspace (P0) ke halaman tujuan.
   P0 juga dapat digunakan sebagai tujuan.
   Tidak mengubah Workspace. */
boolean commandPath(Workspace *workspace);

/* Menampilkan statistik seluruh subtree halaman:
   jumlah halaman, blok, checklist, checklist selesai,
   dan kedalaman hierarki.
   P0 tidak dihitung sebagai halaman.
   Tidak mengubah Workspace. */
boolean commandPageStats(Workspace *workspace);

#endif
