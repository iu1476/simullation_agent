/*   -*- mode: c++ -*-   */
#ifndef aifBoundaryConditionBuilder_h
#define aifBoundaryConditionBuilder_h

//
// File Name: aifBoundaryConditionBuilder.h
//
// Description:  Builder component for converting boundary conditions.
//

// Includes

// Forward declarations
class aifModelInfo;
class kbcCBC;
class kloCBoltLoad;

// Begin local includes

#include <akwBuilderComponent.h>
#include <aifBlockHeader.h>
#include <aifBCOpStatus.h>
#include <aifBoundarySubmodelList.h>
#include <kbcCTypeTable.h>



// Class definition

class aifBoundaryConditionBuilder: public akwBuilderComponent
{
  public:

    aifBoundaryConditionBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

  private:

    static QString Comment(const kbcCBC& bc,const QString& bcName,
			      typTypeTag tag,
			      const QString& lcName,
			      const float& scaleFactor);
    
    static QString Comment(const QString& bcName,
			      typTypeTag tag,
			      const QString& lcName,
			      const float& scaleFactor);

    void CreateEmptyBCs(const QString &stepName,
                        const cowListString &loadCaseNames);

    void CreateAllBCs(const QString &stepName);
    void AllBCDetails(const kbcCBC& bc,
                      const QString& bcName,
                      const QString &stepName,
                      const QString& loadCaseName,
                      const float& scaleFactor=1.);

    // Returns a list of load cases for which bolt load bc's were written
    cowListString CreateBoltLoadBCs(const QString &stepName);

    // Returns true if a bc is created
    bool BoltLoadBCDetails(const kloCLoad& load,
                           const QString& loadName,
                           const QString &stepName,
                           const QString& loadCaseName,
                           const float& scaleFactor=1.);

    void CreateBCCard(const QString& bcName,
		      const kbcCBC& bc,
		      const QString& stepName,
		      bool opEqualsMod,
                      const QString& loadCaseName,
                      const float& scaleFactor=1.);

    void CreateBCCard(const QString& name,
		      const kloCBoltLoad& bl,
		      const QString& stepName,
		      bool opEqualsMod,
                      const QString& loadCaseName,
                      const float& scaleFactor=1.);

    cowListString specialSetNameList;

    void CreateSubmodelKwds();

    void ConfigureOpStatus();

    aifBoundarySubmodelList submodelBCs;

    aifBlockHeader bcHeader;
    aifBCOpStatus  bcOpStatus;

};

#endif /* aifBoundaryConditionBuilder_h */
