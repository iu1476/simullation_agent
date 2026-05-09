/* -*- mode: c++ -*- */
#ifndef  nexExceptionHandling_h
#define  nexExceptionHandling_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: nexExceptionHandling.h
//
// Description:
//
//    Preprocessor macros aiding exception handling.
//

// Begin local includes 

// SAM obj_ExceptionPtr handling macros

#define  SAM_RETHROW throw
#define  SAM_PROPAGATE(REF) REF.Propagate()

// Preserve file/line location where thrown...
#define  SAM_THROW(REF) REF.Throw(__FILE__,__LINE__)

#define  SAM_TRY try
#define  SAM_CATCHTYPE(CLASS) catch (const CLASS &)
#define  SAM_CATCHREF(CLASS,REF) catch (const CLASS & REF)
#define  SAM_CATCHALL catch (...)
#define  SAM_ENDTRY

#define  SAM_EXCEPTIONSPEC(TYPELIST) sam__exceptionspec_(TYPELIST)

#define TESTFUNC(what2throw,badreturn,callreturn) \
    if ((badreturn) == (callreturn)) SAM_THROW (what2throw); else

#endif // nex_ExceptionHandling_h