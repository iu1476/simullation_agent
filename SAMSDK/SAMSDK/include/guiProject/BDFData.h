
#ifndef _BDFDATA_H_
#define _BDFDATA_H_

#pragma once

#include "CM2stdafx.h"
#include "RefineExport.h"
#include "MeshRefineUtils.h"
#include "global_mesh.h"

#include <string>
#include <vector>
#include <map>
#include <array>


using namespace std;
#ifdef _WINDOWS
using namespace cm2;
#endif

// Element
struct str_BDFELEMENT : str_ELEMENT
{
	//int	ElemID;			// Element ID
	//std::vector<int> NodeID; // Element Node ID

	int PropID;         // Prop add
	
	double  BarVector[3];//cbar,cbeam vector
	double  Offset1[3];  //Node1 offset
	double  Offset2[3];  //Node2 offset

	str_BDFELEMENT()
	{
		//ElemID = -1;
		//NodeID.clear();
		PropID = -1;
		for (int i = 0; i < 3; i++)
		{
			BarVector[i] = 0.;
			Offset1[i] = 0.;
			Offset2[i] = 0.;
		}
	}

	str_BDFELEMENT(str_ELEMENT aElement) : str_ELEMENT(aElement)
	{
		PropID = -1;
		for (int i = 0; i < 3; i++)
		{
			BarVector[i] = 0.;
			Offset1[i] = 0.;
			Offset2[i] = 0.;
		}
	}

	bool operator== (const str_BDFELEMENT& other) const
	{
		return (this->ElemID == other.ElemID);
	}

	bool operator> (const str_BDFELEMENT& other) const
	{
		return (this->ElemID > other.ElemID);
	}

	bool operator< (const str_BDFELEMENT& other) const
	{
		return (this->ElemID < other.ElemID);
	}
};



class BDFData
{
public:
	BDFData();
	BDFData(string filename);
	~BDFData();

	void setFile(string filename);

	// read bdf file
	int readDataFromFile();

	// translate bdf to str_BDFELEMENT and str_NODE
	void transElement();

	// set the new elements and nodes
	void setNewElementAndNodes(const vector<str_ELEMENT>& newElements, const vector<str_NODE>& newNodes);

	// set the elements and nodes to delete
	void setDeleteElementAndNodes(const vector<str_ELEMENT>& ElementsToDelete, const vector<str_NODE>& NodesToDelete);

	// merge ori and new element nodes
	void mergeElementAndNodes();

	// submodel mapping for get new element's property
	void submodelMapping();

	// write bdf file
	int writeBDF(string filename, string jobName = "");

private:
	//SAMNastranOutput* m_pNastran;

	bool WriteHeader(FILE *fp);
	bool WriteCaseControl(FILE *fp);
	bool WriteBulkDataByModel(FILE *fp);

	//bool WriteIncludeFile(FILE *fp);
	bool WriteParam(FILE *fp);

	// property
	bool WriteElementProperties(FILE *fp);
	void PrintElementProperty(FILE* fp, const BDF_ELEMENT_PROPERTY& tempProperty);
	void PrintElement(FILE* fp, const BDF_ELEMENT_PROPERTY& tempProperty, const str_BDFELEMENT& tempElement);

	bool WriteMaterials(FILE *fp);
	void PrintMaterial(FILE* fp, const FV_MATERIAL& aMaterial);

	bool WriteNodes(FILE *fp);

	bool WriteSpring(FILE *fp);
	bool WriteMass(FILE *fp);
	bool WriteMPC(FILE *fp);

	// loadcase and lbc
	bool WriteLBCs(FILE *fp);
	
	//bool WriteZTable(VElem *pElem, VUDWORD tableID, char* pStrPressure);
	bool WriteLoadCases(FILE *fp);
	bool WriteRefCoord(FILE *fp);

	bool InitialNodes();

	int ElementOffset, NodeOffset;
private:
	string _inputFileName, _outputFileName, _jobName;

	vector<str_BDFELEMENT> _orgElements, _newElements, _ElementsToDelete;
	vector<str_NODE> _orgNodes, _newNodes, _NodesToDelete;

	// use node id to search node index 
	map<int, pair<int, int>> _nodeMapping;
	// use element id to search element index (first) and whether the element is deleted or new added (second)
	map<int, pair<int, int>> _elemMapping;
	map<int, int> _newToOriElemMap;

	// save max element id for mpc��spring��mass
	int maxOriNodeID, maxOriElementID;
	vector<str_BDFELEMENT> _allElements;
	vector<str_NODE> _allNodes;
};




class bdfPropertyForMesh
{
public:
	int propID;
	vector<int> elemIDs;

	bdfPropertyForMesh()
	{
		propID = -1;
		elemIDs.clear();
	}

	bool operator== (const bdfPropertyForMesh& other) const
	{
		return (this->propID == other.propID && this->propID >= 0);
	}
};


char * GetSignDoubleString(string strDouble, char * str);
char * GetDoubleString(string strDouble, char * str);
char * DoubleToStr8(double number, char * str);
char * NumberToStr(double number, char * str, int precision = 6);
char * NumberToStr(float number, char * str);
char * NumberToStr(int number, char * str);
//char * NumberToStr(VUDWORD number, char * str);


#endif