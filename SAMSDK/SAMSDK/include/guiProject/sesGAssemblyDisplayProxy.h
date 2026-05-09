/* -*- mode: c++ -*- */
#ifndef sesGAssemblyDisplayProxy_h
#define sesGAssemblyDisplayProxy_h

#include <sesGDisplayOptionsProxy.h>


class sesGAssemblyDisplayProxy : public sesGDisplayOptionsProxy
{
public:

    // Constructor for a proxy to the assembly display of the current viewport.
    sesGAssemblyDisplayProxy();

    // Constructor for a proxy to the assembly display of the given viewport.
    sesGAssemblyDisplayProxy(int vp,bool synch = true);

    void ResetPathToObject(int vp);

    // Returns the viewport ID; or -1 if this proxy is always 
    // registered on the current viewport.
    int GetViewport() const {return viewport;}

private:
    int viewport; // 368, 92
};


#endif
