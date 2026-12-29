///////////////////////////////////////////////////////////////////////////////
//  cpaneldebugtext.cpp
//
//  A debug panel whose content is not in the build: only its include lines are left.
//
//  INFERRED: the unit. The image has an object between cpanelcutsceneskip.cpp
//  and cpanele3disabled.cpp that holds a copy of the tables of math3d.h and
//  nothing else. The files of the panels stand in the order of the alphabet.
//  DEBT: no build names this unit. The game ships three layouts of debug panels
//  that no program loads: debugmessages, debugstatus and debugtext. All three
//  fit this place; that it is the last of them is a guess.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
