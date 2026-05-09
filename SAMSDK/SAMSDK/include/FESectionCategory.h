#ifndef _FE_SECTIONCATEGORY_H_
#define _FE_SECTIONCATEGORY_H_

#include <FEOdb.h>
#include <FESectionPoint.h>

#include <string>
#include <vector>

class FESectionPoint;

class FESectionCategory
{
public:
    FESectionCategory(std::string name, std::string description);
    FESectionPoint* SectionPoint(int number, std::string description);
    
public:
    std::string name;
    std::string description;
    std::vector<FESectionPoint*> sectionPoints;
};

#endif