/* -*- mode: c++ -*- */
#ifndef prtFStiffenedPlateMesh_h
#define prtFStiffenedPlateMesh_h

//
// Includes
//

//
// Begin local includes
//

#include <prtFFeature.h>
#include <QStringList>
#include <MeshRefineStrucUtils.h>
//
// Forward Declaration
//
class bmeMesh;

//
// Base class definition
//

class prtFStiffenedPlateMesh : public prtFFeature
{
public:

    // Constructors, Destructor

	prtFStiffenedPlateMesh(
		uint pagenum,
		ftrFeatureList* fl,
		QStringList XBarList,
		QStringList YBarList,
		QStringList insertPoint,
		QStringList startVector,
		QStringList endVector,
		double angle,
        bool includePlate,
        bool addBeamsOnTheSides);

    prtFStiffenedPlateMesh(const prtFStiffenedPlateMesh&);
    virtual ~prtFStiffenedPlateMesh();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?

protected:

public:
	cowListInt  _beamXElementLabels;
	cowListInt  _beamYElementLabels;
private:

    bmeMesh*  _mesh;
    bool      _ok;
    QStringList _XBarList;
    QStringList _YBarList;
    QStringList _insertPoint;
    QStringList _startVector;
    QStringList _endVector;
    double _angle;
    bool _includePlate;
    bool _addBeamsOnTheSides;

public:

    prtFStiffenedPlateMesh(const clsReadVisitor&);
    void getElementLabels(cowListInt& beamElementLabels, cowListInt& shellElementLabels);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:

    clsUid m_ClsUid;
    int nodeStartIndex;

	str_NODE convertToNode(QStringList list_point);
    void createNodesData(QVector<int> &nodeLabels, int startLabel, QVector<float> &coords, QStringList list_point, int meshYNum, int  meshXNum, float meshXSize, float meshYSize, int *nodeId, bool rotate);
    void createShellElementData(int* elementLabels, int& startLabel, int* connectivity, int *elementId, int meshYNum, int  meshXNum);
    void createBeamData(int* elementBeamLabels, int& startLabel, int* connectivityBeam, int *beamElementId, int *beamLabel, int meshYNum, int  meshXNum, int indexXValue);
    void rotateNodes(QVector<float> &coords, float alpha, float beta, float gamma);
};


typedef ftrAccessor<prtFStiffenedPlateMesh> prtFStiffenedPlateMeshAC;

#endif  // #ifdef prtFStiffenedPlateMesh_h