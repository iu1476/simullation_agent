#ifndef ddrTypeTable_h
#define ddrTypeTable_h

// Begin local includes
#include <typTypeTables.h>
#include <typArchitecture.h>
#include <ddrFacilityTag.h>

extern typArchCompEntry ddrArchEntry();

#define TYP_TIX_ddrResult   ((TYP_FAC_ddr << 16) | 0x1)
#define TYP_TIX_ddrResultContainer ((TYP_FAC_ddr << 16) | 0x2)
#define TYP_TIX_ddrResultContainerIMPLSC ((TYP_FAC_ddr << 16) | 0x3)
#define TYP_TIX_ddrResultContainerInDdbShortcut ((TYP_FAC_ddr << 16) | 0x4)
#define TYP_TIX_ddrResultContainerShortcut ((TYP_FAC_ddr << 16) | 0x5)
#define TYP_TIX_ddrDdb    ((TYP_FAC_ddr << 16) | 0x6)
#define TYP_TIX_ddrModel  ((TYP_FAC_ddr << 16) | 0x7)
#define TYP_TIX_ddrModelContainer  ((TYP_FAC_ddr << 16) | 0x8)
#define TYP_TIX_ddrModelContainerIMPLSC  ((TYP_FAC_ddr << 16) | 0x9)
#define TYP_TIX_ddrModelContainerInDdbShortcut  ((TYP_FAC_ddr << 16) | 0xa)
#define TYP_TIX_ddrModelContainerShortcut  ((TYP_FAC_ddr << 16) | 0xb)
#define TYP_TIX_ddrDdbIMPLSC  ((TYP_FAC_ddr << 16) | 0xc)
#define TYP_TIX_ddrDdbShortcutImpl  ((TYP_FAC_ddr << 16) | 0xd)
#define TYP_TIX_ddrDdbShortcut  ((TYP_FAC_ddr << 16) | 0xe)
#define TYP_TIX_ddrDdbContainer  ((TYP_FAC_ddr << 16) | 0xf)
#define TYP_TIX_ddrUserData   ((TYP_FAC_ddr << 16) | 0x10)
#define TYP_TIX_ddrUserDataContainer ((TYP_FAC_ddr << 16) | 0x11)
#define TYP_TIX_ddrUserDataContainerIMPLSC ((TYP_FAC_ddr << 16) | 0x12)
#define TYP_TIX_ddrUserDataContainerInDdbShortcut ((TYP_FAC_ddr << 16) | 0x13)
#define TYP_TIX_ddrUserDataContainerShortcut ((TYP_FAC_ddr << 16) | 0x14)
#define TYP_TIX_ddrModelIMPLSC  ((TYP_FAC_ddr << 16) | 0x15)
#define TYP_TIX_ddrModelShortcut  ((TYP_FAC_ddr << 16) | 0x16)
#define TYP_TIX_ddrModelInModelContainerShortcut  ((TYP_FAC_ddr << 16) | 0x17)
#define TYP_TIX_ddrExtensionTable  ((TYP_FAC_ddr << 16) | 0x18)
#define TYP_TIX_ddrModelExtension  ((TYP_FAC_ddr << 16) | 0x19)
#define TYP_TIX_ddrCustomData   ((TYP_FAC_ddr << 16) | 0x1a)
#define TYP_TIX_ddrCustomDataContainer ((TYP_FAC_ddr << 16) | 0x1b)
#define TYP_TIX_ddrCustomDataContainerIMPLSC ((TYP_FAC_ddr << 16) | 0x1c)
#define TYP_TIX_ddrCustomDataContainerInDdbShortcut ((TYP_FAC_ddr << 16) | 0x1d)
#define TYP_TIX_ddrCustomDataContainerShortcut ((TYP_FAC_ddr << 16) | 0x1e)

#endif
