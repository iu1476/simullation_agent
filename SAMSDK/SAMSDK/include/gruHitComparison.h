/* -*- mode: c++ -*- */
#ifndef gruHitComparison_h
#define gruHitComparison_h

// Begin local includes
enum gruBasicPickType 
{
    gru_Annotation,
    gru_Point,
    gru_Csys,
    gru_Line,
    gru_Plane,
    gru_Lump,
    gru_Feature
};


enum gruSpecificPickType
{
    gru_ViewportAnnotation,

    gru_RefPoint,
    gru_DatumPoint,
    gru_Vertex,
    gru_Node,
    gru_IP,

    gru_DatumCsys,

    gru_DatumAxis,
    gru_Edge,
    gru_MeshEdge,

    gru_DatumPlane,
    gru_Face,
    gru_MeshFace,

    gru_Cell,
    gru_Element,

    gru_FeatureType
};

int gruCreatePriority(gruBasicPickType a, gruSpecificPickType b);
int gruComparePickType(int a, int b);
int gruCompareSpecificPickType(int a, int b);

#endif
