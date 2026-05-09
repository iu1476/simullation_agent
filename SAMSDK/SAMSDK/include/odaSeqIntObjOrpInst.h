/* -*- mode: c++ -*- */
#ifndef odaSeqIntObjOrpInst_h
#define odaSeqIntObjOrpInst_h

// Begin Local Includes
#include <odaSeqIntObjOrp.h>

#include <odbSequenceSectionPoint.h>
#include <odbSequenceFieldLocation.h>
// End Local Includes

// SECTION: Forward declarations 
class odaSectionPointIntObj;
class odaFieldLocationIntObj;

ODASEQINTOBJORP_DECL(odaSectionPointIntObj, odbSectionPoint, odbSequenceSectionPoint, odaSeqIntObjSectionPoint)

ODASEQINTOBJORP_DECL(odaFieldLocationIntObj, odbFieldLocation, odbSequenceFieldLocation, odaSeqIntObjFieldLoc)

#endif // odaSeqIntObjOrpInst_h