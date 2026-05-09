#ifndef rgnCSetDataShortcut_h
#define rgnCSetDataShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <rgnCSetDataList.h>

// Forward declarations
class rgnCSetData;

ddrSHORTCUT_DECL(rgnCSetData, rgnCSetDataShortcut);
ddrSEQUENCE_SHORTCUT_DECL(rgnCSetDataList, rgnCSetData, rgnCSetDataInSetDataListShortcut);

#endif
