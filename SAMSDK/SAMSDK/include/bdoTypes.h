#ifndef bdoTypes_h
#define bdoTypes_h

#include <omuPrimEnum.h>

typedef uint bdoId;

enum bdoType {
	bdoType_Assembly = 128,
	bdoType_GeomPart,
	bdoType_PartInstance,
	bdoType_MeshPart,
	bdoType_Odb,
	bdoType_None
};

typedef omuPrimEnum<bdoType, 1>  bdoTypeConst;

enum bdoSpace {
	bdo_3D_Space = 2000,
	bdo_2D_Space,
	bdo_Axisymmetric_Space,
	bdo_Unknown_Space
};

typedef omuPrimEnum<bdoSpace, 3> bdoSpaceConst;

enum bdoAnalysis {
	bdo_Unknown_Analysis = 4000,
	bdo_DeformableBody_Analysis,
	bdo_DiscreteRigidSurface_Analysis,
	bdo_AnalyticRigidSurface_Analysis,
	bdo_Eulerian_Analysis
};

typedef omuPrimEnum<bdoAnalysis, 3> bdoAnalysisConst;


typedef omuPrimEnum<bdoSpace, 1>    bdoSpaceDimensionalityConst;

#endif // !

