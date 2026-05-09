/* -*- mode: c++ -*- */
#ifndef mdmCRubberBandInfo_h
#define mdmCRubberBandInfo_h


// Begin local includes
#include <g3dPoint.h>
#include <mdmCMouseInfo.h>


// Class definition

class mdmCRubberBandInfo
{
public:

    // Constructor.
    mdmCRubberBandInfo() {}

    // Destructor.
    virtual ~mdmCRubberBandInfo();

    // Updates points on the rubber band using the given mouse information;
    // returns true if the mouse information is used in the process or false if
    // the mouse information is irrelevant.
    virtual bool Process(
        const mdmCMouseInfo& mouseInfo // Mouse information.
    );

    // Returns true if the rubber band is committed.
    virtual bool IsCommitted() const = 0;

    // Returns the points of the rubber band.
    virtual g3dListPoint GetPoints() const = 0;

    // Returns the modifier state.
    virtual int GetModifier() const = 0;

    // Returns a copy of the rubber band.
    virtual mdmCRubberBandInfo* Copy() const = 0;
};


#endif  // mdmCRubberBandInfo_h