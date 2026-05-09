/*   -*- mode: c++ -*-   */
#ifndef aifPartAttributesBuilder_h
#define aifPartAttributesBuilder_h

///////////////////////////////////////////////////////////////////////////////
// Class Name: aifPartAttributesBuilder
// Description: Builder component for converting sections.  This builder
//              generates the *[Solid, Shell, Beam, etc...] Section converters.

// Includes

// Begin local includes
#include <akwBuilderComponent.h>
//#include <bmeElemCtrlMap.h>
#include <bmeProperty.h>
#include <cowListString.h>
#include <cowMapInt2String.h>
#include <cowMapString2String.h>
#include <dtuDatumEnums.h>
//#include <gdyCompositeHitSetMap.h>
#include <kseCSectionContainer.h>
#include <ptoCPartAttributeList.h>
#include <rgnCRegionList.h>
#include <utlBtreeInt2Int.h>
#include <mgtThicknessDataEvaluator.h>
#include <ptoCSectionAssignment.h>

// Forward declarations
class aifModelInfo;
class asoFPartInstance;
class bmeElemCtrlParams;
class bmeMesh;
class kseCSection;
class ptoCMaterialOrientation;
class ptoKPart;
class rgnCRegion;

//Class definition
class aifPartAttributesBuilder: public akwBuilderComponent
{
public:
    aifPartAttributesBuilder(aifModelInfo &);
    ~aifPartAttributesBuilder();

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

    static const char* PartSetString();
    static const char* RegionString();

private:

    void InitializePropertyArray(const asoFPartInstance &);
    void SetSectionsInArray(const asoFPartInstance &);
    void SetElemCtrlInArray(const asoFPartInstance &);
    void SetBeamOriInArray(const asoFPartInstance &);
    void SetMatOriInArray(const asoFPartInstance &);
    void SetRebarOriInArray(const asoFPartInstance &);
    void ProcessPropertyArray(const asoFPartInstance &);
    void CreateSetsAndAttributes(const asoFPartInstance &,const bmeMapPropertyArray &);
    void SetCompositeLayups(const asoFPartInstance &);
    void ProcessCompositeLayupsBasic(const asoFPartInstance &);

    void CreateSection(const asoFPartInstance &, const QString &sectionName,
                       const QString &setName, const int boIndex,const int moIndex,
                       const QString &matOriName, const QString &rebarOriName,
                       const QString &elemCtrlName, const bmeElemCtrlParams &,
                       double offset, const QString &offsetField,
                       const QString &analyticalFieldName,
                       bool forceNodalThickness);

	//增加声学属性
	void CreateAcousticBemSection(const asoFPartInstance &, const QString&sectionName,
		const QString&setName, const kseCSection &,
		const QString&matOriName, const QString&elemCtrlName, const bool &partMeshed,
		const QString &stack);

	void CreateSolidSection(const asoFPartInstance &, const QString&sectionName,
		const QString&setName, const kseCSection &,
		const QString&matOriName, const QString&elemCtrlName,
		const bmeElemCtrlParams &, const bool &partMeshed,
		const QString &stack);

    void CreateShellSection(const asoFPartInstance &,const QString &sectionName,
                            const QString &setName, const kseCSection &,
                            const QString &matOriName, const QString &rebarOriName,
                            const QString &elemCtrlName, const bmeElemCtrlParams &,
                            double offset, const bool &partMeshed, const QString &,
                            const QString &offsetField, const QString &analFldName,
                            bool forceNodalThickness);

    void CreateEulerianSection( const asoFPartInstance &pi,
                            const QString &setName, const kseCSection &section,
                            const QString &matOriName, const QString &elemCtrlName,
                            const bmeElemCtrlParams &, const bool &partMeshed );
    void CreateTrussSection(const asoFPartInstance &,const QString&sectionName,
                            const QString&setName, const kseCSection &,
                            const QString&elemCtrlName,const bmeElemCtrlParams &,
                            const bool &partMeshed);
    void CreateGasketSection(const asoFPartInstance &,const QString&sectionName,
                             const QString&setName,const kseCSection &,
                             const QString&moName,const bmeElemCtrlParams &,
                             const bool &partMeshed);
    void CreateMembraneSection(const asoFPartInstance &,const QString&sectionName,
                               const QString&setName,const kseCSection &,
                               const QString&matOriName,const QString&rebarOriName,
                               const QString&elemCtrlName,const bmeElemCtrlParams &,
                               const bool &partMeshed);
    void CreateSurfaceSection(const asoFPartInstance &,const QString&sectionName,
                              const QString&setName,const kseCSection &,
                              const QString&rebarOriName,const bool &partMeshed);
    void CreateBeamSection(const asoFPartInstance &, const QString &sectionName,
                           const QString &setName, const kseCSection &sect,
                           int boIndex, const bool &partMeshed, const QString& offsetField);
    void CreateRefPointSection(const asoFPartInstance &,const QString&sectionName,
                               const QString&setName, const kseCSection &,
                               const QString&matOriName,const QString&elemCtrlName,
                               const bmeElemCtrlParams &,const bool &partMeshed);
    void CreateCohesiveSection(const asoFPartInstance &,const QString&sectionName,
                               const QString&setName,const kseCSection &,
                               const QString&matOriName,const QString&elemCtrlName,
                               const bmeElemCtrlParams &, const bool &partMeshed);
    void CreateInterfaceSection(const asoFPartInstance &,const QString&sectionName,
                                const QString&setName,const kseCSection &,
                                const bool &partMeshed);
    void CreateMaterialOrientation(const asoFPartInstance &,const ptoCMaterialOrientation &,
                                   const QString&matOriName, const ptoKPart &part,
                                   const bool &partMeshed, const dtuDatumCsysType &,
                                   const QString &discreteFieldName=QString());
    void CreateElementControls();
    void CreateUserOrientations(const asoFPartInstance &);
    void AddToLayupSPMap(const QString& instName,
			 const QString& sectionName,
			 const QString& setName);
    void AppendDiscreteField( const asoFPartInstance &, const QString &,
                                    const cowListString);
    QString CreateDistributionForAnalyticalField(const asoFPartInstance &pi,
                               const QString &fieldName, rgnCRegionList &,
                               const bool partLevelEvaluation, const int location );
    QString PopulateNodalThicknessDiscreteField( const asoFPartInstance &pi,
                              const QString &fieldName, const rgnCRegionList &rgns );
    QString CreateDistributionForDiscreteOrientation( const ptoCMaterialOrientation &mo,
        const QString &moName, const rgnCRegionList &rgns, const asoFPartInstance &pi  );
    QString CreateDistributionForThicknessFromGeometry( const asoFPartInstance &pi,
                    const rgnCRegionList &rgn, const bool partLevel, int secAssignIndex,
                    const mgtThicknessDataEvaluator&);
    QString CreateDistributionForOffsetFromGeometry( const asoFPartInstance &pi,
                    const rgnCRegionList &rgn, const bool partLevel, int secAssignIndex,
                    const mgtThicknessDataEvaluator&);

    //add
    void checkBeamOffsetTypeWrite(const asoFPartInstance& inst,
                    const QString& setName,const kseCSection& sect, const gslVector& nDir,
                    const gslVector& vDir, const QString& n1Field, const QString& offset1Field, const QString& sectionName,
                    const bool& partMeshed,int beamOffsetTypeValue, int n1Type);

    // internal
    QString CreateDistributionForThicknessOrOffsetFromGeometry( const asoFPartInstance &pi,
                    const rgnCRegionList &rgn, const bool partLevel, const int _loc,
                    int secAssignIndex, const mgtThicknessDataEvaluator&);
    // add n1 离散场
    //QString CreateOrientationsSectionFromDis(const asoFPartInstance& pi,
    //    const rgnCRegionList& rgn, const bool partLevel, const int _loc,
    //    int secAssignIndex, const mgtThicknessDataEvaluator&);

    //bmeElemCtrlMap ecMap;
    bmePropertyArray propertyArray; // 312
    int elemCtrlIndex; // 344, 86
    cowListString orientNames, createdSections; // 352, 384
    utlBtreeInt2Int elemLabel2Index, sectionId2Size; // 416; 432
    cowMapInt2String stackingDirections, discreteOrientations; // 448; 472
    cowMapString2String offsetFields; // 496

    kseCSectionContainer aifSections; // 520
    ptoCPartAttributeList *layupAssignments, *layupOrientations; // 672, 84; 680, 85
    int partAssignmentCount, partMatlOrientCount; // 688, 172;672, 173
    bool isAbaqus;
};

#endif /* aifPartAttributesBuilder_h */
