/*   -*- mode: c++ -*-   */
#ifndef aifConstraintBuilder_h
#define aifConstraintBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifConstraintBuilder.h
//
// Description:  Builder component for converting amplitudes
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>
#include <aifComment.h>
#include <aifBlockHeader.h>

// Forward declarations
class aifModelInfo;
class kcoCTie;
class rgnCRegion;

// Class definition

class aifConstraintBuilder: public akwBuilderComponent
{
public:

    aifConstraintBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

private:
    QString RegionName(const rgnCRegion& r) const;

    aifBlockHeader blockHeader;

};

#endif /* aifConstraintBuilder_h */
