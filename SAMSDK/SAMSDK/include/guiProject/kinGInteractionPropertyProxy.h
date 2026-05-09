/* -*- mode: c++ -*- */
#ifndef kinGInteractionPropertyProxy_h
#define kinGInteractionPropertyProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinGInteractionPropertyProxy.h
// 
// Description:  Proxy for interaction properties
//

// Includes

// Workaround

#ifdef  Status
typedef Status kinGInteractionPropertyProxy_WorkAround;
#undef  Status
typedef kinGInteractionPropertyProxy_WorkAround Status;
#endif

// Begin Local Includes

#include <qryGWrapperProxy.h>

// Forward declarations

class kinCInteractionProperty;

// Typedefs

QRYG_WRAPPERPROXY_DECL(kinCInteractionProperty, 
                       kinGInteractionPropertyProxy);

#endif
