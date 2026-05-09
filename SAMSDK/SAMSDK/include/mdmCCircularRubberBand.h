/* -*- mode: c++ -*- */
#ifndef mdmCCircularRubberBand_h
#define mdmCCircularRubberBand_h


// Begin local includes

#include <mdmCRubberBandInfo.h>


// Class definition

class mdmCCircularRubberBand : public mdmCRubberBandInfo
{
public: 

    // Constructor.
    mdmCCircularRubberBand() :
        m_points(), m_modifier(0), m_committed( false ) {}

    // Destructor.
    ~mdmCCircularRubberBand();

    // Updates points on the rubber band using the given mouse information;
    // returns true if the mouse information is used in the process or false if
    // the mouse information is irrelevant.
    virtual bool Process(
        const mdmCMouseInfo &mouseInfo // Mouse information.
    );

    // Returns true if the rubber band is committed.
    virtual bool IsCommitted() const;

    // Returns the points of the rubber band.
    virtual g3dListPoint GetPoints() const;

    // Returns the modifier state.
    virtual int GetModifier() const;

    // Returns a copy of the rubber band.
    virtual mdmCRubberBandInfo * Copy() const;

private:

    // Data members.
    g3dListPoint m_points; // 8, 1 Points on the rubber band.
    int m_modifier; // 40, 10 Modifier for the rubber band.
    bool m_committed; // 44 true if the rubber band is committed.
};


#endif  // mdmCCircularRubberBand_h
