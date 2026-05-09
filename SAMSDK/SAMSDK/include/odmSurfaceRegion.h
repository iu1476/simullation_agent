#ifndef odmSurfaceRegion_h
#define odmSurfaceRegion_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odmRegion.h>
#include <bmeFEMFaceList.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class odmSurfaceRegion : public odmRegion
{
public:
	odmSurfaceRegion(const odmInstance*);

	void process(int numFaceLists, bmeFEMFaceList** faceListArray);

	virtual ~odmSurfaceRegion();

	bool hasBeenProcessed() const { return m_hasBeenProcessed; }

	int getFaceRegion(uint elemIdx, uint faceIdx) const;

	int getFaceRegion(int eClass, int eInClass, uint faceIdx) const;

	int getFaceNodeIndex(int eClass, int eInClass,
		uint faceIdx, int nodeOnFace) const;

	int numFaces(int rgn) const { return m_faceList[rgn]->BitCount(); }

	const bmeFEMFaceList& constGetRegionFaces(int rgn) const {
		return *(m_faceList[rgn]);
	}

private:
	void createMaps();

	int** m_faceRegionMap;
	bmeFEMFaceList** m_faceList;
	bool m_hasBeenProcessed;
};

#endif // #ifndef odmSurfaceRegion_h
