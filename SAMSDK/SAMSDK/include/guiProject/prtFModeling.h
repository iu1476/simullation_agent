#ifndef prtFModeling_h
#define prtFModeling_h
//
// Begin local includes
//
#include <prtFReMesh.h>
#include <prtFFeature.h>
#include <QStringList>
#include <MeshRefineStrucUtils.h>
#include <gdyCompositeHitSet.h>
#include <cowMapInt2ListInt.h>
#include <cowMapInt2ArrayString.h>
#include <SAMMeshEditTypes.h>
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFModeling : public prtFReMesh
{
public:

	// Constructors, Destructor

	prtFModeling(
		uint pagenum,
		ftrFeatureList* fl,
		double bdesk,
		double b1,
		double b2,
		double hdesk,
		double h1,
		double h2,
		double R,
		double L,
		double meshSize,
		int number,
		QString modelName,
		QString partName);

	prtFModeling(const prtFModeling&);
	virtual ~prtFModeling();
	

	bool Regenerate();
	str_NODE AssigncoordinateValue(double, double, double);
	void interpolatePoints(str_NODE n1, str_NODE n2, int N, vector<str_NODE>& points);

	double calculateDistance(const str_NODE n1, const str_NODE n2);
	bool findIntersection(const str_NODE n1, const str_NODE n2, const str_NODE n3, const str_NODE n4, str_NODE& intersection);
	void solveEquations(const Vector3D& AB, const Vector3D& CD, const Vector3D& AC, double& s, double& t);
	bool findIntersectionNode(const str_NODE n1, const str_NODE n2, const str_NODE n3, const str_NODE n4, str_NODE& intersection);
	double calculateAngle(const str_NODE n1, const str_NODE n2, const str_NODE n3);
private:

	//bmeMesh*  _mesh;
	//ftrFeatureList* _fl;
	bool      _ok;
	double _bdesk;
	double _b1;
	double _b2;
	double _hdesk;
	double _h1;
	double _h2;
	double _R;
	double _L;
	double _meshSize;
	int _number;

public:

	/*prtFModeling(const clsReadVisitor&);*/

private:
	clsUid m_ClsUid;
	int nodeStartIndex;
};


typedef ftrAccessor<prtFModeling> prtFModelingAC;
#endif


