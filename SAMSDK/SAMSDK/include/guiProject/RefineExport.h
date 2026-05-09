#ifndef _REFINEEXPORTFUNCTION_H__
#define _REFINEEXPORTFUNCTION_H__


#include "CM2stdafx.h"
#include "MeshRefineUtils.h"
#include <string>


class FEMData;
class MeshRefine;

MeshRefine* getMeshRefine();

#ifdef _WINDOWS
#if defined(REFINEMESH_DLL_EXPORT)
#define REFINEMESH_API __declspec(dllexport)
#else
#define REFINEMESH_API __declspec(dllimport)
#endif
#else
#define REFINEMESH_API __attribute__((visibility("default")))
#endif


REFINEMESH_API int startRefine(std::string fileName, double center[3], double refineRange[3], double allRange[3], double min_h, double max_h);

REFINEMESH_API int startRefine(FEMData* aFEMData, double center[3], double refineRange[3], double allRange[3], double min_h, double max_h);

REFINEMESH_API int startRefine(std::string fileName, double centerCenter[3], int RefinementLevels, string RefinementSizeControl, double RefinementSize);

REFINEMESH_API int startRefine(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, 
	int centerNodeID, int RefinementLevels, string RefinementSizeControl, double RefinementSize);

REFINEMESH_API int startRefineByMould(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
	int entityType, vector<int> centerEntityID, int RefinementLevels, string RefinementSizeControl, double RefinementSize);

REFINEMESH_API int startCorner1ArcPlus(const std::string fileName, double centerCenter[3], double circleCenter[3], double cornerSize[4]);

REFINEMESH_API int startCorner1ArcPlus(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
	int centerNodeID, double circleCenter[3], double cornerSize[4]);

REFINEMESH_API int startCorner1ArcPlus(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
	const RE_COORDSYS& localCoord, int cornerNodeID, double circleCenter[3], double cornerSize[4]);

REFINEMESH_API int startCorner2Arc(const std::string fileName, double node123[3][3], double tip, double extend);

REFINEMESH_API int startCorner2Arc(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
	int nodeID1, int nodeID2, int nodeID3, double tip, double extend);

REFINEMESH_API int startCorner1ArcNega(const std::string fileName, double node123[3][3]);

REFINEMESH_API int startCorner1ArcNega(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
	int nodeID1, int nodeID2, int nodeID3);

REFINEMESH_API int startCornerParabola(const std::string fileName, double centerCenter[3], double circleCenter[3], double Kcurvature, double cornerSize[4]);

REFINEMESH_API int startCornerParabola(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData,
	int centerNodeID, double circleCenter[3], double Kcurvature, double cornerSize[4]);

#ifdef _WINDOWS
REFINEMESH_API int getCornerResult(cm2::surfremesh_q4::mesher::data_type& data);
REFINEMESH_API int getCornerResult(cm2::surfremesh_q4::mesher::data_type& data, vector<int>& oldElementIDs);
#endif

REFINEMESH_API void createRefineBDF(std::string fileName = "");

REFINEMESH_API void createCornerBDF(std::string fileName = "");

//REFINEMESH_API void newFEMData(char* fileName, FEMData* aFEMData);

REFINEMESH_API int meshRefine(std::string fileName, double centerCenter[3], int RefinementLevels, string RefinementSizeControl, double RefinementSize, std::string outputFileName);

REFINEMESH_API int hatchCorner1ArcPlus(const std::string fileName, double centerCenter[3], double circleCenter[3], double cornerSize[4], const std::string outputFileName);

REFINEMESH_API int hatchCorner2Arc(const std::string fileName, double node123[3][3], double tip, double extend, const std::string outputFileName);

REFINEMESH_API int hatchCorner1ArcNega(const std::string fileName, double node123[3][3], const std::string outputFileName);

REFINEMESH_API int hatchCornerParabola(const std::string fileName, double centerCenter[3], double circleCenter[3], double Kcurvature, double cornerSize[4], const std::string outputFileName);

REFINEMESH_API int startDiggingHole(const std::string fileName, const vector<str_NODE>& holeNodesData, const int edgeLayer, const int range, const std::string outputFileName);

REFINEMESH_API int startDiggingHole(const vector<str_NODE>& allNodesData, const vector<str_ELEMENT>& allElementsData, const vector<str_NODE>& holeNodesData, const int edgeLayer, const double range, const std::string outputFileName = "");


#endif