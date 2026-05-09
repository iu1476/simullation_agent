/* -*- mode: c++ -*- */
#ifndef ddrResultContainerShortcut_h
#define ddrResultContainerShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <ddrResult.h>
#include <ddrResultContainer.h>

// Forward declarations
class ddrDdb;

ddrSHORTCUT_DECL(ddrResultContainer, ddrResultContainerShortcut);
ddrMEMBER_SHORTCUT_DECL(ddrDdb, ddrResultContainer, ddrResultContainerInDdbShortcut);

#endif // #ifndef ddrResultContainerShortcut_h
