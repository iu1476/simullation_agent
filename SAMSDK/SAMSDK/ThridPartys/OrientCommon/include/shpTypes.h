#ifndef shpTypes_h
#define shpTypes_h

// Begin local includes
// End local includes

#define shp_NonSensicalReal32 FLT_MAX 
#define shp_NotSuppliedReal32 -FLT_MAX 

#define shp_MaxFacesPerElem 6
#define shp_MaxNodesPerElem 40
#define shp_MaxIntPtPerElem 90
#define shp_MaxEdgesPerFace 4
#define shp_MaxNodesPerFace 40
#define shp_MaxNodesPerEdge 40

#define shp_NumPrimitives 15

enum shpPrimitiveEnum
{
	shp_Points = 0,
	shp_Lines,
	shp_Lines2,
	shp_Tris,
	shp_Tris2,
	shp_Quads,
	shp_Quads2,
	shp_Quads9,
	shp_Hexs,
	shp_Hexs2,
	shp_Prisms,
	shp_Prisms2,
	shp_Tetras,
	shp_Tetras2
};

#endif