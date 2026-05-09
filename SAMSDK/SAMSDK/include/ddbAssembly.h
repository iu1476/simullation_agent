/* -*- mode: c++ -*- */
#ifndef ddbAssembly_h
#define ddbAssembly_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbAssembly.h
//
// Description:  assembly class on ddb
//

// Begin local includes
#include <odiKAssemblyShortcut.h>
#include <odiKModel.h>
#include <odiKSetStruct.h>
#include <ddbSetList.h>
#include <cowList.h>
#include <cowArrayCOW.h>
#include <cowMap.h>
#include <ddbScopedElementArgList.h>
#include <ddbSubsetStruct.h>

struct ddbSetStruct
{
    QString partName;
    cowListInt members;
};

COWLIST_ITER_DECL(ddbSetStruct, ddbSetStructList);

typedef odiKSurfStruct ddbSurfStruct;
typedef odiKSurfStructList ddbSurfStructList;

//
// SECTION: Forward Declarations
//
class  ddbInstanceContainer;
class  ddbPartInstance;
class  ddbMesh;
class  ddbNode;
class  ddbNodeArg;

//
// SECTION: Class definition
//

class ddbAssembly
{
public:
    ddbAssembly(const odiKAssemblyShortcut& sc);
    ddbAssembly();

    odiKAssemblyShortcut Shortcut() const { return shortcut; }

    ddbInstanceContainer  instance() const;

    ddbSet elset(const QString&) const;
    ddbSet nset(const QString&) const;
    ddbSet surface(const QString&) const;

    ddbSet Elset(const QString& name,
        const ddbSetStructList& sets,
        bool internal = false);
    ddbSet Nset(const QString& name,
        const ddbSetStructList& sets,
        bool internal = false,
        bool unsorted = false);
    ddbSet Surface(const QString& name,
        const ddbSurfStructList& sets,
        bool internal = false);

    ddbPartInstance partInstance(const QString& name) const;
    bool hasInstance(const QString& name) const;

    int numSets() const;
    ddbSetList set() const;
    ddbSet set(int setIndex) const;
    ddbSet set(const QString&, resSetTypeEnm) const;
    bool setExists(const QString&, resSetTypeEnm) const;
    ddbMesh Mesh(ddbNodeArg& nodes,
        ddbScopedElementArgList& elements);

    ddbMesh mesh() const;

    ddbNode node(const int meshNodeIndex) const;

    bool hasMesh() const;

    void Name(const QString& name);
    const QString& name() const;

    void addNodes(const cowListInt& labels,
        const cow2DArrayDouble& coords,
        const QString& setName = QString());
    void addElements(const QString& type,
        const cowListInt& labels,
        const cow2DArrayInt& connectivity,
        const QString& setName = QString());

    void setSolverInput(const QString& solverInput);
    QString solverInput() const;


private:

    odiKAssemblyShortcut shortcut;
};

// Define class handler
COWARRAYCOW_DECL(ddbAssembly);
COWMAP_ITER_DECL(QString, ddbAssemblyCOW, ddbAssemblyHolder);

#endif // ddbAssembly_h