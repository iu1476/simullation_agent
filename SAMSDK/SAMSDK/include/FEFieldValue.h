#ifndef _FE_FIELDVALUE_H_
#define _FE_FIELDVALUE_H_

#include <FEOdb.h>
#include <FEOdbInstance.h>

#include <FESectionPoint.h>
#include <vector>

class FEOdbInstance;

class FEFieldValue
{
public:
    //FEFieldValue(std::string position, std::string instance, std::string labels, std::vector<std::vector<double>> data);
    std::vector<double>       data;
    std::vector<double>       conjugateData;
    double renderData;
    int nodeLabel;
    int elementLabel;
    int position;
    FEOdbInstance* instance;
    FESectionPoint* sectionPoint;
    int integraionNumber;
};
#endif
