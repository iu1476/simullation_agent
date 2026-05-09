/*   -*- mode: c++ -*-   */
#ifndef utiInterruptedException_h
#define utiInterruptedException_h

// Begin local includes
#include <nexPrimException.h>

enum utiInterruptedErrorEnm 
{
    uti_Signal,
    uti_Keyboard,
    uti_Stop
};

NEXPRIMEXCEPTION_DECL(utiInterruptedErrorEnm, utiInterruptedException, 1);

#endif /* uti_InterruptedException_h */

