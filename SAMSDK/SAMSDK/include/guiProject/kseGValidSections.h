/* -*- mode: c++ -*- */
#ifndef kseGValidSections_h
#define kseGValidSections_h

// Includes

// Begin local includes

// Forward declarations

#include <cowListString.h>
#include <cowBtreeStringListString.h>

// Enumerations

//
// WARNING: These enum's HAVE to be in the same order as the GUI...
//
enum kseGGeneralTitlesEnm
{
    kseG_SOLID,
    kseG_SHELL,
    kseG_BEAM,
    kseG_FLUID,
    kseG_OTHER,
    kseG_NUMBER_GENERAL_TITLES
};

enum kseGSolidTypesEnm
{
    kseG_SOLID_HOMOGENEOUS,
    kseG_PEG,
    kseG_EULERIAN,
    kseG_COMPOSITE_SOLID,
    kseG_NUMBER_SOLID_TYPES
};

enum kseGShellTypesEnm
{
    kseG_SHELL_HOMOGENEOUS,
    kseG_SHELL_COMPOSITE,
    kseG_MEMBRANE,
    kseG_SURFACE,
    kseG_GENERAL_STIFFNESS,
    kseG_NUMBER_SHELL_TYPES
};

enum kseGBeamTypesEnm
{
    kseG_BEAM_BEAM,
    kseG_TRUSS,
    kseG_NUMBER_BEAM_TYPES
};

enum kseGFluidTypesEnm
{
    kseG_FLUID_HOMOGENEOUS
};

enum kseGOtherTypesEnm
{
    //    kseG_ELBOW,
    //    kseG_POINT,
    kseG_GASKET,
    kseG_COHESIVE,
    kseG_ACOUSTIC_INFINITE,
    kseG_ACOUSTIC_INTERFACE,
    kseG_UEL,
    kseG_NUMBER_OTHER_TYPES
};

// Class definition

class kseGValidSections
{
public:
    kseGValidSections();
    ~kseGValidSections();

    // Return and destroy instance for this singleton

    static const kseGValidSections* TheInstance();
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

    static kseGValidSections* theInstance;

    // Special data members
    cowListString generalTitles; // 0, 0
    cowBtreeStringListString specificTitles; // 32
};

#endif    // kseGValidSections_h