/* -*- mode: c++ -*- */
#ifndef ifrModelFragment_h
#define ifrModelFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// Class Name: ifrModelFragment
// 
// Description:  Input File Reader Model Fragment.  Attach methods to model
//               here.
//

// Begin Local Includes

#include <basModelFragment.h>
#include <gdyTypes.h>

// Forward Declarations
class asoFCollector;
class odiKModel;
class odiKPart;
class odiKPartInstance;
class odiKAssembly;
class asoKAssembly;
class asoFPartInstance;
class ptoKPart;
class ftrFeatureList;

template <class A, class B> class cowMap;
typedef cowMap<int, int> cowMapInt2Int;

class ifrModelFragment : public basModelFragment
{
public:

    ifrModelFragment();
    ~ifrModelFragment();

    virtual omuPrimitive* Copy() const;

    omuPrimitive* OrphanMeshPartFromKeyword(omuArguments&);
    omuPrimitive* ImportModelDataFromOdb(omuArguments&);
    omuPrimitive* ImportModelFromInputFile(omuArguments& args);
    omuPrimitive* RigidPartMeshFromKeyword(omuArguments& args);

private:

    void AmplitudesFromOdb(const odiKModel*, basMdb&);
    void BeamProfilesFromOdb(const odiKModel*, basMdb&);
    void AssemblySetsFromOdb(const odiKModel*,
        asoKAssembly& newAssembly,
        basNewModel& bModel,
        const cowMapInt2Int&,
        const odiKAssembly&);
    void AssemblyMeshFromOdb(const odiKModel* model,
        asoKAssembly& newAssembly,
        cowMapInt2Int& instIds,
        cowMapInt2Int& refPtIds,
        int odbMeshIndex);
    void ConstraintsFromOdb(const odiKModel* model,
        basMdb& mdb,
        cowMapInt2Int& refPtIds);
    void InteractionPropertiesFromOdb(const odiKModel*, basMdb&);
    void MaterialsFromOdb(const odiKModel*, basMdb&);
    void FiltersFromOdb(const odiKModel*, basMdb&);
    int PartInstanceFromOdb(const odiKModel* model,
        ftrFeatureList*, int,
        const QString&,
        const QString&,
        const odiKPartInstance&);
    int PartFromOdb(ptoKPart&, const odiKPart&,
        const QString&, int, const odiKModel*,
        basNewModel& bModel);
    void PartFromOdb(ptoKPart& newPart,
        const odiKPart& odbPart,
        const odiKModel* model,
        basNewModel& bModel);
    void SectionsFromOdb(const odiKModel*, basMdb&);

    void AssignProperties(basMdb&, ptoKPart&, const odiKPart&,
        const odiKPartInstance&);
    void AssignProperties(basMdb&, ptoKPart&, const odiKPart&);

    void SetInstanceTransform(const odiKModel* model,
        asoFPartInstance*,
        asoFCollector*,
        const odiKPartInstance&);

    int GasketSolidElementNodeIndex(const QString&, int, int) const;
};


#endif  // #ifdef ifrModelFragment_h