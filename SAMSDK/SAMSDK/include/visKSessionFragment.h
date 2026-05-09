/* -*- mode: c++ -*- */
#ifndef visKSessionFragment_h
#define visKSessionFragment_h

//
// Begin Local Includes
//
#include <sesKSessionFragment.h>
#include <visCFieldReportEnums.h>

//
// SECTION: Class definition
//
class visKSessionFragment : public sesKSessionFragment
{
public:
    visKSessionFragment();
    ~visKSessionFragment();

    omuPrimitive* Copy() const;

    //////////////////////////////////////////////////////////////
    //
    // Methods
    //
    omuPrimitive* WriteFieldReport(omuArguments&);
    omuPrimitive* WriteFreeBodyReport(omuArguments&);
    omuPrimitive* StressLinearization(omuArguments&);
    omuPrimitive* PrintModelCache(omuArguments&);
    omuPrimitive* Spectrum(omuArguments&);
    omuPrimitive* CreateFreeBodyFromFaces(omuArguments& args);
    omuPrimitive* CreateFreeBodyFromEdges(omuArguments& args);
    omuPrimitive* CreateFreeBodyFromNE(omuArguments& args);
    omuPrimitive* CreateFreeBodyCopy(omuArguments& args);

    omuPrimitive* SetPathTolerance(omuArguments& args);
    omuPrimitive* GetPathTolerance(omuArguments& args);

    //////////////////////////////////////////////////////////////
    //
    // Members
    //
    omuPrimitive* GetDefaultOdbDisplay();
    omuPrimitive* GetFieldReportOptions();
    omuPrimitive* GetDefaultFieldReportOptions();
    omuPrimitive* GetFreeBodyReportOptions();
    omuPrimitive* GetDefaultFreeBodyReportOptions();
    omuPrimitive* GetViewerOptions();
    omuPrimitive* GetSpectrumRepos();
    omuPrimitive* GetFreeBodies();

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

protected:

private:

};

#endif  // #ifdef visKSessionFragment_h