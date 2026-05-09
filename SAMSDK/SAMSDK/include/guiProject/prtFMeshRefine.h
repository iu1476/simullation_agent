/* -*- mode: c++ -*- */
#ifndef prtFMeshRefine_h
#define prtFMeshRefine_h

//
// Includes
//

//
// Begin local includes
//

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

class prtFMeshRefine : public prtFReMesh
{
public:

    // Constructors, Destructor
	prtFMeshRefine(
        uint pagenum,
        ftrFeatureList* fl,
        QString region,
        double meshSize,
        double length,
		double width,
		double height,
		double lengthTransition,
		double WidthTransition,
		double HeightTransition);

	prtFMeshRefine(
		uint pagenum,
		ftrFeatureList* fl,
		QString region,
		int RefinementLevels,
		QString RefinementSizeControl,
		double RefinementSize,
		QString modelName, 
		QString partName);

	prtFMeshRefine(
		uint pagenum,
		ftrFeatureList* fl,
		gdyCompositeHitSet hit_set,
		int RefinementLevels,
		QString RefinementSizeControl,
		double RefinementSize,
		QString modelName,
		QString partName,
		int entityType = 0);

	prtFMeshRefine(const prtFMeshRefine&);
    virtual ~prtFMeshRefine();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    //virtual ftrFeature* Copy() const;

    bool Regenerate();
    bool OK() const;       			// is feature sanity OK?

protected:

private:

	enum inputType
	{
		regionType = 1,
		hitSetType = 2
	};

	inputType _inputType;
    bool      _ok;
    QString _region;
	gdyCompositeHitSet _hit_set;
	double _meshSize;
	double _length;
	double _width;
	double _height;
	double _lengthTransition;
	double _WidthTransition;
	double _HeightTransition;

	int		_RefinementLevels;
	QString _RefinementSizeControl;
	double	_RefinementSize;
	int _entityType = 0;

	int _AngleCenterNode;
	double _CrcleCenterNum[3];
	double _ProlongationCorner[4];

public:

    prtFMeshRefine(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFMeshRefine> prtFMeshRefineAC;

#endif