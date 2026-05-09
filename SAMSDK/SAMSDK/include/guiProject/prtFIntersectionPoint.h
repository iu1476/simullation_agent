#ifndef prtFIntersectionPoint_h
#define prtFIntersectionPoint_h
//
// Begin local includes
//

#include <prtFReMesh.h>
#include <QStringList>
#include <MeshRefineStrucUtils.h>
#include <gdyCompositeHitSet.h>
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFIntersectionPoint : public prtFReMesh
{
public:

	// Constructors, Destructor

	prtFIntersectionPoint(
		uint pagenum,
		ftrFeatureList* fl,
		gdyCompositeHitSet hitSet1,
		/*gdyCompositeHitSet hitSet2,*/
		QString modelName = "",
		QString partName = "");

	prtFIntersectionPoint(const prtFIntersectionPoint&);
	virtual ~prtFIntersectionPoint();
	

	bool Regenerate();
	bool OK() const;       			// is feature sanity OK?


	prtFIntersectionPoint(const clsReadVisitor&);
	
private:
	
	clsUid m_ClsUid;
	//int nodeStartIndex;
	bool      _ok;
	gdyCompositeHitSet _hitSet1;
	gdyCompositeHitSet _hitSet2;
};


typedef ftrAccessor<prtFIntersectionPoint> prtFIntersectionPointAC;
#endif

