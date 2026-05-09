#ifndef _FE_ODBPART_H_
#define _FE_ODBPART_H_

#include <FEOdb.h>
#include <FEOdbSet.h>
#include <FEOdbNode.h>
#include <FEOdbElement.h>
#include <FESectionCategory.h>
#include <map>

// odb
class FESectionAssignment;
class FEOdbSet;
class FEOdbNode;
class FEOdbElement;
class FESectionCategory;

// ddb
class FEDdbPart;

// enum FEDimensionality
// {
//     FE_THREE_D                  = 1,
//     FE_TWO_D_PLANAR             = 2,
//     FE_AXISYMMETRIC             = 3,
//     FE_Geometry                 = 4,
// };

// enum FEOdbPartType
// {
//     FE_PART_UNKOWN              = 0,
//     FE_DEFORMABLE_BODY          = 1,
//     FE_EULERIAN                 = 2,
//     FE_DISCRETE_RIGID_SURFACE   = 3,
//     FE_ANALYTIC_RIGID_SURFACE   = 4,
// };

enum element_sectionCategory { sCatSolid=1,sCatFullShell,sCatReducedShell,sCatBOX,sCatCIRC,sCatI,sCatL,sCatPIPE,sCatRECT,sCatT,sCatTRAPEZOID };

class FEOdbPart
{

public:
    FEOdbPart(std::string name, int embeddedSpace, int type);
    std::vector<FEOdbNode*>                nodes;
    std::vector<FEOdbElement*>             elements;
    std::map<std::string, FEOdbSet*>           allInternalSets;
    std::map<std::string, FEOdbSet*>           allSets;
    std::map<std::string, FEOdbSet*>           sets;
    std::map<std::string, FEOdbSet*>           nodeSets;
    std::map<std::string, FEOdbSet*>           elementSets;
    std::vector<FESectionAssignment*>   sectionAssignments;
    
    void addElements(std::vector<std::vector<int>> elementData, std::string type, FESectionCategory* sectionCategory=nullptr);
    void addNodes(std::vector<std::vector<float>> nodeData, std::string nodeSetName="");
    //FEOdbSet* NodeSetFromNodeLabels(std::string name, std::vector<int> nodeLabels);
    //FEOdbSet* ElementSetFromElementLabels(std::string name, std::vector<int> elementLabels);
    std::vector<std::vector<float>> FEOdbPart::getNodes();
    // Property
    //void SectionAssignment(std::string, std::string setName = "Set-Internal-All");

public:
    std::string                 name;
    int                         embeddedSpace;
    int                         type;

public:
    void setDdbPart(FEDdbPart* ddbPart);
    FEDdbPart* part() const;

private:
    FEDdbPart* ddbPart;

};

#endif