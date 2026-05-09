/*   -*- mode: c++ -*-   */
#ifndef aifRegionBuilder_h
#define aifRegionBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifRegionBuilder.h
//
// Description:  Creates solver keywords for nsets, elsets, surfaces
// for a full model analysis
//


// Includes

// Begin local includes

#include <akwBuilderComponent.h>
/*
#include <ddbDDBSet.h>
*/
#include <cowListInt.h>
#include <cowListString.h>
#include <rgnCRegionList.h>

// Forward declarations
class aifModelInfo;
class mshDiscreteFace;
class asoFPartInstance;

// Class definition

class aifRegionBuilder: public akwBuilderComponent
{
  public:

    aifRegionBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

  private:
    bool restart;

    void CreatePartSets(const asoFPartInstance* pi);
    void CreateAssemblySets();

    void CreateRigidInstances();
    void CreateContactNodeSets();
    void CreatePartSurfaceDefinitions(const asoFPartInstance* pi);
    void CreateAssemblySurfaceDefinitions();
    void CreateSurfaceProperties();
    void CreateAutoTiedSurfaces();

    rgnCRegionList surfaceWithProps; // Surfaces that have properties
    cowListString surfaceProps; // Name of surface property

    void AssociatePropertyToSurface();
    void CreateAutoTiedSurface(
        uint, const mshDiscreteFace*&, const QString&);
    cowListInt InstanceIds(const rgnCRegion& r) const;
    QString GetSurfaceProperty( const rgnCRegion& r) const;

    bool IsNewSet(QString setName, rgnCSetType t) const;
    /*
	ddbDDBSet ddbSets;
	*/
    bool RigidIsothermal() const;

};

#endif /* aifRegionBuilder_h */
