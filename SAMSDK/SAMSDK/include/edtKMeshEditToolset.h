/* -*- mode: c++ -*- */
#ifndef edtKMeshEditToolset_h
#define edtKMeshEditToolset_h

//
// Begin Local Includes
//
#include <edtKModeFactory.h>
#include <omiSingleton.h>

//
// Forward Declarations
//
class edtKPytModule;
class brpMeshQueryDelete;
//
// Class definition
//

class edtKMeshEditToolset : public omiSingleton<edtKMeshEditToolset>
{
    friend class omiSingleton<edtKMeshEditToolset>;
    edtKMeshEditToolset();

public:
    ~edtKMeshEditToolset();
    static edtKMeshEditToolset* TheToolset();
    //
    // Get Python module of the toolset
    //
    edtKPytModule* PytModule() { return pytModule; }

    void RegisterNativeMeshQueryTool(brpMeshQueryDelete* qt);
    brpMeshQueryDelete* GetNativeMeshQueryTool() const { return nativeMeshQueryTool; }
    int GetElementType() const;
    void SetElementType(const int element_type);

private:

    static edtKMeshEditToolset* TheInstance;   // singleton

    edtKPytModule* pytModule;     // python module

    edtKModeFactory factory;

    brpMeshQueryDelete* nativeMeshQueryTool;

    // used in creation of elements
    // type of element
    // an element can be one of the followings
    // "Line 2","Line 3","Tri 3","Tri 6","Quad 4","Quad 8","Tet 4","Tet 10",
    // "Wedge 6","Wedge 15","Hex 8","Hex 20"
    int element_type;

};

#endif  // #ifdef edtKMeshEditToolset_h