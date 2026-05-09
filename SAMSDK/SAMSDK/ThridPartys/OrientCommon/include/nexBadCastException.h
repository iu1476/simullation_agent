/*   -*- mode: c++ -*-   */
#ifndef nexBadCastException_h
#define nexBadCastException_h

// Begin local includes
#include <nexPrimException.h>

extern QString nexMakeBadCastVal(typTypeTag f, typTypeTag t);

NEXPRIMEXCEPTION_DECL(QString, nexBadCastException, 2);

#endif /* nex_BadCastException_h */

