/* -*- mode: c++ -*- */
#ifndef anmCSymConst_h
#define anmCSymConst_h

//
// Begin Local Includes
//
#include <anmCEnums.h>
#include <omuPrimEnum.h>
#include <sesCPrintCmdKeyword.h>

//
// Class definition
//
typedef omuPrimEnum<anmCAnimType,1>            anmCAnimTypeConst;
typedef omuPrimEnum<anmCAnimMode,1>            anmCAnimModeConst;
typedef omuPrimEnum<anmCAnimState,1>           anmCAnimStateConst;
typedef omuPrimEnum<anmCAnimRelativeScaling,1> anmCAnimRelativeScalingConst;
typedef omuPrimEnum<anmCTimeHistoryModeEnm,1>  anmCTimeHistoryModeConst;
typedef omuPrimEnum<anmCAllVPEnm,1>            anmCAllVPConst;

typedef omuPrimEnum<sesCMovieFormatEnm,1>      anmCMovieFormatConst;
typedef omuPrimEnum<anmCMovieCompressionEnm,1> anmCMovieCompressionConst;
typedef omuPrimEnum<anmCSizeDefinitionEnm,1>   anmCSizeDefinitionConst;
typedef omuPrimEnum<anmCPlayDurationEnm,1>     anmCPlayDurationConst;

typedef omuPrimEnum<anmCEndFrameTimeEnm,1>     anmCEndFrameTimeConst;

#endif  // #ifdef anmCSymConst_h
