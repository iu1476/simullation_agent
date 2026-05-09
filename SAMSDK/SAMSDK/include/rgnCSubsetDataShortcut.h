#ifndef rgnCSubsetDataShortcut_h
#define rgnCSubsetDataShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <rgnCSubsetDataList.h>
#include <rgnCSubsetData.h>

ddrSHORTCUT_DECL(rgnCSubsetData, rgnCSubsetDataShortcut);
ddrSEQUENCE_SHORTCUT_DECL(rgnCSubsetDataList, rgnCSubsetData, rgnCSubsetDataInSubsetDataListShortcut);

#endif
