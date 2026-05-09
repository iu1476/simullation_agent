// rgnC_SpaceDimBits.h

#ifndef rgnCSpaceDimBits_h
#define rgnCSpaceDimBits_h

// Begin local includes
//#include <qglobal.h>

// bit-flags to indicate space info
typedef int                  rgnCSpaceBits;
#define rgnC_UNKNOWN_SPACE  	(0)
#define rgnC_THREE_SPACE	(1<<0)
#define rgnC_TWO_SPACE		(1<<1)
#define rgnC_AXISYMM_SPACE	(1<<2)

// bit-flags to indicate dim info
typedef int                  rgnCDimBits;
#define rgnC_UNKNOWN_DIM  	(0)
#define rgnC_THREE_DIM  	(1<<0)
#define rgnC_TWO_DIM		(1<<1)
#define rgnC_ONE_DIM    	(1<<2)
#define rgnC_ZERO_DIM       (1<<3)

#endif  // #ifdef rgnC_SpaceDimBits_h

