/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_DictIntObjInst
// 
// Description:
//
//     
//
#ifndef omuDictIntObjInst_h
#define omuDictIntObjInst_h

//
// Begin Local Includes
//
#include <omuDictIntObj.h>
#include <QString>
#include <omuPrimEnum.h>

//
// Pre instantiated DictIntObjABC's
//
typedef omuDictIntObjABC<QString> omuDictIntObjStrABC;
typedef omuDictIntObjABC<int> omuDictIntObjIntABC;
typedef omuDictIntObjABC<omuPrimEnumBase> omuDictIntObjEnumABC;
COWLIST_ITER_DECL(omuPrimEnumBase, cowListEnum);

#endif // omu_DictIntObjInst_h
