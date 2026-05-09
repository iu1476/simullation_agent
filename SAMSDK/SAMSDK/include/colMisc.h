#ifndef colMisc_h				// If no miscelaneous header
#define colMisc_h

#ifndef BITS   // at least BC++'s <value.h> didn't have it
#define BITS(type) (CHAR_BIT*(int)sizeof(type))
#endif

// Begin local includes
#include <qglobal.h>    // for bool

#ifndef INVALID					// Define INVALID for curpos
#define INVALID (-1)
#endif

#ifndef END_OF_STRING				// If END_OF_STRING not defined
#define END_OF_STRING (0)
#endif

#ifndef NEWLINE					// If Newline char not defined
#define NEWLINE '\n'
#endif

#ifndef SENSITIVE				// If case flags not defined
#define SENSITIVE true
#define INSENSITIVE false
#endif

#ifndef NUMBER_STATES
#define NUMBER_STATES
enum N_status { N_OK, N_MINUS_INFINITY, N_PLUS_INFINITY, N_OVERFLOW,
		N_UNDERFLOW, N_NO_CONVERSION, N_DIVIDE_BY_ZERO };
#endif

// use of these deprecated in favor of standard <limits.h> macros
// #undef MINSHORT
// #undef MININT
// #undef MINLONG
// #undef MAXSHORT
// #undef MAXINT
// #undef MAXLONG
// #define MINSHORT SHRT_MIN
// #define MININT INT_MIN
// #define MINLONG LONG_MIN
// #define MAXSHORT SHRT_MAX
// #define MAXINT INT_MAX
// #define MAXLONG LONG_MAX

/*
  In values.h
#define MAXDOUBLE	1.79769313486231470e+308
#define MAXFLOAT	((float)3.40282346638528860e+38)
#define MINDOUBLE	4.94065645841246544e-324
#define MINFLOAT	((float)1.40129846432481707e-45)
#define DMINEXP	(-(DMAXEXP + DSIGNIF - _HIDDENBIT - 3))
#define FMINEXP	(-(FMAXEXP + FSIGNIF - _HIDDENBIT - 3))
#define	_IEEE		1
#define _DEXPLEN	11
#define _HIDDENBIT	1
*/

#ifndef ABS
#define ABS(x) ((x >= 0) ? (x) : (-x))
#endif

// even --  Determine if long integer is odd of even
// Input:   long integer
// Output:  bool true/false

//inline bool even (long n) {
//  return ((n & 1) ? false : true);
//}

// odd --  Determine if long integer is odd of even
// Input:  long integer
// Output: bool true/false

//inline bool odd (long n) {
//  return ((n & 1) ? true : false);
//}


#endif				// End #ifdef colMisc_h