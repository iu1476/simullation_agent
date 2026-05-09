/* -*- mode: c++ -*- */
#ifndef kloGValidLoads_h
#define kloGValidLoads_h

// Includes

// Begin local includes

// Forward declarations

#include <cowListString.h>
#include <cowBtreeStringListString.h>

// Enumerations

//
// WARNING: These enum's HAVE to be in the same order as the GUI...
//
enum kloGGeneralTitlesEnm
{
    kloG_ConcentratedForce,
    kloG_Moment,
    kloG_Pressure,
    kloG_ShellEdgeLoad,
    kloG_BodyForce,
    kloG_LineLoad,
    kloG_Gravity,
    kloG_InertiaRelief,
    kloG_InwardVolumeAcceleration,
	kloG_RotationalBodyForce,
    kloG_UNEXPLoad
};

// Class definition

class kloGValidLoads
{
public:
    kloGValidLoads();
    ~kloGValidLoads();

    // Return and destroy instance for this singleton

    static const kloGValidLoads* TheInstance();
    static void Finalize();

    // Functions for getting menu titles

    const cowListString& GeneralTitles() const { return generalTitles; }
    const cowBtreeStringListString& SpecificTitles() const
    {
        return specificTitles;
    }

    const QString& GeneralTitles(uint i) const
    {
        return generalTitles.ConstGet(i);
    }
    const cowListString& SpecificTitles(uint i) const;
    const QString& SpecificTitles(uint i, uint j) const;

private:

    static kloGValidLoads* theInstance;

    // Special data members
    cowListString generalTitles; // 0, 0
    cowBtreeStringListString specificTitles; // 32
};

#endif    // kloGValidLoads_h