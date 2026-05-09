/* -*- mode: c++ -*- */
#ifndef SAMParametricModelingUtilities_h
#define SAMParametricModelingUtilities_h
#include<cowList.h>
#include<ftrFeatureList.h>
#include<bmeTypes.h>

cowListInt getIdsFromSet(ftrFeatureList* fl, QString region, bmeCType type);
QStringList extractParamNames(const QString& cmd);
QString getCommandValue(const QString& cmd);

#endif  // #ifdef rgnKRegionToolset_h