#ifndef _FE_ODBASSEMBLY_H_
#define _FE_ODBASSEMBLY_H_

#include <FEOdbInstance.h>
#include <FEOdbPart.h>
#include <FESectionCategory.h>

#include <string>
#include <vector>
#include <map>

class FEOdbInstance;
class FEOdbPart;
class FEOdbNode;
class FEOdbElement;
class FEOdbSet;
class FESet;
class FESectionCategory;

// ddb
class FEDdbAssembly;

// drawable
class IFEOdbDrawable;


class FEOdbAssembly
{
public:
    std::map<std::string, FEOdbInstance*>   instances;
    //std::map<std::string, FEOdbSet*>           allInternalSets;
    //std::map<std::string, FEOdbSet*>           allSets;
    //std::map<std::string, FEOdbSet*>           sets;
    std::map<std::string, FEOdbSet*>           nodeSets;
    std::map<std::string, FEOdbSet*>           elementSets;

public:
    FEOdbInstance* Instance(std::string name, FEOdbPart* object);
	void addElements(std::vector<int> labels, std::vector<std::vector<int>> connectivity, std::vector<std::string> instanceNames, std::string type);
	void addNodes(std::vector<int> labels, std::vector<std::vector<float>> coordinates);
    FEOdbSet* NodeSet(std::string name, std::vector<FEOdbNode*> nodes);
    FEOdbSet* NodeSetFromNodeLabels(std::string name, std::vector<std::pair<std::string,std::vector<int>>> nodeLabels);
    FEOdbSet* ElementSet(std::string name, std::vector<FEOdbElement*> elements);
    FEOdbSet* ElementSetFromElementLabels(std::string name, std::vector<std::pair<std::string, std::vector<int>>> elementLabels);

private:
	IFEOdbDrawable*			myDrawable;

// ddb
public:
    const FEDdbAssembly* getDdbAssembly() const;
    void setDdbAssembly(FEDdbAssembly* ddbAssembly);
private:
    FEDdbAssembly* ddbAssembly;

};
#endif
