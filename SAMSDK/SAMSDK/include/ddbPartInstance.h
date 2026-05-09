/* -*- mode: c++ -*- */
#ifndef ddbPartInstance_h
#define ddbPartInstance_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <ddbBaseInstance.h>

#include <cowCOW.h>
#include <odiKMeshShortcut.h>
#include <ddbDatumCsys.h>
#include <ddbDatumContainer.h>
#include <ddbElementArgList.h>
#include <ddbSetList.h>
#include <ddbSubsetStruct.h>
/*todo
#include <ptoCMaterialOrientation.h>
*/
// =todo, replace by ptoCMaterialOrientation.h ======================
#include <cow2DArrayDouble.h>

// ==================================================================
#include <ptoCBeamOrientation.h>

//
// Forward Declaration
//
class kseCSection;
ddrSHORTCUT_DECL(kseCSection, kseCSectionShortcut);

class utiCoordCont3D;
class ddbSet;
class ddbNodeData;
class ddbNode;
class ddbNodeArg;
class ddbElementData;
class ddbMesh;
class shpAnalyticRigidSurfaceData;
class shpAnalyticSurface;
class ddbMaterialOrientation;
class ddbMaterialOrientationContainer;
typedef ddbMaterialOrientation ddbRebarOrientation;
typedef ddbMaterialOrientationContainer ddbRebarOrientationContainer;
class ddbBeamOrientation;
class ddbBeamOrientationContainer;
class ddbModel;

//
// Class definition
//

class ddbPartInstance : public ddbBaseInstance
{
public:
    ddbPartInstance(const odiKBaseInstanceShortcut& sc);

    ddbPartInstance(); // needed to allow cow2DArray of these objects


    void AnalyticRigidSurface(shpAnalyticRigidSurfaceData& data);
    const shpAnalyticRigidSurfaceData& analyticRigidSurface(int classIndex,
        int elemIndex,
        int meshIndex = -1) const;
    // interface to add new ARS data
    void AnalyticSurface(shpAnalyticRigidSurfaceData& data);
    void AnalyticSurface(shpAnalyticSurface& data);
    void addNodes(const cowListInt& labels,
        const cow2DArrayDouble& coords,
        const QString& setName = " ",
        bool  unsorted = false);
    void addNodes(const ddbNodeArg& nodeArg,
        const QString& setName = QString(),
        bool  unsorted = false);
    void addElements(const QString& type,
        const cowListInt& labels,
        const cow2DArrayInt& connectivity,
        const QString& setName = QString());
    void addElements(const ddbElementArg& elArg,
        const QString& setName = QString());
    void addElements(const ddbElementArgList& elArgList,
        const QString& setName = QString());

    ddbSet elset(const QString& name) const;
    ddbSet nset(const QString& name) const;
    ddbSet surface(const QString& name) const;

    ddbSetList set() const;
    ddbSet set(int setIndex) const;
    ddbSet set(const QString& name, resSetTypeEnm type) const;
    bool hasSet(const QString& name, resSetTypeEnm type) const;

    // Methods for mesh (part) level sets
    ddbSet Elset(const QString& name,
        const cowListInt& members,
        bool internal = false) const;
    ddbSet Nset(const QString& name,
        const cowListInt& members,
        bool internal = false,
        bool unsorted = false) const;
    ddbSet Surface(const QString& name,
        const ddbSubsetStructList& subsets,
        bool internal = false,
        int meshIndex = -1) const; //HACK: for ARS with alien refnode

    // Methods for instance level sets
    ddbSetList setAdded() const;
    ddbSet AddNset(const QString& name,
        const cowListInt& members,
        bool internal = false,
        bool unsorted = false);
    ddbSet AddElset(const QString& name,
        const cowListInt& members,
        bool internal = false);
    ddbSet AddSurface(const QString& name,
        const ddbSubsetStructList& subsets,
        bool internal = false);
    void checkMeshSet(const QString& name, resSetTypeEnm type) const;

    ddbMesh mesh() const;
    odiKMeshInMeshContainerShortcut MeshShortCut() const;

    ddbNodeData nodeData() const;

    ddbNode node(const int& userLabel) const;

    ddbElementData elementData() const;

    QString   partName() const;
    bdoAnalysis partType() const;

    QString name() const;

    bool isAssemblyInstance() const;
    bool isSectorInstance() const;

    static typTypeTag  TypeId();

    ddbDatumCsys DatumCsys(const QString& name,
        const gslVector& xAxis,
        const gslVector& yAxis,
        const gslVector& zAxix,
        dtuDatumCsysType type = dtu_CARTESIAN,
        const gslPoint& origin = gslPoint());
    ddbDatumCsys DatumCsys(const QString& name,
        const ddbDatumCsys& objectToCopy);
    void DeleteDatumCsys(const QString& name);
    ddbDatumCsys DatumCsys(const QString& name,
        int, float, // additional rotation
        float, float, float, // origin
        float, float, float, // records 4-6 from sldb vol3
        float, float, float, // records 7-9 from sldb vol3
        dtuDatumCsysType type = dtu_CARTESIAN,
        bool zrect = false);
    ddbDatumCsys DatumCsys(const QString& name,
        float, float, float, // records 4-6 from sldb vol3
        float, float, float, // records 7-9 from sldb vol3
        dtuDatumCsysType type = dtu_CARTESIAN,
        bool zrect = false);
    ddbDatum datum(const QString& name) const;
    ddbDatum datum(int datumId) const;
    ddbDatumContainer datums() const;
    QString datumNameFromID(int datumId) const;
    /*todo
    void assignMaterialOrientation(const ddbSet& set,
        const ddbDatum& csys,
        ptoCMaterialOrientation::axisEnm direction = ptoCMaterialOrientation::AXIS_1,
        float angle = 0,
        ptoCMaterialOrientation::stackDirectionEnm stack = ptoCMaterialOrientation::STACK_3);
        */
    ddbMaterialOrientation materialOrientation(int index) const;
    ddbMaterialOrientationContainer materialOrientations() const;
    /*todo
    void assignRebarOrientation(const ddbSet& set,
        const ddbDatum& csys,
        ptoCMaterialOrientation::axisEnm direction = ptoCMaterialOrientation::AXIS_1,
        float angle = 0);
        */
    ddbRebarOrientation rebarOrientation(int index) const;
    ddbRebarOrientationContainer rebarOrientations() const;

    void assignBeamOrientation(const ddbSet& set,
        ptoCBeamOrientation::methodEnm method,
        const gslVector& vector);
    ddbBeamOrientation beamOrientation(int index) const;
    ddbBeamOrientationContainer beamOrientations() const;

    void setSolverInput(const QString& solverInput);
    QString solverInput() const;


private:

};

// Define class handler
COWCOW_DECL(ddbPartInstance);

#endif // ddbPartInstance_h