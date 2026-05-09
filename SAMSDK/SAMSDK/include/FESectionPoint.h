#ifndef _FE_SECTIONPOINT_H_
#define _FE_SECTIONPOINT_H_

#include <FEOdb.h>

#include <string>

class FESectionPoint
{
public:
    FESectionPoint();
    FESectionPoint(int number, std::string description);
    
public:
    int number;
    std::string description;
};

#endif