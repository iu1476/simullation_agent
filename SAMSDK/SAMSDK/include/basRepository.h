/* -*- mode: c++ -*- */
#ifndef basRepository_h
#define basRepository_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_Repository.h
// 
// Purpose:
//
// This file contains the definition of the bas_Repository class.
//

//
// Forward Declarations
//
class basBasis;

//
// Includes
//

// Begin local includes
#include <dbmCowAdo.h>
#include <mdlRepository.h>

// Generic Repository ADO

DBM_COWADO_DECL_ADD(mdlRepository, basReposADO);

#endif  // #ifdef bas_Repository_h
