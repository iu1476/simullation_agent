/* -*- mode: c++ -*- */
#ifndef pyoSymConst_h
#define pyoSymConst_h

//
// Begin Local Includes
//
#include <omuPrimEnum.h>
#include <omiAlert.h>

//
// Symbolic Constants 
//

typedef omuPrimEnum<omiAlertEnm, 1>  pyoAlertConst;

// Text Representation Options
enum pyoTextReprEnm
{
    pyo_TextReprEnm_Recursive = 0,
    pyo_TextReprEnm_Simple
};
typedef omuPrimEnum<pyoTextReprEnm, 1> pyoTextReprConst;

enum pyoUnlimitedEnm
{
    pyo_Notset = 0,
    pyo_Unlimited
};
typedef omuPrimEnum<pyoUnlimitedEnm, 1> pyoUnlimitedConst;

#endif  // #ifdef pyoSymConst_h
