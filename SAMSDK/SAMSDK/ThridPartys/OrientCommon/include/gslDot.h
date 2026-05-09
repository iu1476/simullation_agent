/* -*- mode: c++ -*- */
#ifndef gslDot_h
#define gslDot_h

//
// Includes
//


// Begin local includes
#include <typTypeTag.h>
#include <idbUtils.h>
#include <gslPoint.h>
#include <cowArrayCOW.h>
#include <cowMapUint2Uint.h>
#include <clsUid.h>
#include <omuPrimEnum.h>
#include <omuxoObjVarray.h>

class ftrFeatureList;

//
// Constants
//
// Method types
#ifndef DotMethodDefined
#define DotMethodDefined
enum gslDotMethod
{
    gsl_FROM_POINT,
    gsl_FROM_VERTEX,
    gsl_FROM_DATUM_POINT,
    gsl_FROM_EDGE_PARAM,
    gsl_FROM_FACE_DIM,
    gsl_FROM_EDGE_VTX,
    gsl_FROM_FACE_VTX,
    gsl_FROM_IP_VTX_ONTO_EDGE,
    gsl_FROM_IP_CENTER_OF_EDGE,
    gsl_FROM_IP_MIDPT_OF_EDGE,
    gsl_FROM_NODE,
    gsl_DOT_INVALID,
    gsl_FROM_DATUM_CSYS_ORIGIN // has to be added after 
              // invalid because of database compatibility
};
#endif

OMUPRIMENUM_DECL(gslDotMethod, 1, gslDotMethodConst);

//
// Class definition
//

class gslDot
{
public:
    // Constructors, Destructor

    gslDot(const gslPoint&);     // FROM_POINT method
    gslDot(double, double, double);
    gslDot();			// Default 
    gslDot(int meshIndex, int nodeLabel);

    virtual ~gslDot();
    virtual gslDot* Copy() const;

    // Member functions

    virtual bool Regenerate(const ftrFeatureList*);
    int OwnerFeatID() const;

    int GetParentInstId() const { return _instanceId; }
    virtual int GetEntityId() const;
    void SetParentInstId(int id) { _instanceId = id; }
    void SetEntityId(int id) { _entityId = id; }

    // returns a gdy_HitRecord*
    virtual void* CreateHitRecord(const ftrFeatureList* fl)const { return 0; }

    virtual int NmrParents() const { return 0; }
    virtual int GetNthParentId(int i) const { return 0; }

    // Get and Set for actual point coordinates
    const gslPoint& GetPoint() const;
    void SetValues(const double, const double, const double);

    gslDotMethod GetMethod() const;

    // Hack!
    virtual void SetGeometryData(double param, double d1, double d2) {};
    virtual void GetGeometryData(double& param, double& d1, double& d2)const {};

    // CAE database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    bool                    IsA(typTypeTag) const;

    gslDot* DeepCopy() const 
    {
        return (gslDot*)DDBDeepCopyPtr(this, DynTypeId());
    }

    virtual int GetUserNodeLabel() const { return 0; }

    // Ddb interface    
public:
    gslDot(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
private:
    clsUid m_ClsUid;

protected:

    gslPoint             _point; // 24, 3; 32, 4; 40, 5
    gslDotMethod         _method; // 56, 14
    int                 _instanceId; // 60, 15
    int                 _entityId; // 64, 16

};

//
// Define a COW that can be used to hold gslDot. Since this is a base
// class it must be a cowVirtual.
//
COWARRAYCOW2_DECL(gslDot, cowVirtual);
OMUxoOBJVARRAY_DECL(gslDot, gslDotArray);

#endif  // #ifdef gslDot_h


