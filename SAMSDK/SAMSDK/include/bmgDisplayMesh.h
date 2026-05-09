#ifndef bmgDisplayMesh_h
#define bmgDisplayMesh_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes
#include <omuAtom.h>
#include <gdyDisplayData.h>


// Forward Declarations
class bmeMesh;
class bmgMeshDO;
class omiBlkBitVect;
class gslBBox;


class bmgDisplayMesh : public gdyDisplayData
{

public:

    // Constructor, Destructor
    bmgDisplayMesh(uint pagenum,
        uint tstamp,
        bmgMeshDO* m,
        const gdyDisplayRep* drep);
    virtual ~bmgDisplayMesh();

    // Type
    virtual omuAtom Type() const { return ("bmgDisplayMesh"); }
    virtual omuAtom EvalType() const { return ("mesEvaluatedMesh"); }

    // Access
    const bmgMeshDO* GetMeshDO() const { return meshDO; }
    uint PageNum() const { return pagenum; }

    void ComputeBBox(gslBBox& bbox,
        const omiBlkBitVect* nodeVect,
        const omiBlkBitVect* elemVect)const;

private:

    uint pagenum; // 24, 6
    bmgMeshDO* meshDO; // 32, 4

    //////////////////
    // Hidden
    bmgDisplayMesh(const bmgDisplayMesh&);
    bmgDisplayMesh& operator=(const bmgDisplayMesh&);
    int operator==(const bmgDisplayMesh&) const;
    int operator!=(const bmgDisplayMesh&) const;
};


#endif  // #ifdef bmgDisplayMesh_h