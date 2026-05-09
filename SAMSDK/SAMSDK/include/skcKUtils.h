/* -*- mode: c++ -*- */
#ifndef skcKUtils_h
#define skcKUtils_h

//
// Includes
//


// Begin local includes
#include <caxStruct.h>
#include <QString>

class skcPDO;
class skcSketchEditor;
class skcGeom;
class skcSketch;
class gmlGeometricModel;

class skcKUtils
{
public:
	static skcPDO* GetCurrentSketchPDO();

	static skcSketchEditor* GetCurrentSketchEditor();

	static bool NormalsAligned(
		const caxPoint tangent_eval_point,
		const caxVector profile_tangent_vector,
		const gmlGeometricModel* gm,
		bool& aligned
	);

	/// Makes sense only for analytic rigid parts
	static bool NormalsAligned(
		const skcSketch* sketch,
		const gmlGeometricModel* gm);

	static QString GetParameterReposPath(
		const QString& modelName,
		int sketchId);
};

// #endif


#endif  // #ifdef skcKUtils_h