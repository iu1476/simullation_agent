/* -*- mode: c++ -*- */
#ifndef  ptoKPartRepository_h
#define  ptoKPartRepository_h

// Begin Local Includes
#include <QString>
#include <mdlRepositoryTemplates.h>
#include <ptoKPart.h>

class basMdb;
class basNewModel;

MDLIDREPOSITORY_DECL(QString, ptoKPart, ptoKPartRepository);
COWLIST_ITER_DECL(ptoKPart, ptoKPartList);


void ptoKPartReposRewireCB(basNewModel &,const QString &);

#endif
