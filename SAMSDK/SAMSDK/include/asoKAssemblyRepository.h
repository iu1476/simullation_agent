/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoK_AssemblyRepository.h
// 
// Purpose:
//
//     Instantiation of an ID repository used for assemblies.

#ifndef  asoKAssemblyRepository_h
#define  asoKAssemblyRepository_h


// Begin Local Includes
#include <mdlRepositoryTemplates.h>
#include <QString>
#include <asoKAssembly.h>
#include <cowList.h>


class basMdb;
class basNewModel;

MDLIDREPOSITORY_DECL(QString, asoKAssembly, asoKAssemblyRepository);
COWLIST_ITER_DECL(asoKAssembly, asoKAssemblyList);

#endif
