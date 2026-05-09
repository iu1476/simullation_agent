#ifndef _FE_ODBSET_H_
#define _FE_ODBSET_H_

#include <FEOdb.h>

#include <FEOdbNode.h>
#include <FEOdbElement.h>
#include <vector>

class FEGeomBody;
class FEGeomFace;
class FEGeomEdege;
class FEGeomVertex;
class FEOdbNode;
class FEOdbElement;

//enum FEOdbSetType
//{
//    FE_SET_UNKOWN   = 0,
//    FE_SET_GEOMETRY = 1,
//    FE_SET_NODE     = 2,
//    FE_SET_ELEMENT  = 3
//};

class FEOdbSet
{
public:
    FEOdbSet(std::string name) { this->name = name; }
    //virtual ~FEOdbSet();

public:
    bool isAssemblySet() const { return assemblySet;}
    bool isInternalSet() const { return internalSet;}
    void makeAssemblySet() { assemblySet = true; }
    void makeInternalSet() { internalSet = true; }

public:
    std::string getName() { return name; }
    //void setNodeList(std::vector<int> labels);
	//void setElementList(std::vector<int> labels);
    std::vector<FEOdbNode*> getNodeList() { return nodes; }
    std::vector<FEOdbElement*> getElementList() { return elements; }
	std::vector<std::string> getNsetInstances() { return nsetInstances; }
	std::vector<std::string> getElsetInstances() { return elsetInstances; }

public:
	//void setNodeList(std::string instanceName, std::vector<int> labels);
    //std::vector<std::vector<int>> getNodeList(std::string instanceName);
    //void setElementList(std::string instanceName, std::vector<int> labels);
    //std::vector<std::vector<int>> getElementList(std::string instanceName);

public:
    int                 type;
    std::string             name;
    std::vector<FEOdbNode*>          nodes;
    std::vector<FEOdbElement*>			elements;
    std::vector<std::string>      nsetInstances;
    std::vector<std::string>      elsetInstances;
    bool                assemblySet;
    bool                internalSet;

};
/*
class FEOdbGeometrySet : public FEOdbSet
{
public:
    //FEOdbGeometrySet(std::string name);
    //virtual ~FEOdbGeometrySet();
};

class FEOdbNodeSet : public FEOdbSet
{
public:
    //FEOdbNodeSet(std::string name);
    //virtual ~FEOdbNodeSet();
};

class FEOdbElementSet : public FEOdbSet
{
public:
    //FEOdbElementSet(std::string name);
    //virtual ~FEOdbElementSet();
};*/
#endif