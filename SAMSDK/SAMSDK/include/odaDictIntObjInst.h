/* -*- mode: c++ -*- */
#ifndef odaDictIntObjInst_h
#define odaDictIntObjInst_h

//
// Begin Local Includes
//
#include <odaDictIntObj.h>

#include <odbPartRepository.h>
#include <odbInstanceRepository.h>
/*
#include <odbDatumCsysRepository.h>
*/
#include <odbSectionCategoryRepository.h>
/*
#include <odbHistoryRegionRepository.h>
#include <odbHistoryOutputRepository.h>
#include <odbLoadCaseRepository.h>
*/
#include <odbSet.h>

//
// SECTION: Forward declarations 
//
class odaPartIntObj;
class odaInstanceIntObj;
class odaDatumCsysIntObj;
class odaAveragingRegionIntObj;
class odaSectionCatIntObj;
class odaHistoryRegionIntObj;
class odaHistoryOutputIntObj;
class odaSetIntObj;
class odaLoadCaseIntObj;

//
// DictIntObjABC for oda facility
//
ODA_DICTINTOBJ_DECL(odaPartIntObj, odbPart, odbPartRepository, odaDictIntObjPart)
ODA_DICTINTOBJ_DECL(odaInstanceIntObj, odbInstance, odbInstanceRepository, odaDictIntObjInstance)
/*todo
ODA_DICTINTOBJ_DECL(odaDatumCsysIntObj, odbDatumCsys, odbDatumCsysRepository, odaDictIntObjDatumCsys)
*/
ODA_DICTINTOBJ_DECL(odaSectionCatIntObj, odbSectionCategory, odbSectionCategoryRepository, odaDictIntObjSectionCat)
/*todo
ODA_DICTINTOBJ_DECL(odaHistoryOutputIntObj, odbHistoryOutput, odbHistoryOutputRepository, odaDictIntObjHistoryOutput)
ODA_DICTINTOBJ_DECL(odaHistoryRegionIntObj, odbHistoryRegionPers, odbHistoryRegionRepository, odaDictIntObjHistoryRegion)
*/
ODA_DICTINTOBJ_DECL(odaSetIntObj, odbSet, odbSetRepository, odaDictIntObjSet)
/*todo
ODA_DICTINTOBJ_DECL(odaLoadCaseIntObj, odbLoadCase, odbLoadCaseRepository, odaDictIntObjLoadCase)
*/
#endif // odaDictIntObjInst_h
