/* -*- mode: c++ -*- */
#ifndef gmlSketchWrapper_h
#define gmlSketchWrapper_h

// Begin Local Includes
#include <gmlBaseSketch.h>
#include <clsUid.h>

class gslMatrix;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class gmlSketchWrapper
{
public:

    // rigid transform
    // sheet size
    // grid size
    gmlSketchWrapper(const gslMatrix*, double, double);                  

    gmlSketchWrapper();                   

    // nasty for featureSketch
    // which is not held in repos
    gmlSketchWrapper(const gmlBaseSketch*);

    gmlSketchWrapper & operator=(const gmlSketchWrapper &other) 
    {
        sketchADO = other.sketchADO;
        m_ClsUid = other.m_ClsUid;
        return *this;
    }

    gmlBaseSketch* GetSketch();
    const gmlBaseSketch* ConstGetSketch() const;

    uint GetId() const;
    void SetId(uint);

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    gmlBaseSketchAdo sketchADO;

public:
    // Messaging/Database interface
    gmlSketchWrapper( const clsReadVisitor & );
    virtual void DBWrite( const clsWriteVisitor & ) const;
    static void InitializeMetadata( clsClassRegistrar & );

private:
    clsUid m_ClsUid;
};


#endif
