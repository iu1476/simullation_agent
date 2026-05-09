/* -*- mode: c++ -*- */
#ifndef prbCSymConst_h
#define prbCSymConst_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuPrimEnum.h>

#include <prbCEnums.h>
#include <odiCEnums.h>
#include <utfResEnum.h>

//
// SECTION: Symbolic Constants 
//
typedef omuPrimEnum<prbCProbeEntityEnm, 1>    prbCProbeEntityConst;
typedef omuPrimEnum<prbCClearRowsEnm, 1>      prbCClearRowsConst;
typedef omuPrimEnum<prbCSortEnm, 1>           prbCSortConst;
typedef omuPrimEnum<prbCFormatEnm, 1>         prbCFormatConst;
typedef omuPrimEnum<prbCPageWidthEnm, 1>      prbCPageWidthConst;
typedef omuPrimEnum<resOutputPositionEnm, 2>  prbCProbeOutputPosConst;

#endif  // #ifdef prbCSymConst_h