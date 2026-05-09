/* -*- mode: c++ -*- */
#ifndef ddbPart_h
#define ddbPart_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <cowListInt.h>
#include <cow2DArrayDouble.h>
#include <cow2DArrayInt.h>
#include <cowCOW.h>

#include <odiKPartShortcut.h>
#include <odiKMeshShortcut.h>
#include <odiKModel.h>

#include <resTypes.h>

#include <ddbSetList.h>
#include <ddbSubsetStruct.h>
#include <ddbElementArgList.h>
#include <ddbElemCtrlParams.h>
#include <ptoCMaterialOrientation.h>
#include <ptoCBeamOrientation.h>

//
// SECTION: Forward declarations
//
class kseCSection;
ddrSHORTCUT_DECL(kseCSection, kseCSectionShortcut);

class shpAnalyticRigidSurfaceData;
class ddbMesh;
class ddbElementArg;
class ddbNodeArg;
class ddbSet;
class ddbMaterialOrientation;
class ddbMaterialOrientationContainer;
typedef ddbMaterialOrientation ddbRebarOrientation;
typedef ddbMaterialOrientationContainer ddbRebarOrientationContainer;
class ddbBeamOrientation;
class ddbBeamOrientationContainer;
class ddbDatum;
class ddbDatumCsys;
class ddbDatumContainer;
//class ddbElemCtrlParams;
//
// SECTION: Class definition for ddbPart
//

class ddbPart
{
public:
    ddbPart(odiKPartShortcut sc);
    ~ddbPart();

    const QString& name() const;
    bdoSpace space() const;
    bdoAnalysis type() const;
    void setType(bdoAnalysis type);

    void AnalyticRigidSurface(const shpAnalyticRigidSurfaceData& data);

    const shpAnalyticRigidSurfaceData& analyticRigidSurface(
        int classIndex,
        int elemIndex
    ) const;

    odiKPartShortcut  Shortcut() const { return  shortcut; }

    bool operator== (ddbPart& rhs);
    bool operator!= (ddbPart& rhs);
    void addElements(
        const QString& type,
        const cowListInt& labels,
        const cow2DArrayInt& connectivity,
        const QString& setName = QString(),
        const ddbElemCtrlParams& elemCtrls = ddbElemCtrlParams()
    );

    void addElements(
        const ddbElementArg& elArg,
        const QString& setName = QString(),
        const ddbElemCtrlParams& elemCtrls = ddbElemCtrlParams()
    );

    void addElements(const ddbElementArgList& elArgList,
        const QString& setName = QString());

    void addNodes(const cowListInt& labels,
        const cow2DArrayDouble& coords,
        const QString& setName = QString());
    void addNodes(const ddbNodeArg& nodeArg,
        const QString& setName = QString());

    ddbSet Elset(const QString& name,
        const cowListInt& members,
        bool internal = false) const;

    ddbSet Nset(const QString& name,
        const cowListInt& members,
        bool internal = false) const;

    ddbSet Surface(const QString& name,
        const ddbSubsetStructList& sets,
        bool internal = false,
        int meshIndex = -1) const; //HACK: for ARS with alien refnode

    ddbSet surface(const QString& name) const;
    ddbSet elset(const QString& name) const;
    ddbSet nset(const QString& name) const;

    ddbSetList set() const;
    ddbSet set(const QString& name, resSetTypeEnm type) const;

    void assignSection(const ddbSet& set,
        const kseCSectionShortcut& section);

    bool hasMesh() const;

    ddbMesh  mesh() const;

    odiKMeshInMeshContainerShortcut  MeshShortCut() const;

    int GetMeshIndex() const;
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

    void assignMaterialOrientation(const ddbSet& set,
        const ddbDatum& csys,
        ptoCMaterialOrientation::axisEnm direction = ptoCMaterialOrientation::AXIS_1,
        float angle = 0,
        ptoCMaterialOrientation::stackDirectionEnm stack = ptoCMaterialOrientation::STACK_3);
    ddbMaterialOrientation materialOrientation(int index) const;
    ddbMaterialOrientationContainer materialOrientations() const;

    void assignRebarOrientation(const ddbSet& set,
        const ddbDatum& csys,
        ptoCMaterialOrientation::axisEnm direction = ptoCMaterialOrientation::AXIS_1,
        float angle = 0);
    ddbRebarOrientation rebarOrientation(int index) const;
    ddbRebarOrientationContainer rebarOrientations() const;

    void assignBeamOrientation(const ddbSet& set,
        ptoCBeamOrientation::methodEnm method,
        const gslVector& vector);
    ddbBeamOrientation beamOrientation(int index) const;
    ddbBeamOrientationContainer beamOrientations() const;

    void setSolverInput(const QString& solverInput);
    QString solverInput() const;

protected:
    void checkMesh() const;
    odiKPartShortcut  shortcut;
};

COWCOW_DECL(ddbPart);

#endif // #ifndef ddbPart_h