/* -*- mode: c++ -*- */
#ifndef gmlBaseIGC_h
#define gmlBaseIGC_h

// Begin local includes
#include <qglobal.h>

template <class GC> class gmlBaseIGC
{
public:

    //
    // Constructors
    //
    gmlBaseIGC() : gc_(0), instance_id_(0) { }

    gmlBaseIGC(const GC* gc, uint instance_id) : gc_(gc), instance_id_(instance_id) { }

    // no destructor needed

    //
    // Operators 
    //

    //  Assignment operator
    const gmlBaseIGC<GC>& operator=(const gmlBaseIGC<GC>&);

    // pointer dereference
    const GC* operator->() const
    {
        return gc_;
    }

    // cast operator
    operator const GC* () const
    {
        return gc_;
    }

    bool IsEmpty() const
    {
        if (instance_id_ == 0)
            return true;
        else
            return false;
    }


    uint InstanceId() const
    {
        return instance_id_;
    }

private:

    uint instance_id_;
    const GC* gc_;

};

#endif