/* -*- mode: c++ -*- */
#ifndef gmlCellGI_h
#define gmlCellGI_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <gmlCompType.h>
#include <gmlGeometricComponent.h>

#include <typTypeTag.h>
#include <clsUid.h>

class aioostream;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlFaceGI;
class gslPoint;
class gslBBox;
class gslMatrix;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Constants
//

//
// Class definition
//

class gmlCellGI : public gmlGeometricComponent
{
public:
    // Constructors, Destructor

        // constructor for a gmlCellGI with an CAX representation
    gmlCellGI(gmlGeometricModel&,     // owner of this GC
        caxENTITY const        // CAX representation
    );

    virtual gmlGeometricComponent* Copy(gmlGeometricModel&, // Owner of the new gc
        void* const          // Acis rep of the new GC
    ) const;

    ~gmlCellGI();

    // Operators 

    //    gmlCellGI& operator=(const gmlCellGI&);
    bool operator==(const gmlCellGI&) const;
    bool operator!=(const gmlCellGI&) const;

    // Member functions
    // BEGIN CODE GRABBER BLOCK

    virtual gdyCompHitType GetGdyType() const { return gdy_GeomCellHitEnm; }

    virtual const gmlFaceGI** GetFaces(int& nf) const;
    virtual const gmlCoedgeGI** GetCoedges(int&) const;
    virtual const gmlCoedgeGI** GetEdges(int&) const;
    virtual const gmlVertexGI** GetVertices(int&) const;
    const gmlCellGI** GetAdjacentCells(int& numCells) const;
    virtual int NumFaces() const;
    virtual int NumCoedges() const;
    virtual int NumVertices() const;

    int NumberOfShells() const;

    static gmlGeometricComponent* ConstructComp(gmlGeometricModel&, void*);


    // Does this component represent a body in physical sense (ie is this 
    // component of highest dimension in its model)
    bool IsBodyCandidate() const;

    virtual bool IsVirtualTopology() const { return false; }
    virtual bool IsVirtualTopologyByCombine() const { return false; }


    virtual gslPoint GetArbitraryPointIn() const;
    void ClearArbitraryPointIn() { cellPtDefined = false; }
    caxContainment PointContainment(const gslPoint&) const;
    // accuracy not implemented yet in this virtual function
    virtual void GetMassProp(gslPoint& centroid,
        double& volume,
        double accuracy = 1e-6) const;

    void GetCellMassProp(gslPoint& centroid, double& volume,
        gslMatrix& inertia,
        double accuracy = 1e-6) const;


    void RewireDisplayMesh();
    bool GetSavedPointOnSurface(gslPoint& result) const;

    virtual caxBBox GetCaxBox()const;
    int CompMask() const { return cax_CELL_MASK; }
    virtual gmlCompType CompType() const { return gml_CELL_TYPE; }

    void Print(aioostream&) const;

    // END CODE GRABBER BLOCK
protected:

private:

public:
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    gmlCellGI* DeepCopy() const
    {
        return (gmlCellGI*)(this->gmlGeometricComponent::DeepCopy());
    }

public:

    // Messaging/Database interface
    gmlCellGI(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    // many tools needs to get arbitrary point inside a cell.
    // calculating this point is expensive, so it is very useful to cache it
    bool cellPtDefined;
    gslPoint cellPt;

    clsUid m_ClsUid;
};

#endif  // #ifdef gmlCellGI_h
