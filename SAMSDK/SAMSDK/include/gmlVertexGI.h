/* -*- mode: c++ -*- */
#ifndef gmlVertexGI_h
#define gmlVertexGI_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes


#include <gmlGeometricComponent.h>
#include <gslPoint.h>
#include <gmlCompType.h>
#include <typTypeTag.h>
#include <clsUid.h>

class aioostream;
class gmlCoedgeGI;
class gmlFaceGI;
class gslBBox;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

struct caxDisplayMesh;

//
// Constants
//

//
// Class definition
//

class gmlVertexGI : public gmlGeometricComponent
{

public:
    // Constructors, Destructor
    // constructor for a gmlVertexGI with an CAX representation
    gmlVertexGI(gmlGeometricModel&,     // owner of this GC
        caxENTITY const         // CAX representation
    );


    virtual gmlGeometricComponent* Copy(gmlGeometricModel&, // Owner of the new gc
        void* const          // Acis rep of the new GC
    ) const;

    ~gmlVertexGI();

    // Operators 

    //    gmlVertexGI& operator=(const gmlVertexGI&);
    bool operator==(const gmlVertexGI&) const;
    bool operator!=(const gmlVertexGI&) const;

    static gmlGeometricComponent* ConstructComp(gmlGeometricModel&, void*);

    // Member functions
    // BEGIN CODE GRABBER BLOCK
    virtual gdyCompHitType GetGdyType() const { return gdy_GeomVertHitEnm; }


    virtual caxBBox GetCaxBox()const;
    int CompMask() const { return cax_VERTEX_MASK; }
    virtual gmlCompType CompType() const { return gml_VERTEX_TYPE; }

    // returns the coordinates of this vertex
    void GetCoords(gslPoint&) const;
    void GetCoords(double[3]) const;

    virtual int NumberOfCircuits() const;
    virtual const gmlCoedgeGI** GetCircuitCoedges(int& num_coeds) const;

    virtual caxDisplayMesh* DisplayMesh() const;
    virtual caxDisplayMesh* GetFacets();

    void Print(aioostream&) const;

    // Does this component represent a body in physical sense (ie is this 
    // component of highest dimension in its model)
    bool IsBodyCandidate() const;

    virtual bool IsVirtualTopology() const { return false; }
    virtual bool IsVirtualTopologyByCombine() const { return false; }

    void RewireDisplayMesh();

    // returns the point
    virtual gslPoint GetArbitraryPointIn() const;
    caxContainment PointContainment(const gslPoint&) const;
    // accuracy is not inplemented in this virtual function
    virtual void GetMassProp(gslPoint& centroid, double& size, double accuracy = 1e-6) const;

    // compute the angle between the coedges that share the vertex
    virtual bool GetAngleBetweenEdges(const gmlCoedgeGI* ce1,
        const gmlCoedgeGI* ce2,
        double& angle) const;

    /// Returns tolerance if vertex is tolerant
    bool IsTolerant(double& tolerance)const;

public:
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    /* todo
    gmlVertexGI* DeepCopy() const
    {
        return (gmlVertexGI*)(this->gmlGeometricComponent::DeepCopy());
    }
    */

    // END CODE GRABBER BLOCK
private:

    const caxVERTEX		constCaxVertex() const;

public:

    // Messaging/Database interface
    gmlVertexGI(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;

};

#endif  // #ifdef gmlVertexGI_h