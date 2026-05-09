#ifndef rgnCRegionType_h
#define rgnCRegionType_h

// Begin local includes

// Enumeration to specify the type of filter specified the procedures using  
// the region selection step
enum rgnCRegionTypeEnum 
{
	rgnC_INVALID_REGION = 0,
	rgnC_POINT_REGION,
	rgnC_CONTINUUM_REGION,
	rgnC_SURFACE_REGION,
	rgnC_BODY_REGION,
	rgnC_GEOMETRIC_REGION,
	rgnC_GEOMETRIC_BODY_REGION,
	rgnC_REFPOINT_REGION,
	rgnC_ELEMENT_REGION,
	rgnC_NODE_REGION,
	rgnC_NONMESHABLEWIRE_REGION,
	rgnC_NONCONFORM_PNT_REGION,  // Attachment points, nodes, reference points
	rgnC_ATTACHMENTLINE_REGION,        // Attachment lines
	rgnC_GEOM_SET_SURF_REGION,
	rgnC_FACE_SET_SURF_REGION
};

#endif  // #ifdef rgnC_RegionType_h
