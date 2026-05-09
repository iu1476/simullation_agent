#ifndef odmElementClassMap_h
#define odmElementClassMap_h

#include <utfResEnum.h>
#include <odiCOdmEnum.h>

class shpShape;
class bmeMesh;
class bmeFEMElemList;

struct odmElemClassData
{
	int stride; // 0, 0
	int startIdx; // 4, 1
	int numLocPerSurf; // 8, 2
	int dataWidth; // 12, 3
	int dataSize; // 16, 4
	resFieldCompletenessEnm completeness; // 20, 5
	uint dataTypeFlags; // 24, 6

	void Init()
	{
		stride = 0;
		startIdx = -1;
		numLocPerSurf = 0;
		dataWidth = 0;
		dataSize = 0;
		completeness = res_FIELD_EMPTY;
		dataTypeFlags = 0;
	}

	odmElemClassData& operator==(const odmElemClassData& copy)
	{
		if (this != &copy)
		{
			stride = copy.stride;
			startIdx = copy.startIdx;
			numLocPerSurf = copy.numLocPerSurf;
			dataWidth = copy.dataWidth;
			dataSize = copy.dataSize;
			completeness = copy.completeness;
			dataTypeFlags = copy.dataTypeFlags;
		}
		return *this;
	}
};

class odmElementClassMap
{
public:
	odmElementClassMap(const bmeMesh*, odmPositionEnm, bool);
	odmElementClassMap(const odmElementClassMap&);
	~odmElementClassMap();

public:
	const bmeMesh* constMesh() const { return m_mesh; }
	int numClasses() const { return m_numElemClass; }

public:
	const odmElemClassData* constGetClassDataArray() const { return m_classDataArray; }
	const odmElemClassData& constGetClassData(int idx) const { return m_classDataArray[idx]; }

	int getSize() const;
	bool isClassEmpty(int idx) const;
	int getClassStride(int idx) const { return m_classDataArray[idx].stride; }
	int getClassStartIdx(int idx) const { return m_classDataArray[idx].startIdx; }
	int getNumLocPerSurf(int idx) const { return m_classDataArray[idx].numLocPerSurf; }
	int getClassWidth(int idx) const { return m_classDataArray[idx].dataWidth; }
	int getClassLength(int idx) const { return m_classDataArray[idx + 1].startIdx - m_classDataArray[idx].startIdx; }
	int getClassDataSize(int idx) const { return m_classDataArray[idx].dataSize; }
	resFieldCompletenessEnm getClassCompleteness(int idx) const { return m_classDataArray[idx].completeness; }
	int getClassDataTypeFlags(int idx) const { return m_classDataArray[idx].dataTypeFlags; }
	inline int getClassIndex(int idx, int elementInClass, int locIndex) const;
public:
	bool hasRebar(int idx) const;
	bool hasOrientation(int idx) const;
	bool is3dShell(int idx) const;
	bool has2OSolidQuadFaces(bool& flag) const;

public:
	void setClassCompleteness(int, resFieldCompletenessEnm);
	void setClassEmpty(int idx);
	void setClassWidth(int idx, int width) { m_classDataArray[idx].dataWidth = width; }
	void setDataSize(int idx, int sz);
	void setClassDataTypeFlags(int idx, uint flags) { m_classDataArray[idx].dataTypeFlags = flags; }

public:
	int getMaxLength() const { return m_maxLength; }
	int getTotalDataLength() const { return m_totalDataLength; }

public:
	int getDataLength(const bmeFEMElemList*);

public:
	static int getStride(odmPositionEnm, const shpShape*, bool);

public:
	bool getLocalIndices(int pos, int& clsIdx, int& elemIdx, int& elemLoc);

private:
	const bmeMesh* m_mesh; // 0, 0
	int m_numElemClass; // 8, 2
	odmElemClassData* m_classDataArray; // 16, 2
	odmPositionEnm m_outputPos; // 24, 6
	int m_maxLength; // 28, 7
	int m_totalDataLength; // 32, 8
	bool m_includeFaceNodes; // 36
	bool m_unknown; // 37
};

inline int odmElementClassMap::getClassIndex(int idx, int elementInClass, int locIndex) const
{
	if (m_classDataArray[idx].startIdx == m_classDataArray[idx + 1].startIdx)
		return -1;

	if (!m_unknown || m_classDataArray[idx].stride <= 0)
		locIndex = 0;

	return m_classDataArray[idx].startIdx + locIndex + elementInClass * m_classDataArray[idx].stride;
}
#endif