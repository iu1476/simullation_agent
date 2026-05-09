/* -*- mode: c++ -*- */
#ifndef gmlSketchRepository_h
#define gmlSketchRepository_h

// Begin Local Includes
#include <mdlRepositoryTemplates.h>
#include <QString>
#include <cowList.h>
#include <gmlSketchWrapper.h>

class basMdb;
class basNewModel;

MDLIDREPOSITORY_DECL(QString, gmlSketchWrapper, gmlSketchRepository);
COWLIST_ITER_DECL(gmlSketchWrapper, gmlSketchWrapperList);

void gmlSketchReposRewireCB(basNewModel&, const QString&);

#endif