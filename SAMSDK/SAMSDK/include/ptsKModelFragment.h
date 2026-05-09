/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptsK_ModelFragment.h
// 
// Description:
//
//     
//


#ifndef ptsKModelFragment_h
#define ptsKModelFragment_h

//
// Begin Local Includes
//
#include <QString>
#include <basModelFragment.h>
//#include <ftsK_FeatureOptionsIntObj.h>
//
// Forward Declarations
//
class bmeElementClass;
class ptoKPart;

//
// Class definition
//

class ptsKModelFragment : public basModelFragment
{
public:
    // Constructors, Destructor

    ptsKModelFragment();
    ptsKModelFragment(const ptsKModelFragment&);
    ~ptsKModelFragment();

    //
    // Overridden virtual copy constructor
    //
    omuPrimitive* Copy() const;

    omuPrimitive* PartConstructor(omuArguments&);
    omuPrimitive* PartFromGeometryFile(omuArguments&);
    omuPrimitive* PartFromAcis(omuArguments&);

    omuPrimitive* PartFromODB(omuArguments&);
    omuPrimitive* PartFromOdb(omuArguments&);
    omuPrimitive* PartFromSection3DMeshByPlane(omuArguments&);
    omuPrimitive* PartFromExtrude2DMesh(omuArguments&);
    omuPrimitive* PartFromMeshMirror(omuArguments&);
    omuPrimitive* PartMeshToGeometry(omuArguments&);
    omuPrimitive* OrphanMeshPart(omuArguments&);
    omuPrimitive* PartFromLumps(omuArguments&);
    omuPrimitive* FreeAcisMemory(omuArguments&);
    omuPrimitive* GetPart();
    omuPrimitive* GetFeatureOptions();

#ifdef _WIN32
	omuPrimitive* PartFromIges(omuArguments&);
    omuPrimitive* PartFromStep(omuArguments&);
    omuPrimitive* PartFromSTL(omuArguments&);
#endif

    virtual omuPrimitive* CallMethod(
        const char* path,
        const char* methodName,
        omuArguments& args)const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

private:
    // check that the shape characteristics of the given element type class are
    // compatible w.r.t the part's type & dimn?
    QString ValidateElementClass(const bmeElementClass* elClass,
        ptoKPart& part) const;

    void FixCmdHistory(const QString& name);
};

#endif  // #ifdef ptsK_ModelFragment_h
