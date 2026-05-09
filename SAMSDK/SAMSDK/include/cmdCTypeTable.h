/*   -*- mode: c++ -*-   */
#ifndef cmdCTypeTable_h
#define cmdCTypeTable_h

// Begin local includes

#include <typTypeTables.h>
#include <typArchitecture.h>
#include <cmdCFacilityTag.h>

#define TYP_TIX_cmdCPrintException             ((TYP_FAC_cmdC << 16) | 0x1)
#define TYP_TIX_cmdCPartException              ((TYP_FAC_cmdC << 16) | 0x2)
#define TYP_TIX_cmdCNameException              ((TYP_FAC_cmdC << 16) | 0x3)
#define TYP_TIX_cmdCStepException              ((TYP_FAC_cmdC << 16) | 0x4)
#define TYP_TIX_cmdCOdpException               ((TYP_FAC_cmdC << 16) | 0x5)
#define TYP_TIX_cmdCMdbException               ((TYP_FAC_cmdC << 16) | 0x6)
#define TYP_TIX_cmdCVisException               ((TYP_FAC_cmdC << 16) | 0x7)
#define TYP_TIX_cmdCDgtException               ((TYP_FAC_cmdC << 16) | 0x8)
#define TYP_TIX_cmdCCnvException               ((TYP_FAC_cmdC << 16) | 0x9)
#define TYP_TIX_cmdCPrereqException            ((TYP_FAC_cmdC << 16) | 0xA)
#define TYP_TIX_cmdCPrbException               ((TYP_FAC_cmdC << 16) | 0xB)
#define TYP_TIX_cmdCPthException               ((TYP_FAC_cmdC << 16) | 0xC)
#define TYP_TIX_cmdCLyrException               ((TYP_FAC_cmdC << 16) | 0xD)
#define TYP_TIX_cmdCFbdException               ((TYP_FAC_cmdC << 16) | 0xE)

#define TYP_TIX_cmdCMessageType                ((TYP_FAC_cmdC << 16) | 0x14)
#define TYP_TIX_cmdCOdiFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x15)
#define TYP_TIX_cmdCVisFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x16)
#define TYP_TIX_cmdCXypFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x17)
#define TYP_TIX_cmdCDgtFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x18)
#define TYP_TIX_cmdCCnvFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x19)
#define TYP_TIX_cmdCPrbFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x1A)

#define TYP_TIX_cmdCReply                      ((TYP_FAC_cmdC << 16) | 0x1B)

#define TYP_TIX_cmdCOdpFacMsgInst              ((TYP_FAC_cmdC << 16) | 0x1C)

#define TYP_TIX_cmdCFeatureException           ((TYP_FAC_cmdC << 16) | 0x1D)
#define TYP_TIX_cmdCImportException            ((TYP_FAC_cmdC << 16) | 0x1E)

extern typArchCompEntry cmdCArchEntry();
// The following macros were extracted from the hand-coded cmdC_TypeTable.txt
#endif
