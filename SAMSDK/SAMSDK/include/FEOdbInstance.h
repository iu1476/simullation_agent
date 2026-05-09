#ifndef _FE_ODBINSTANCE_H_
#define _FE_ODBINSTANCE_H_

#include <FEOdbPart.h>
#include <FEOdbSet.h>
#include <FEOdbNode.h>
#include <FEOdbElement.h>
#include <string>
#include <vector>
#include <map>

class FEOdbPart; 
class FESet;

// ddb
class FEDdbPartInstance;

class FEOdbInstance
{
public:
	FEOdbInstance(std::string name, const FEOdbPart* object = 0);
    std::string name;
    //std::map<std::string, FEOdbSet*>       allInternalSets;
    //std::map<std::string, FEOdbSet*>       allSets;
    //std::map<std::string, FEOdbSet*>       sets;
    std::map<std::string, FEOdbSet*>           nodeSets;
    std::map<std::string, FEOdbSet*>           elementSets;
    FEOdbSet* NodeSetFromNodeLabels(std::string name, std::vector<int> nodeLabels);
    FEOdbSet* ElementSetFromElementLabels(std::string name, std::vector<int> elementLabels);
    void assignSection(FEOdbSet* region, std::string section) {};

// ddb
public:
    const FEDdbPartInstance* constGetDdbPartInstance() const;
    FEDdbPartInstance* getDdbPartInstance() const;
    void setDdbPartInstance(FEDdbPartInstance* instance);
private:
    const FEOdbPart* part;
    FEDdbPartInstance* ddbPartInstance;
};
#endif
