/* -*- mode: c++ -*- */
#ifndef prtFReverseNormals_h
#define prtFReverseNormals_h

#include <prtFReMesh.h>
#include <prtFFeature.h>
#include <omuPrimTuple.h>
#include <bmeTypes.h>
#include <vector>
#include <gdyCompositeHitSet.h>

#ifdef _WINDOWS
#include <cm2license.h>
#include <meshtools.h>
#endif
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFReverseNormals : public prtFReMesh
{
public:
	
	// Constructors, Destructor
	prtFReverseNormals(
		uint pagenum,
		ftrFeatureList* fl,
		QString modelName,
		QString partName,
		const gdyCompositeHitSet& hit_set,
		int guidElemLabel);

	prtFReverseNormals(const prtFReverseNormals&);
	virtual ~prtFReverseNormals();
	
	bool Regenerate();
	bool OK() const;       			// is feature sanity OK?

	bool reverseElements(const cowListInt& elemIds, bool flip = false);

protected:

private:

	bool      _ok;
	
	gdyCompositeHitSet _hit_set;
	int _guidElemLabel;

	//QString _region;

//public:
//
//	virtual typTypeTag     DynTypeId() const;
//
//	static typTypeTag      TypeId();
private:
	clsUid m_ClsUid;
};


typedef ftrAccessor<prtFReverseNormals> prtFReverseNormalsAC;

#endif