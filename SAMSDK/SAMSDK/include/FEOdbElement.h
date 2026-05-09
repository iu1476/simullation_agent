#ifndef _FE_ODBELEMENT_H_
#define _FE_ODBELEMENT_H_

#include <FEOdb.h>


class FEOdbNode;

class FEOdbElement
{
public:
    FEOdbElement(std::vector<int> nodes, std::string type, int label = -1);
    ~FEOdbElement();

public:
    int                     label;
    std::vector<int>        nodes;
    std::string             type;
    std::string             instanceName;
    double dStretch;
};
#endif