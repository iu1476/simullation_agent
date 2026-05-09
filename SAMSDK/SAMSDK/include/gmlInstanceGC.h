/* -*- mode: c++ -*- */
#ifndef gmlInstanceGC_h
#define gmlInstanceGC_h

// Begin local includes
#include <qglobal.h>
#include <cowList.h>
#include <omuVarrayPtr.h>

class gmlGeometricComponent;

class gmlInstanceGC
{

public:
    //constructors
    gmlInstanceGC() : gc(0), instanceId(0) {}

    gmlInstanceGC(
        const gmlGeometricComponent* comp,
        int instId)
        : gc(comp), instanceId(instId) {}

    bool IsEmpty() const
    {
        if (instanceId == 0)
            return true;
        else
            return false;
    }

    bool operator==(const gmlInstanceGC&) const;
    bool operator!=(const gmlInstanceGC&) const;
    gmlInstanceGC& operator=(const gmlInstanceGC&);

    // pointer dereference
    const gmlGeometricComponent* operator->() const
    {
        return gc;
    }

    // cast operator
    operator const gmlGeometricComponent* () const
    {
        return gc;
    }

public:
    const gmlGeometricComponent* gc;
    uint instanceId;

};

COWLIST_DECL(gmlInstanceGC, gmlListInstanceGC);

#endif  // #ifdef gmlListtanceGC_h