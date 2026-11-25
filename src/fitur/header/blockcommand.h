#ifndef BLOCKCOMMAND_H
#define BLOCKCOMMAND_H

#include "fitur/header/workspace.h"

/* I.S. workspace valid; input diakhiri ';'.
   Handler mengembalikan true hanya jika data berubah.
   Input invalid dilaporkan tanpa mengubah workspace. */
boolean commandBlockAdd(Workspace *workspace);
boolean commandBlockEdit(Workspace *workspace);
boolean commandBlockMove(Workspace *workspace);
boolean commandBlockDelete(Workspace *workspace);
boolean commandCheck(Workspace *workspace);
boolean commandUndo(Workspace *workspace);
boolean commandRedo(Workspace *workspace);

#endif
