/* -*- mode: c++ -*- */
#ifndef kpfKVelocityIntObj_h
#define kpfKVelocityIntObj_h

// Begin Local Includes
#include <kpfKFieldIntObj.h>
#include <kpfCVelocity.h>

class kpfKVelocityIntObj: public kpfKFieldIntObj
{
public:
    kpfKVelocityIntObj();
    kpfKVelocityIntObj(const kpfKFieldShortcut&);

    virtual omuPrimitive* Copy() const;

    omuPrimitive* GetVelocity1() const;
    omuPrimitive* GetVelocity2() const;
    omuPrimitive* GetVelocity3() const;
    omuPrimitive* GetOmega() const;
    omuPrimitive* GetAxisBegin() const;
    omuPrimitive* GetAxisEnd() const;
    omuPrimitive* GetDistributionType() const;

    // Read arguments that are created in initial step and remain constant
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kpfCField &field, kpfCFieldState &state,bool);
    static const char *TypeName(void)
        { return kpfCVelocity::constructorCmd(); }
};

#endif  // #ifdef kpfKVelocityIntObj_h
