/* -*- mode: c++ -*- */
#ifndef visKSceneColor_h
#define visKSceneColor_h

//
// Begin Local includes
//

#include <cowListString.h>
#include <cowMapInt2Int.h>
#include <g3dColor.h>
#include <g3dColorArray.h>
#include <g3dTypes.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKModelShortcut.h>
#include <odpCUtils.h>
#include <sesCAttribColorMapCTX.h>
#include <sesCEnums.h>
#include <smgSceneColor.h>
#include <rgnCSetDataList.h>

//
// SECTION: Forward declarations
//

/////////

class expLeaf;
class visKScene;
class visKSceneControl;
class bmeFEMElemList;
class rgnCSetData;
class smgSceneColor;

//
// SECTION: Class definition
//

class visKSceneColor : public smgSceneColor
{
public:
	visKSceneColor(visKScene* scene, visKSceneControl* sceneControl);
	visKSceneColor(visKScene* scene, visKSceneControl* sceneControl, const visKSceneColor& copy);
	~visKSceneColor();

	void GetNames(sesCAttribColorMapTypeEnm, cowListString&);
	void ProcessAttributeName(sesCAttribColorMapTypeEnm,
		int, int, int, const QString&);
	void ProcessLeafWithColor(omuArguments&, void*);
	sesCAttribColorMapCTXTree* GetColorMappings() const;

	void ClearColors();
	void SetCurrentPartInstance(const odiKBaseInstanceShortcut& piSC);
	int& GetCurrentPartInstancePathId() { return currentPartInstancePathId; }

	bool UsingDefaultElemColors() const { return usingDefaultElemColors; }
	bool UsingDefaultNodeColors() const { return usingDefaultNodeColors; }
	bool UsingDefaultConstrColors() const { return usingDefaultConstrColors; }

	void ProcessElemRegion(int wireClr, int edgeClr, int faceClr, const rgnCSetData& setObj);
	void ProcessElemRegion(int wireClr, int edgeClr, int faceClr, const rgnCSetDataList& setObj);
	void ProcessElemList(const g3dElemAttr& newAttr, const bmeFEMElemList& elist, int currentPartInstancePathId);

	// NOTE: For these access methods you *must* set the current
	// partInstance and classIndex (if applicable)

	uchar ElemWfHdColor(int classIndex,
		int elemIndex) const;
	uchar ElemFlSdColor(int classIndex,
		int elemIndex) const;
	uchar ElemFillColor(int classIndex,
		int elemIndex) const;

	uchar NodeColor(int nodeIndex) const;
	g3dMarkerEnum NodeSymbolType(int nodeIndex) const;
	g3dMarkerSizeEnum NodeSymbolSize(int nodeIndex) const;
	const inline g3dElemAttr* ElemColor(int classIndex) const;
	const inline g3dElemAttr* const* ElemColor() const;
	const inline int* ConstrColor() const;

private:

	void Init();

	void Cleanup();
	bool ProcessElem(const g3dElemAttr& newAttr, const expLeaf* leaf, bool issueWarnings);
	bool ProcessNode(const g3dNodeAttr& newAttr, const expLeaf* leaf, bool issueWarnings);

	void AllocateNode();
	void AllocateElem(bool exitIfElemAttr = false);

	visKScene* _scene; // 192, 24
	visKSceneControl* _control; // 200, 25

	int currentPartInstancePathId; // 208, 52
	bool usingDefaultElemColors; // 212
	bool usingDefaultNodeColors; // 213
	bool usingDefaultConstrColors; // 214


	// Element colors indexed by [partInstancePathId][classIndex][elemIndex]
	g3dElemAttr*** elemAttr; // 216, 27

	// Node colors indexed by [partInstancePathId][nodeIndex]
	g3dNodeAttr** nodeAttr; // 224, 28

	int* constrAttr; // 232, 29
	int numConstrs; // 240, 60
	cowMapInt2Int type2Atom; // 248
};

//
// SECTION: Inlines
//

// DNOTE: For these access methods you *must* set the current
// partInstance.

inline uchar visKSceneColor::ElemWfHdColor(int classIndex, int elemIndex) const
{
	return elemAttr[currentPartInstancePathId][classIndex][elemIndex].color[g3d_WfHdColorIndex];
}

const inline g3dElemAttr* visKSceneColor::ElemColor(int classIndex) const
{
	return elemAttr[currentPartInstancePathId][classIndex];
}

const inline g3dElemAttr* const* visKSceneColor::ElemColor() const
{
	return elemAttr[currentPartInstancePathId];
}

const inline int* visKSceneColor::ConstrColor() const
{
	return constrAttr;
}

inline uchar visKSceneColor::ElemFlSdColor(int classIndex, int elemIndex) const
{
	return elemAttr[currentPartInstancePathId][classIndex][elemIndex].color[g3d_FlSdColorIndex];
}

inline uchar visKSceneColor::ElemFillColor(int classIndex, int elemIndex) const
{
	return elemAttr[currentPartInstancePathId][classIndex][elemIndex].color[g3d_FillColorIndex];
}

inline uchar visKSceneColor::NodeColor(int nodeIndex) const
{
	return nodeAttr[currentPartInstancePathId][nodeIndex].nodeColor;
}

inline g3dMarkerEnum visKSceneColor::NodeSymbolType(int nodeIndex) const
{
	return (g3dMarkerEnum)nodeAttr[currentPartInstancePathId][nodeIndex].nodeSymbolType;
}

inline g3dMarkerSizeEnum visKSceneColor::NodeSymbolSize(int nodeIndex) const
{
	return (g3dMarkerSizeEnum)nodeAttr[currentPartInstancePathId][nodeIndex].nodeSymbolSize;
}

#endif // #ifndef visKSceneColor_h