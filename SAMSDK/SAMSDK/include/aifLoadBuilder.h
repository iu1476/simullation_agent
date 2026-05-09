/* -*- mode: c++ -*- */
#ifndef aifLoadBuilder_h
#define aifLoadBuilder_h

//
// Class: aifLoadBuilder
//
// Description:  Builder component for converting loads
//

// Includes

// Forward declarations
class aifModelInfo;
class kloCLoad;
class kloCInertiaRelief;
//class kloCForce;
//class kloCBoltLoad;
//class rgnCRegion;

// Begin local includes

#include <akwBuilderComponent.h>
#include <aifBlockHeader.h>
#include <aifLoadOpStatus.h>
//#include <kinCInteraction.h>  //to do 
//#include <aifLoadSubmodelList.h>

// Class definition

class aifLoadBuilder: public akwBuilderComponent
{
  public:

    aifLoadBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

  private:

    void BuildPretensionSections();
    void BuildLoadsHistory();
    void ConfigureOpStatus();
    void CreateLoadCard(const QString&,
			const kloCLoad&,
			const QString& stepName);
    void AddOrientationForIRLoad(const QString& stepName,
				 const kloCInertiaRelief& ir,
				 const QString& loadName);

    bool CheckForUniqueIRLoad(const QString& loadName,
                              const QString& stepName) const;
    void CreateSubmodelKwds();

    void LoadCardDetails(
	const QString&,
	const kloCLoad&,
	const QString& stepName,
	const QString& loadCaseName,
    const bool,
    const int,
	const float& scaleFactor=1.);

    aifLoadOpStatus loadOpStatus; // 288
    aifBlockHeader loadHeader; // 352
//    aifLoadSubmodelList submodelLoads;

    bool mbCyclicSymmetryModel;
    //kinCInteractionCOW minteraction; //todo 
};

#endif /* aifLoadBuilder_h */
