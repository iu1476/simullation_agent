/* -*- mode: c++ -*- */
#ifndef kprGStepProxy_h
#define kprGStepProxy_h

// Includes

// Begin Local Includes

#include <kprGStepProxyBase.h>
#include <qryGContext.h>
#include <cowListString.h>

class kprGStepProxy : public kprGStepProxyBase
{
public:
    kprGStepProxy(const qryGContext&);
    ~kprGStepProxy();

    cowListString GetGeneralReplacements()
    {
        return GetGeneralChildren(true);
    }

    cowListString GetPerturbationReplacements()
    {
        return GetPerturbationChildren(true);
    }
    cowListString GetGeneralChildren(bool forReplacement = false);
    cowListString GetPerturbationChildren(bool forReplacement = false);
    bool GetNlgeom();

private:
    // Copy constructor and operators with no definitions:
    kprGStepProxy(const kprGStepProxy&);
    kprGStepProxy& operator=(const kprGStepProxy&);
    int operator==(const kprGStepProxy&) const;
    int operator!=(const kprGStepProxy&) const;
};

#endif