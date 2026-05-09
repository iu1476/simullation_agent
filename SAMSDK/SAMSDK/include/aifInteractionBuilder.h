/*   -*- mode: c++ -*-   */
#ifndef aifInteractionBuilder_h
#define aifInteractionBuilder_h


// Begin local includes
#include <aifBlockHeader.h>
#include <aifInteractionOpStatus.h>
#include <aifSmoothDataList.h>
#include <akwBuilderComponent.h>
#include <cowListBool.h>
#include <cowListString.h>
#include <gdyCompositeHitSet.h>
#include <gslPoint.h>
#include <cowListDouble.h>

/*
to do 
#include <kinCIPContainer.h>
#include <kinCOtherIP.h>

*/
// Forward declarations
class aifComment;
class aifModelInfo;
class asoFDPartInstance;
class ftrEvaluatedRep;
class gmlVertexGI;
class kinCCavityRadiation;
class kinCContactExp;
class kinCContactStd;
class kinCCyclicSymmetry;
class kinCElasticFoundation;
class kinCFSICosimulation;
class kinCInteraction;
class kinCModelChange;
class kinCPressurePenetration;
class kinCSelfContactStd;
class kinCSelfContactXpl;
class kinCStdXplCosimulation;
class kinCStdXplCosimulationState;
class kinCSurfaceToSurfaceContactStd;
class kinCSurfaceToSurfaceContactXpl;
class kinCXFEMCrackGrowth;
class kprCStep;
class mshDiscreteFace;
class rgnCRegion;
class rgnFGeomSet;


// Class definition
class aifInteractionBuilder: public akwBuilderComponent
{
  public:

    aifInteractionBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

  private:

    void CreateActuatorSensorElements( );
    void CreateActuatorSensorInteractions();
    void CreateInteractionProperties();
    void CreateInitializations();
    void CreateInteractionHistory();

    void CreateWholeModelSurface(gdyCompositeHitSet* &cmpHitSet);
    
	bool CreateSmoothingAsgmts(const QString& itnName,
	    const rgnCRegion& surf, const QString& smoothType,
	    aifSmoothDataList& dataList, int count);
    
	void BuildGCSmoothingList(const QString& itnName,
	const rgnCRegion& geometrySurface, cowListString& surfNameList,
	int count, cowListBool& isSphericalList,
	cowListDouble& xaList, cowListDouble& yaList, cowListDouble& zaList,
	cowListDouble& xbList, cowListDouble& ybList, cowListDouble& zbList,
	gdyCompositeHitSet* cmpHitSet=NULL);

    QString AddSurfaceSmoothing(const QString& itnName,
	    const rgnCRegion& masterSurface, const rgnCRegion& slaveSurface);
    void BuildSurfaceSmoothingList(const QString& itnName,
				 const rgnCRegion& geometrySurface, bool isMaster,
				 cowListString& masterNameList, cowListString& slaveNameList,
				 cowListBool& isSphericalList, cowListBool& isRevolutionList,
				 cowListDouble& xaList, cowListDouble& yaList, cowListDouble& zaList,
				 cowListDouble& xbList, cowListDouble& ybList, cowListDouble& zbList);

    void SurfaceToSurfaceContactStdHistory(
        const kinCSurfaceToSurfaceContactStd&, const QString& name,
	const aifComment& comment);
    void SelfContactStdHistory(
        const kinCSelfContactStd&, const QString& name,
	const aifComment& comment);
    void ElasticFoundationHistory(
        const kinCElasticFoundation&, const QString& name,
	const aifComment& comment);
    void SurfaceToSurfaceContactXplHistory(
        const kinCSurfaceToSurfaceContactXpl&, const QString& name,
	const aifComment& comment);
    void SelfContactXplHistory(
        const kinCSelfContactXpl&, const QString& name,
	const aifComment& comment);
    void CavityRadiationHistory(
        const kinCCavityRadiation&, const QString& name,
	const aifComment& comment);
    void ContactExpHistory(const kinCContactExp&, const QString& name,
	const aifComment& comment);
    void ContactStdHistory(const kinCContactStd&, const QString& name,
	const aifComment& comment);
    void CrackGrowthHistory(const kinCXFEMCrackGrowth&, const QString& name,
	const aifComment& comment);
    void CyclicSymmetryHistory(const kinCCyclicSymmetry&, const QString&,
        const aifComment&);
    void StdXplCosimulationHistory(const kinCStdXplCosimulation &,
                                   const QString &name, const aifComment&);
    void FSICosimulationHistory(const kinCFSICosimulation &,
                                   const QString &name, const aifComment&);
    void ModelChangeHistory(const kinCModelChange&, const QString& name,
	const aifComment& comment);

    void CreateOpInteractions();
    void ConfigureOpStatus();

    void CreateInteraction(const QString& name,
                           const kinCInteraction &interaction,
                           const QString& stepName,
                           bool opEqualsMod,
			   bool beforeFirstGAS);

	/* to do 
    void ChangeFrictionInteractionProperties(kinCIPContainer&);
    cowListString PropertyChanges(const kinCInteraction&) const;
	*/
    QString GetSurfaceName(const rgnCRegion& surf) const;
    void PopulateFSICosimulation( kinCFSICosimulation &cosim, const QString stepName,
                                  const kprCStep &step );

    aifBlockHeader interactionHeader;
    aifBlockHeader ipHeader;
    aifBlockHeader initHeader;

    aifInteractionOpStatus interactionOpStatus;
    cowListString genContactSteps;
};

#endif
