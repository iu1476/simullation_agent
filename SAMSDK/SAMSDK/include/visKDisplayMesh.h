/* -*- mode: c++ -*- */
#ifndef visKDisplayMesh_h
#define visKDisplayMesh_h

//
// Includes
//

// Begin local includes
#include <omuAtom.h>
#include <gdyDisplayData.h>

// Forward Declarations
class bmeMesh;
class gdyDisplayRep;

class visKDisplayMesh : public gdyDisplayData
{

public:

    // Constructor, Destructor
    visKDisplayMesh(
        uint pagenum,
        uint tstamp,
        const bmeMesh* m,
        const gdyDisplayRep* drep
    );

    virtual ~visKDisplayMesh();

    // Type
    virtual omuAtom Type() const
    {
        return ("visKDisplayMesh");
    }

    virtual omuAtom EvalType() const
    {
        return ("visKDisplayMesh");
    }

    // Access
    const bmeMesh* GetMeshObj() const
    {
        return mesh;
    }

    uint PageNum() const
    {
        return pagenum;
    }

private:

    uint pagenum; // 24, 6
    const bmeMesh* mesh; // 32, 4

    //////////////////
    // Hidden
    visKDisplayMesh(const visKDisplayMesh&);
    visKDisplayMesh& operator=(const visKDisplayMesh&);
    int operator==(const visKDisplayMesh&) const;
    int operator!=(const visKDisplayMesh&) const;
};


#endif  // #ifdef visKDisplayMesh_h