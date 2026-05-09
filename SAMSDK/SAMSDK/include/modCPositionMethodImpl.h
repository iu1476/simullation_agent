/* -*- mode: c++ -*- */
#ifndef modCPositionMethodImpl_h
#define modCPositionMethodImpl_h


// Begin local includes

#include <modCMethodImpl.h>

#include <mdmCMouseInfo.h>


// Forward declarations

class mdmCRubberBandInfo;


// Class definition

class modCPositionMethodImpl : public modCMethodImpl
{
public:
    // Constructor.
    modCPositionMethodImpl();

    // Destructor.
    virtual ~modCPositionMethodImpl();

    // Returns the position information.
    const mdmCMouseInfo& Position() { return m_position; }

    // Returns the rubber band information (or 0 if none exists).
    const mdmCRubberBandInfo* RubberBand() { return m_rubberBand; }

    // Replaces the rubber band information with the given information.
    virtual void ResetRubberBand(const mdmCRubberBandInfo* rubberBand);

protected:

    // Sets the position information.
    void SetPosition(const mdmCMouseInfo& pos) { m_position = pos; }

    // Sets the rubber band information.
    void SetRubberBand(const mdmCRubberBandInfo* rubberBand);

    // Data members.
    mdmCMouseInfo m_position; // 24
    mdmCRubberBandInfo* m_rubberBand; // 128, 16
};

#endif  // #ifdef modCPositionMethodImpl_h