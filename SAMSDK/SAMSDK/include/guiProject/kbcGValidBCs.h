/* -*- mode: c++ -*- */
#ifndef kbcGValidBCs_h
#define kbcGValidBCs_h

// Includes

// Begin local includes

// Forward declarations

#include <cowListString.h>
#include <cowBtreeStringListString.h>

// Enumerations

//
// WARNING: These enum's HAVE to be in the same order as the GUI...
//
enum kbcGGeneralTitlesEnm
{
    kbcG_Symmetry,
    kbcG_Displacement,
    kbcG_Velocity,
    kbcG_Acceleration,
    kbcG_NormalVibrationVelocity,
    kbcG_AcousticPressure,
	kbcG_Submodel,
};

// Class definition

class kbcGValidBCs
{
public:
    kbcGValidBCs();
    ~kbcGValidBCs();

    // Return and destroy instance for this singleton

    static const kbcGValidBCs* TheInstance();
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

    static kbcGValidBCs* theInstance;

    // Special data members
    cowListString generalTitles; // 0, 0
    cowBtreeStringListString specificTitles; // 32
};

#endif    // kbcGValidBCs_h