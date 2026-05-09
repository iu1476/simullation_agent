/* -*- mode: c++ -*- */
#ifndef omiFatalError_h
#define omiFatalError_h

//
// Forward Declarations
//

class omiFatalError;

//
// Includes
//

// Begin local includes

//
// Constants
//

//
// Class definition
//

// This header file implements fatal error handling which still
// allow a recovery database to be written.  The fatal error handling
// uses either native exceptions if available or a long jump if
// exception emulation is in use (this is why it is done with macros).

// No attempt is made to clean up the stack;
// we just try to save the users data.

// George Beshers


struct omiFatalError 
{
    const char* fatalMsg;
    unsigned int	fatalErrno;
};

#define SAMFatalTRY    try {
#define SAMFatalCATCH(FE)  } catch (const omiFatalError &FE) {
#define SAMFatalENDTRY }
#define SAMFatalTHROW(fM, fE) { \
    omiFatalError exc; \
    exc.fatalMsg = (fM); \
    exc.fatalErrno = (fE); \
    throw exc; }


#endif  // #ifdef omiFatalError_h
