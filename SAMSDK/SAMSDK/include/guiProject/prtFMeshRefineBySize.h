/* -*- mode: c++ -*- */
#ifndef prtFMeshRefineBySize_h
#define prtFMeshRefineBySize_h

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

class prtFMeshRefineBySize : public prtFReMesh
{
public:

    // Constructors, Destructor
	prtFMeshRefineBySize(
        uint pagenum,
        ftrFeatureList* fl,
        QString region,
        double meshSize,
        double length,
		double width,
		double height,
		double lengthTransition,
		double WidthTransition,
		double HeightTransition, 
		QString modelName,
		QString partName);

	prtFMeshRefineBySize(
		uint pagenum,
		ftrFeatureList* fl,
		QString region,
		int RefinementLevels,
		QString RefinementSizeControl,
		double RefinementSize);

	prtFMeshRefineBySize(const prtFMeshRefineBySize&);
    virtual ~prtFMeshRefineBySize();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    //virtual ftrFeature* Copy() const;

    bool Regenerate();
    bool OK() const;       			// is feature sanity OK?

protected:

private:

    bool      _ok;
    QString _region;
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


public:

    prtFMeshRefineBySize(const clsReadVisitor&);
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
private:
    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFMeshRefineBySize> prtFMeshRefineBySizeAC;

#endif