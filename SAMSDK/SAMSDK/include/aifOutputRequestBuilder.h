/*   -*- mode: c++ -*-   */
#ifndef aifOutputRequestBuilder_h
#define aifOutputRequestBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifOutputRequestBuilder.h
//
// Description:  Builder component for converting output requests
//
// Keywords Generated: *Restart, *Print, *Output, *Node Output,
//                     *Element Output, *Energy Output, *Incrementation Output,
//                     *Modal Output, *Radiation Output, *Contact Output
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>
#include <basModelRepos.h>
#include <kefCEngineeringFeatures.h>
#include <korCOdbRequest.h>
#include <korCFieldOutput.h>
#include <cowListString.h>

// Forward declarations
class aifModelInfo;
class aifOutput;
class kprCStep;
class kprCAnalysisStep;
class rgnCRegion;
class kefCSpring;
class korCOutput;
class korCOutputState;
class korCOdbChannel;

// Class definition

class aifOutputRequestBuilder: public akwBuilderComponent
{
  public:

    aifOutputRequestBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

  private:

    void CreateOdbRequests(const korCOdbChannel&,
                           const QString& stepName,
                           const double& timePeriod,
                           const typTypeTag procType,
                           const cowListString& outputNameList);

    void
        AddOutputDefinition(
            const korCOdbRequest& request,
            const korCOdbChannel& channel,
            const QString& stepName,
            bool isDefaultRequest,
            bool allVariables,
            const double& timePeriod,
            typTypeTag procType);

    aifOutput
        GetOutputDefinition(
            const korCOdbRequest& request,
            const korCOdbChannel& channel,
            bool isDefaultRequest,
            bool allVariables,
            const double& timePeriod,
            typTypeTag procType);

    void GetRegionInformation(const korCOdbRequest& request, 
                              const QString& stepName,
                              QString& setName, QString& extraSetName, 
                              QString& boltLoadElsetName, 
                              bool& validBoltLoadRegion, bool& validSurfaceRegion);

    bool InvalidElementRegionWithOnlyElementOutput(const korCOdbRequest& request, 
                              typTypeTag procType, const korCOdbChannel& channel) const;
    bool InvalidNodeRegionWithOnlyNodeOutput(const korCOdbRequest& request, 
                              typTypeTag procType, const korCOdbChannel& channel) const;

    // Convenience methods

    void RequestNoOutput(const korCOdbChannel& channel,
			 const QString& stepName,
			 const double& timePeriod,
			 const typTypeTag procType,
			 bool defVar);

    const kefCSpring& GetSpring( const QString& name ) const;
    bool HasSpring( const QString& name ) const;

    void GetBoltLoadSet( const QString& boltLoadName,
			 const QString& stepName,
			 bool& validRegion,
			 QString& setName,
			 QString& elsetName);
    void GetFastenerSet( const QString& name,
				 QString& elsetName);
    QString GetInteractionSetName(const clsxp1DArrayListString&) const;
    QString GetSpringSetName(const clsxp1DArrayListString&) const;
    QString GetDashpotSetName(const clsxp1DArrayListString&) const;

    bool IsWritableElementRegion(const rgnCRegion& rgn) const;
    bool IsWritableNodeRegion(const rgnCRegion& rgn) const;

    bool OutputKeywordNeeded(const korCOdbRequest& request, 
                             const korCOdbRequest& previousRequest, 
                             bool isFirstRequest, bool allVariables, bool defaultVariables) const;

    void AddCachedDefinitions(bool isOnlyRequest,
                              const korCOdbChannel& channel,
                              const QString& stepName,
                              double timePeriod,
                              typTypeTag procType,
                              bool defaultVariables);

    void AddOutputSuboptions(const korCOdbRequest& request,
			     const korCOdbChannel& channel,
			     const QString& stepName,
			     const QString& setName,
			     const QString& boltLoadElsetName,
			     typTypeTag procType,
			     bool allVariables,
			     bool defaultVariables,
			     bool wholeModel,
			     bool validSurfaceRegion,
			     bool validBoltLoadRegion);

    void AddNodeOutput(bool allVariables,
		       bool defaultVariables,
		       bool wholeModel,
		       const korCOdbRequest& request,
		       const typTypeTag procType,
		       const QString& stepName,
		       const QString& setName,
		       const korCOdbChannel& channel,
		       bool validBoltLoadRegion);

    void AddElementOutput(bool allVariables,
			  bool defaultVariables,
			  bool wholeModel,
			  const korCOdbRequest& request,
			  const typTypeTag procType,
			  const QString& stepName,
			  const QString& setName,
			  const QString& boltLoadElsetName,
			  const korCOdbChannel& channel,
			  bool validBoltLoadRegion);

    void AddModalOutput(bool allVariables,
			bool defaultVariables,
			bool wholeModel,
			const korCOdbRequest& request,
			const typTypeTag procType,
			const QString& stepName);

    void AddEnergyOutput(bool allVariables,
			 bool defaultVariables,
			 bool wholeModel,
			 const korCOdbRequest& request,
			 const typTypeTag procType,
			 const QString& stepName,
			 const QString& setName,
			 const QString& boltLoadElsetName,
			 bool validBoltLoadRegion);

    void AddIncrementationOutput(bool allVariables,
				 bool defaultVariables,
				 bool wholeModel,
				 const korCOdbRequest& request,
				 const typTypeTag procType,
				 const QString& stepName);

    void AddContactOutput(bool allVariables,
			  bool defaultVariables,
			  bool wholeModel,
			  const korCOdbRequest& request,
			  const typTypeTag procType,
			  const QString& stepName,
			  bool isHistory,
			  bool validSurfaceRegion);
    void AddRadiationOutput(bool allVariables,
			    bool defaultVariables,
			    bool wholeModel,
			    const korCOdbRequest& request,
			    const typTypeTag procType,
			    const QString& stepName,
			    const QString& setName,
			    bool validBoltLoadRegion);
    void AddSectionBasedIntegratedOutput(bool allVariables,
			     bool defaultVariables,
			     bool wholeModel,
			     const korCOdbRequest& request,
			     const typTypeTag procType,
			     const QString& stepName);

    void AddSolutionControls(const kprCAnalysisStep&, const QString&) ;

    void AddRequestToChannel(const korCOdbRequest& add,
			     const QString& outputName,
			     cowListString& outputNameList,
			     korCOdbChannel& channel);


    void AddLayupRequestToChannel(const korCOdbRequest& add,
				  const QString& outputName,
				  cowListString& outputNameList,
				  const korCOutput& oReq,
				  korCOdbChannel& channel);

    bool ConvertPropagatingRequest(const korCFieldOutput& output,
        const kprCAnalysisStep& step,
        const QString& stepName,
        const kefCEngineeringFeatures& features,
        const basModelMap& models,
        korCOdbRequest& request);

    void SetOdbRequestRecurranceType(const korCOutputState& state,
				     const kprCAnalysisStep& step,
				     typTypeTag procType,
				     bool isField,
				     korCOdbRequest& );

    bool HasFieldRequest(const QString&) const;

    bool HasHistoryRequest(const QString&) const;

    QString GetMonitorSetName(const kprCAnalysisStep&) const;

    // Convert propagating output to the old-style channels so that
    // existing input file generation can be used.  This will all be
    // replaced once clean propagating output input file generation
    // is in place.

    korCOdbChannel GetField(const QString&, const kprCAnalysisStep&, cowListString&);
    korCOdbChannel GetHistory(const QString&, const kprCAnalysisStep&, cowListString&);

    QString GetSurfaceName(const rgnCRegion& surf) const;

    cowListString remeshingRequestSteps;

    // Temporary cache for keywords
    akwKeywordList outputCache;
    cowListString outputStepNameCache; //288
    akwKeywordList suboptionCache;//320
    cowListString stepNameCache;

    void CacheOutputDefinition(const QString& sn, const akwKeyword& kw) { 
      outputStepNameCache.Append(sn); outputCache.Append(kw); } 
    void CacheStepDefinition(const QString& sn, const akwKeyword& kw) {
      stepNameCache.Append(sn); suboptionCache.Append(kw); }
    void ClearCaches();
};

#endif /* aifOutputRequestBuilder_h */
