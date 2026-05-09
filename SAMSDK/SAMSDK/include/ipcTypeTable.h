/*   -*- mode: c++ -*-   */
#ifndef ipcTypeTable_h
#define ipcTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <ipcFacilityTag.h>

#define TYP_TIX_ipcIDException                 ((TYP_FAC_ipc << 16) | 0x1)
#define TYP_TIX_ipcMsgException                ((TYP_FAC_ipc << 16) | 0x2)
#define TYP_TIX_ipcQException                  ((TYP_FAC_ipc << 16) | 0x3)
#define TYP_TIX_ipcReply                       ((TYP_FAC_ipc << 16) | 0x4)

extern typArchCompEntry ipcArchEntry();

#endif