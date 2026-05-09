/*   -*- mode: c++ -*-   */
#ifndef aifBuilder_h
#define aifBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifBuilder.h
//
// Description:  Generate the v5 input file from the v6 data model.  This is
//               the controlling class for the input file generation.  It does
//               not do any conversions itself, that is done by the various
//               keywords in the virtual input file.
//

// Includes

// Begin local includes

/*todo
#include <aifAdaptiveMeshBuilder.h>
#include <aifTimePointsBuilder.h>
#include <aifFilterBuilder.h>
#include <aifAdptMeshConsBuilder.h>
#include <aifIntOutSectionBuilder.h>
*/
#include <aifAmplitudeBuilder.h>
#include <aifBoundaryConditionBuilder.h>
#include <aifFinalBuilder.h>
#include <aifInteractionBuilder.h>
#include <aifConstraintBuilder.h>
#include <aifInitialConditionBuilder.h>
/*todo
#include <aifModelAttributesBuilder.h>
#include <aifJobKeywordsBuilder.h>
*/
#include <akwKeyword.h>
#include <aifMaterialBuilder.h>
#include <aifInstanceBuilder.h>
#include <aifLoadBuilder.h>
#include <aifFieldBuilder.h>
#include <aifOutputRequestBuilder.h>
#include <aifPartBuilder.h>
#include <aifRegionBuilder.h>
#include <aifPartAttributesBuilder.h>
#include <aifStepBuilder.h>
#include <aifInertiaBuilder.h>
#include <aifSpringBuilder.h>
/*todo
#include <aifCrackBuilder.h>
#include <aifFastenerBuilder.h>
#include <aifTransformBuilder.h>

*/
#include <aifDiscreteFieldsBuilder.h>
// Forward declarations

class QTextStream;
class QString;
class aifModel;
class aifModelInfo;

// Class definition

class aifBuilder
{
public:

    aifBuilder(aifModelInfo& model);
    ~aifBuilder();

    bool WriteInputFile(const QString& fileName,
        bool jobData = true,      //write the job related keywords
        bool modelData = true,    //write the model and history kwrds
        bool outputMatrix = false);

private:

    // Builder components
    /* todo
    aifIntegratedOutputSectionBuilder integratedOutputSectionBuilder;
    aifJobKeywordsBuilder       jobKeywordsBuilder;
    aifModelAttributesBuilder   modelAttributesBuilder;
    aifFilterBuilder            filterBuilder;
    aifMaterialBuilder          materialBuilder;
    aifTransformBuilder         transformBuilder;
    aifAdptMeshConsBuilder adptMeshConsBuilder;

    aifAdaptiveMeshBuilder      adaptiveMeshBuilder;
    aifTimePointsBuilder        timePointsBuilder;
    */
    aifOutputRequestBuilder     outputRequestBuilder;
    aifFieldBuilder             fieldBuilder;
    aifInitialConditionBuilder  initialConditionBuilder;
    aifAmplitudeBuilder         amplitudeBuilder;
	aifBoundaryConditionBuilder boundaryConditionBuilder;
	aifLoadBuilder              loadBuilder;
	aifMaterialBuilder          materialBuilder;

    aifPartBuilder              partBuilder; // 8768
	aifRegionBuilder            regionBuilder;
	aifPartAttributesBuilder    partAttributesBuilder;
	aifInstanceBuilder          instanceBuilder;
	aifStepBuilder              stepBuilder;
	aifInteractionBuilder       interactionBuilder;
	aifConstraintBuilder        constraintBuilder;
	aifInertiaBuilder			inertiaBuilder;
	aifSpringBuilder           springBuilder;
    /*todo
    aifCrackBuilder crackBuilder;
    aifFastenerBuilder          fastenerBuilder;
    */
    aifDiscreteFieldsBuilder    discreteFieldsBuilder;
    aifFinalBuilder             finalBuilder;
    

    // Decomposition of the file in sections
    void WritePartDefinitions(QTextStream& inpFile, akwBuilderCompList& builders) const;
    void WritePartInstanceDefinitions(QTextStream& inpFile, akwBuilderCompList& builders) const;
    void WriteAssemblyDefinitions(QTextStream& inpFile, akwBuilderCompList& builders) const;
    void WriteOtherModelDefinitions(QTextStream& inpFile, akwBuilderCompList& builders) const;
    void WriteStepDefinitions(QTextStream& inpFile, akwBuilderCompList& builders) const;
    void WriteMatrixs(QTextStream& inpFile) const;


    // Helper - Write out input file snippet for builder component

    void WriteInput(QTextStream&, const akwKeywordList& snippet) const;
    void WriteInput(QTextStream&, const akwKeywordList& snippet, const QString& wipMessage) const;
    void WriteHeading(QTextStream&, const QString&) const;

    const bool v6Format; // 11384
    const bool isAbaqus; // 11384
   
    const bool restartJob; // 11385

    const aifModel& model;
};

#endif /* aifBuilder_h */