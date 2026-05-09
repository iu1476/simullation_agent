/* -*- mode: c++ -*- */
#ifndef odaSeqIntObjInst_h
#define odaSeqIntObjInst_h

//
// Begin Local Includes
//
#include <odaSeqIntObj.h>


#include <odbSequenceFrame.h>

#include <odbSequenceSectionAssignment.h>
#include <odbNodalDofs.h>
/* todo
#include <odbOrientations.h>
#include <odbSequenceRigidBody.h>
#include <odbSeqPretensSect.h>
*/

//
// SECTION: Forward declarations 
//
class odaFrameIntObj;
class odaSectionAssignmentIntObj;
class odaMaterialOrientationIntObj;
class odaRebarOrientationIntObj;
class odaBeamOrientationIntObj;
class odaNodalDofsIntObj;
class odaConnectorOrientationIntObj;
class odaRigidBodyIntObj;
class odaPretensionSectionIntObj;
//
// SeqIntObj for oda facility
//

ODASEQINTOBJ_DECL(odaFrameIntObj, odbFrame, odbSequenceFrame, odaSeqIntObjFrame)
ODASEQINTOBJ_DECL(odaSectionAssignmentIntObj, odbSectionAssignment, odbSequenceSectionAssignment, odaSeqIntObjSectionAssignment)
ODASEQINTOBJ_DECL(odaNodalDofsIntObj, odbNodalDofs, odbSequenceNodalDofs, odaSeqIntObjNodalDofs)
/* todo
ODASEQINTOBJ_DECL(odaMaterialOrientationIntObj, odbMaterialOrientation, odbSequenceMaterialOrientation, odaSeqIntObjMaterialOrientation)
ODASEQINTOBJ_DECL(odaRebarOrientationIntObj, odbRebarOrientation, odbSequenceRebarOrientation, odaSeqIntObjRebarOrientation)
ODASEQINTOBJ_DECL(odaBeamOrientationIntObj, odbBeamOrientation, odbSequenceBeamOrientation, odaSeqIntObjBeamOrientation)
ODASEQINTOBJ_DECL(odaConnectorOrientationIntObj, odbConnectorOrientation, odbSequenceConnectorOrientation, odaSeqIntObjConnectorOrientation)
ODASEQINTOBJ_DECL(odaRigidBodyIntObj, odbRigidBody, odbSequenceRigidBody, odaSeqIntObjRigidBody)
ODASEQINTOBJ_DECL(odaPretensionSectionIntObj, odbPretensionSection, odbSequencePretensionSection, odaSeqIntObjPretensionSection)
*/

#endif // odaSeqIntObjInst_h

