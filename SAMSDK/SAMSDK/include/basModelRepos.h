/* -*- mode: c++ -*- */
#ifndef basModelRepos_h
#define basModelRepos_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_ModelRepos.h
// 
// Purpose:
//
// This file contains the definition of the bas_ModelRepos class.
//

// Includes

// Begin local includes

#include <basNewModel.h>
#include <mdlRepositoryTemplates.h>

#include <cowList.h>

MDLIDREPOSITORY_DECL(QString,basNewModel, basModelMap);
COWLIST_ITER_DECL(basNewModel, basNewModelList);

#endif /* bas_ModelRepos_h */
