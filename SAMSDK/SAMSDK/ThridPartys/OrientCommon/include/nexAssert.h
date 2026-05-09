/* -*- mode: c++ -*- */
#ifndef nexAssert_h
#define nexAssert_h

#include <assert.h>

// Begin local includes
#include <nexExceptionHandling.h>
#include <nexAssertException.h>

/*todo
bool nexAssertFormalize() { return false; }
*/

#if !defined(NDEBUG)
#define nexAssert(cond) ((cond)?void():SAM_THROW(nexAssertException(# cond)))
/*todo
#define nexAssert(cond) ((cond)?void():assert(cond),nexAssertFormalize())
*/
#else

#define nexAssert(cond) ((cond)?void():SAM_THROW(nexAssertException(# cond)))

#endif

#endif  // #ifdef nexAssert_h
