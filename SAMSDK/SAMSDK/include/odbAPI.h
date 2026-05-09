// ODB API Legal Notice
//
// This software is protected by international copyright laws and treaties. 
// You may use or reproduce this software only if you do so under a license
// from ABAQUS, Inc. and only in accordance with the terms of such license.
//
// ?2000-2006 ABAQUS, Inc. All rights reserved.
//
// U.S. GOVERNMENT USERS: The ABAQUS Software and its documentation are 
// "commercial items," specifically "commercial computer software" and 
// "commercial computer software documentation" and, consistent with 
// FAR 12.212 and DFARS 227.7202, as applicable, are provided with
// restricted rights in accordance with license terms.
//
// TRADEMARKS
// The trademarks and service marks ("trademarks") in this package are the
// property of ABAQUS, Inc. or third parties. You are not permitted to use
// these trademarks without the prior written consent of ABAQUS, Inc. or
// such third parties.
//
// The following are trademarks or registered trademarks of ABAQUS, Inc.
// or its subsidiaries in the United States and/or other countries: ABAQUS, 
// ABAQUS/Standard, ABAQUS/Explicit, ABAQUS/CAE, ABAQUS/Viewer, ABAQUS/Aqua,
// ABAQUS/Design, ABAQUS/Foundation, ABAQUS/AMS, ABAQUS for CATIA V5, VCCT
// for ABAQUS, DDAM for ABAQUS, Unified FEA and the ABAQUS Logo.
//
// Other company, product, and service names may be trademarks or service
// marks of their respective owners. For additional information concerning
// trademarks, copyrights, and licenses, see the Legal Notices at 
// http://www.abaqus.com/products/products_legal.html.

#ifndef odbapi_h
#define odbapi_h

// Begin local includes
//#include <odbAccelerationBC.h>
#include <odbAssembly.h>
//#include <odbAuxiliaryData.h>
//#include <odbAnalysisError.h>
//#include <odbAnalysisWarning.h>
//#include <odbAnalyticSurface.h>
//#include <odbAnnotation.h>
//#include <odbAnnotationRepository.h>
//#include <odbText.h>
//#include <odbArrow.h>
//#include <odbBCRepository.h>
//#include <odbBodyHeatFlux.h>
//#include <odbConcentratedForce.h>
//#include <odbConcentratedHeatFlux.h>
//#include <odbConPropAssignSequence.h>
//#include <odbCompatibilityError.h>
//#include <odbConstraintRepository.h>
//#include <odbContactControlsRepository.h>
//#include <odbContactDiagnostic.h>
//#include <odbContactProperty.h>
//#include <odbDatumCsys.h>
//#include <odbDatumCsysRepository.h>
//#include <odbDiagnosticAttempt.h>
//#include <odbDiagnosticData.h>
//#include <odbDiagnosticIncrement.h>
//#include <odbDiagnosticIteration.h>
//#include <odbDiagnosticStep.h>
//#include <odbDisplacementBC.h>
//#include <odbDisplayBody.h>
//#include <odbDistributedBC.h>
//#include <odbDistributedLoad.h>
#include <odbElemCtrlParams.h>
#include <odbEnum.h>
//#include <odbEquation.h>
#include <odbExceptions.h>
//#include <odbFieldOutputRequest.h>
//#include <odbFORequestRepository.h>
//#include <odbFilmCondition.h>
//#include <odbFromFile.h>
//#include <odbGeneralFieldBase.h>
//#include <odbGravity.h>
//#include <odbHistoryOutputRequest.h>
//#include <odbHORequestRepository.h>
//#include <odbIPRepository.h>
#include <odbInstance.h>
#include <odbInstanceRepository.h>
//#include <odbInteraction.h>
//#include <odbInteractionProperty.h>
//#include <odbInteractionRepository.h>
//#include <odbJobTime.h>
//#include <odbLoad.h>
//#include <odbLoadRepository.h>
#include <odbMassScaling.h>
//#include <odbMathOperators.h>
//#include <odbMoment.h>
//#include <odbNormalBehavior.h>
//#include <odbOdbRepository.h>
//#include <odbOrientations.h>
#include <odbPart.h>
#include <odbPartRepository.h>
//#include <odbPredefinedField.h>
//#include <odbPredefinedFieldRepository.h>
//#include <odbPressure.h>
//#include <odbPropagatingComponent.h>
//#include <odbResidual.h>
//#include <odbRestartRequest.h>
#include <odbNodalDofs.h>
//#include <odbRegionPairSequence.h>
//#include <odbRotationalBodyForce.h>
//#include <odbRigidBody.h>
//#include <odbScalarLoad.h>
#include <odbSection.h>
#include <odbSectionAssignment.h>
#include <odbSectionCategory.h>
#include <odbSectionCategoryRepository.h>
//#include <odbSectorDefinition.h>
//#include <odbSequenceAnalysisError.h>
//#include <odbSequenceAnalysisWarning.h>
//#include <odbSequenceAuxiliaryData.h>
//#include <odbSequenceCompatibilityError.h>
//#include <odbSequenceDiagnosticAttempt.h>
//#include <odbSequenceDiagnosticIncrement.h>
//#include <odbSequenceDiagnosticIteration.h>
//#include <odbSequenceDiagnosticStep.h>
//#include <odbSequenceResidual.h>
//#include <odbSequenceRigidBody.h>
#include <odbSequenceSectionAssignment.h>
#include <odbStep.h>
#include <odbStepRepository.h>
//#include <odbSubmodelBC.h>
//#include <odbSurfaceHeatFlux.h>
//#include <odbSurfaceToSurfaceContactStd.h>
//#include <odbSurfaceToSurfaceContactExp.h>
//#include <odbTangentialBehavior.h>
//#include <odbTemperature.h>
//#include <odbTie.h>
//#include <odbVelocity.h>
//#include <odbTemperatureBC.h>
//#include <odbThermalConductance.h>
#include <odbTypes.h>
//#include <odbTypeIdentifier.h>
//#include <odbVectorLoad.h>
//#include <odbVelocityBC.h>
//#include <odbWipReporter.h>
//#include <odbTimer.h>
extern "C" void odbinitializeAPI();
extern "C" void odbfinalizeAPI();
// End local includes

#endif // odbapi_h
