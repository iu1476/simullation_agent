/*   -*- mode: c++ -*-   */
#ifndef pyoExpressionException_h
#define pyoExpressionException_h

// Begin local includes
#include <nexPrimException.h>

enum pyoExpressionErrorEnm 
{
    pyo_EMPTY_EXPRESSION_ERROR
} ;

NEXPRIMEXCEPTION_DECL(pyoExpressionErrorEnm, pyoExpressionException, 1);

#endif /* pyoExpressionException_h */

