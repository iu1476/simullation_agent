/* -*- mode: c++ -*- */
#ifndef attAttrib_h
#define attAttrib_h

// Begin local includes
#include <typTypeTag.h>


typedef enum
{
    att_EdgeDensityAttrib = 0,
    att_RadialDensityAttrib = 1,
    att_MeshRegionAttrib = 2,
    att_ElemTypeAttribs = 3,
    att_AuxGMAttrib = 4,
    att_MeshabilityAttribs = 5,
    att_GeomAcceptAttrib = 6,
    att_MeshabilityGraphAttrib = 7,
    att_DiscreteEntityAttrib = 8,
    att_UnknownAttrib = 9
} attAttribType;

//
// Constants
//

//
// Class definition
//
class gmlGeometricComponent;
class gmlGeometricModel;

class attAttrib
{
public:

    attAttrib(attAttribType);

    attAttrib(const gmlGeometricComponent*, attAttribType);

    attAttrib(const gmlGeometricModel*, attAttribType);

    virtual ~attAttrib();

    // Member functions


    // Data enquiry routines

    attAttrib* Next() const { return _next_ptr; }

    attAttrib* Previous() const { return _prev_ptr; }

    const gmlGeometricComponent* GCOwner() const;

    const gmlGeometricModel* GMOwner() const;

    bool OwnerIsGC() const;

    bool OwnerIsGM() const;

    attAttribType AttribType() const { return _attrib_type; }

    virtual void CopyTo(const gmlGeometricComponent*) = 0; // Performs a deep copy

    void SetNext(attAttrib*);

    void SetPrevious(attAttrib*);


    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

protected:


    const gmlGeometricComponent* _gc_owner; // 8, 1

    const gmlGeometricModel* _gm_owner; // 16, 2

    attAttrib* _next_ptr; // 24, 3

    attAttrib* _prev_ptr; // 32, 4

private:

    attAttribType _attrib_type; // 40£¬ 10

};

#endif  // #ifdef attAttrib_h