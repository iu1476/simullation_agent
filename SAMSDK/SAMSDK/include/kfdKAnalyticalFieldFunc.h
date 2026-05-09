/*   -*- mode: c++ -*-   */
#ifndef kfdKAnalyticalFieldFunc_h
#define kfdKAnalyticalFieldFunc_h

// Includes
// Begin local includes
#include <clsUid.h>
#include <cowArrayCOW.h>
#include <kloCLoad.h>
#include <kfdCField.h>

#include <QMap>

// Forward declarations
class kloCLoad;
class kloCPressure;
class clsClassRegistrar;
class akwModelInfo;


QMap<QString, QVector<float>>  getAnalyticalFieldValues(const  kloCLoad & load, const QString modelName, const QString stepName);

//获得源数据点sourcePoints和目标点targetPoints之间的关系矩阵
void mappedFieldRelationMatrix(double ** relationMatrix, double ** sourcePoints, const int & sourcePointNumber, double ** targetPoints, const int & targetPointNumber, double maxZValue, bool mappedFieldRelationMatrix,const double neighborSearchTol = 1e6 );
//返回点point1和点point2之间的距离
double pointDistance(const double * point1, const double * point2);



#endif /* kfdCAnalyticalField_h */