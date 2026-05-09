/*   -*- mode: c++ -*-   */
#ifndef utiTypeTable_h
#define utiTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <utiFacilityTag.h>

//These entries are obsolete
#define TYP_TIX_utiEnvNode                     ((TYP_FAC_uti << 16) | 0x1)
#define TYP_TIX_utiList                        ((TYP_FAC_uti << 16) | 0x2)
#define TYP_TIX_utiListint                   ((TYP_FAC_uti << 16) | 0x3)
#define TYP_TIX_utiEnvNodeint                ((TYP_FAC_uti << 16) | 0x4)
#define TYP_TIX_utiEnv                         ((TYP_FAC_uti << 16) | 0x5)
#define TYP_TIX_utiEnvObject                   ((TYP_FAC_uti << 16) | 0x6)
#define TYP_TIX_utiEnvNodeHB                   ((TYP_FAC_uti << 16) | 0x7)
#define TYP_TIX_utiListHB                      ((TYP_FAC_uti << 16) | 0x8)
#define TYP_TIX_utiListHBStdString             ((TYP_FAC_uti << 16) | 0x9)
#define TYP_TIX_utiEnvNodeHBStdString          ((TYP_FAC_uti << 16) | 0xa)
#define TYP_TIX_utiEnvHB                       ((TYP_FAC_uti << 16) | 0xb)
#define TYP_TIX_utiEnvHBObject                 ((TYP_FAC_uti << 16) | 0xc)
#define TYP_TIX_utiListint16                   ((TYP_FAC_uti << 16) | 0xd)
#define TYP_TIX_utiListuint                  ((TYP_FAC_uti << 16) | 0xe)
#define TYP_TIX_utiListfloat                  ((TYP_FAC_uti << 16) | 0xf)
#define TYP_TIX_utiListHBObject                ((TYP_FAC_uti << 16) | 0x10)
#define TYP_TIX_utiInt8                        ((TYP_FAC_uti << 16) | 0x11)
#define TYP_TIX_utiUint8                       ((TYP_FAC_uti << 16) | 0x12)
#define TYP_TIX_utiInt16                       ((TYP_FAC_uti << 16) | 0x13)
#define TYP_TIX_utiUint16                      ((TYP_FAC_uti << 16) | 0x14)
#define TYP_TIX_utiInt32                       ((TYP_FAC_uti << 16) | 0x15)
#define TYP_TIX_utiUint                      ((TYP_FAC_uti << 16) | 0x16)
#define TYP_TIX_utiReal32                      ((TYP_FAC_uti << 16) | 0x17)
#define TYP_TIX_utiReal64                      ((TYP_FAC_uti << 16) | 0x18)

//These entries are not needed for database schema compatability
//#define TYP_TIX_utiNotFoundException           ((TYP_FAC_uti << 16) | 0x19)
//#define TYP_TIX_utiSystemError                 ((TYP_FAC_uti << 16) | 0x19)

#define TYP_TIX_utiIOErrorException             ((TYP_FAC_uti << 16) | 0x19)
#define TYP_TIX_utiCmdFailedException          ((TYP_FAC_uti << 16) | 0x1a)
#define TYP_TIX_utiInterruptedException        ((TYP_FAC_uti << 16) | 0x1b)


#define TYP_TIX_utiCoord3D                     ((TYP_FAC_uti << 16) | 0x1c)
#define TYP_TIX_utiCoordCont3D                 ((TYP_FAC_uti << 16) | 0x1d)
#define TYP_TIX_uti1DArrayListCoord            ((TYP_FAC_uti << 16) | 0x1e)
#define TYP_TIX_utiXypException                ((TYP_FAC_uti << 16) | 0x1f)
#define TYP_TIX_utiOdmException                ((TYP_FAC_uti << 16) | 0x20)

#define TYP_TIX_utiPreCheckFileException       ((TYP_FAC_uti << 16) | 0x21)

extern typArchCompEntry utiArchEntry();

#endif
