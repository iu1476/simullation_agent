/*   -*- mode: c++ -*-   */
#ifndef aifSpringBuilder_h
#define aifSpringBuilder_h

///////////////////////////////////////////////////////////////////////////////
// File Name: aifSpringBuilder.h
// Description:  Creates solver keywords for nsets, elsets, surfaces
// for a full model analysis
//


// Includes

// Begin local includes
#include <akwBuilderComponent.h>
#include <cowMapInt2ListInt.h>
#include <akwKeyword.h>

// Forward declarations
class asoFPartInstance;
class aifModelInfo;
class ftrPrimaryObject;
class ftrFeatureList;
class kefCSpring;

// Class definition

class aifSpringBuilder: public akwBuilderComponent
{
public:
    aifSpringBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

private:
    void CreatePartSprings(const asoFPartInstance* pi, const bool&);
    void CreateAssemblySprings();

    void CreateSprings(const ftrPrimaryObject&, int instId, const bool&);

    akwKeywordList SpringToGround(const kefCSpring& ef,
        const ftrPrimaryObject &owner,
        const QString &sprPropName, const QString &dashPropName,
        const int ownerId,const QString &ownerName, const bool &ownerIsPart,
        const bool&) const;

    akwKeywordList TwoPointSpring(const kefCSpring& ef,
        const ftrPrimaryObject &owner,
        const QString &sprPropName, const QString &dashPropName,
        const int ownerId,const QString &ownerName, const bool &ownerIsPart,
        const bool&) const;

    bool restart;
};

#endif /* aifSpringBuilder_h */
