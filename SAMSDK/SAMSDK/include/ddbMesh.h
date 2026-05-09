/* -*- mode: c++ -*- */
#ifndef ddbMesh_h
#define ddbMesh_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbMesh.h
//
// Description:  mesh object on ddb
//
// Includes

// Begin local includes
#include <cowCOW.h>
#include <cowListInt.h>
#include <odiKModel.h>
#include <odiKMeshShortcut.h>
#include <ddbElementArgList.h>
#include <ddbSetList.h>
#include <ddbSubsetStruct.h>

//Forward Decl
class utiCoordCont3D;
class ddbSet;
class ddbNodeData;
class ddbNode;
class ddbNodeArg;
class ddbElementData;
class ddbDatum;
class ddbDatumCsys;
class ddbDatumContainer;
class ddbElemCtrlParams;
class ddbModel;

// Class definition

class ddbMesh
{
public:
    ddbMesh(const odiKMeshShortcut& sc);

    const odiKMesh& mesh() const;

    ddbSet elset(const QString&);
    ddbSet nset(const QString&);
    ddbSet surface(const QString&);

    int partIndex() const;

    ddbSet Elset(const QString& name,
        const cowListInt& members,
        bool internal = false);
    ddbSet Nset(const QString& name,
        const cowListInt& members,
        bool internal = false,
        bool unsorted = false);
    ddbSet Surface(const QString& name,
        const ddbSubsetStructList& subsets,
        bool internal = false);

    odiKMeshShortcut Shortcut() const { return shortcut; }
    void addNodes(const cowListInt& labels,
        const cow2DArrayDouble& coords,
        const QString& setName = QString(),
        bool unsorted = false);
    void addNodes(const ddbNodeArg& nodeArg,
        const QString& setName = QString(),
        bool unsorted = false);
    void addElements(const QString& type,
        const cowListInt& labels,
        const cow2DArrayInt& connectivity,
        const QString& setName = QString());
    void addElements(const ddbElementArg& elArg,
        const QString& setName = QString(),
        bool useNodeIndices = false);
    void addElements(const ddbElementArgList& elArgList,
        const QString& setName = QString());

    int numSets() const;
    int meshIndex() const;

    ddbSetList set();
    ddbSet set(const QString& name, resSetTypeEnm type);
    bool hasSet(const QString& name, resSetTypeEnm type) const;

    ddbNodeData nodeData() const;
    ddbNode node(const int& meshNodeIndex);

    ddbElementData elementData() const;

    int classIndexFromMeshLabel(int meshLabel) const;

    void SetElemCtrlParams(int elemClassId,
        const ddbElemCtrlParams& cp);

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
    ddbModel model() const;
private:
    odiKMeshShortcut shortcut;

};
// Define class handler
COWCOW_DECL(ddbMesh);

#endif // ddbMesh_h