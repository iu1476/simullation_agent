/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: caxElemCtrlParams.h
// 
// Description: This file contains declarations for the CAX API layer for the class 
//              aci_ElemCtrlparams
//     
///////////////////////////////////////////////////////////////////////////////


#ifndef caxMeshData_h
#define caxMeshPropData_h


// Begin local includes
#include <caxStruct.h>
#include <caxEnum.h>
#include <caxMeshPropData.h>
// End local includes




extern "C" 
{

int caxElemCtrlParams_FlagDataChanges(	
					double hrGlsStiffness, ///< Member of class caxElemCtrlParams in
					double bendingHrGls, ///< Member of class caxElemCtrlParams in
					double drillingHrGls, ///< Member of class caxElemCtrlParams in
					double displHrGls,
					double rotHrGls,
					double OOPDispHrGls,
					int*   pHrGlsStiffnessDefined,  ///< returned Bool value
					int*   pBendingHrGlsDefined,  ///< returned Bool value
					int*   pDrillingHrGlsDefined, ///< returned Bool value
					int* pDisplHrGlsDefined,
					int* pRotHrGlsDefined,
					int* pOOPDispHrGlsDefined );

} // end extern C

#endif
