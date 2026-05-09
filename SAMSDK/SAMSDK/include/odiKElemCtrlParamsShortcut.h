#ifndef odiKElemCtrlParamsShortcut_h
#define odiKElemCtrlParamsShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <odiKElementClass.h>

// Forward declarations
class odiKElementClass;
class bmeElemCtrlParams;

ddrSHORTCUT_DECL(bmeElemCtrlParams, odiKElemCtrlParamsShortcut);
ddrMEMBER_SHORTCUT_DECL(odiKElementClass, bmeElemCtrlParams, odiKElemCtrlParamsInElementClassShortcut);

#endif
