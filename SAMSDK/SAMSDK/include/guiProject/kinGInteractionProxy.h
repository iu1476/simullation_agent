/* -*- mode: c++ -*- */
#ifndef kinGInteractionProxy_h
#define kinGInteractionProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinGInteractionProxy.h
// 
// Description:  Temporary proxy for interactions
//

// Includes

// Workaround

#ifdef  Status
typedef Status kinGInteractionProxy_WorkAround;
#undef  Status
typedef kinGInteractionProxy_WorkAround Status;
#endif

// Begin Local Includes

#include <qryGWrapperProxy.h>

// Forward declarations

class kinCInteraction;

// Typedefs

QRYG_WRAPPERPROXY_DECL(kinCInteraction, kinGInteractionProxy);

#endif
