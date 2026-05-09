#ifndef sesCLightEnums_h
#define sesCLightEnums_h

enum sesCLightTypeEnm
{
    sesC_DirectionalLight = 0,
    sesC_PointLight,
    sesC_SpotLight
};

enum sesCLightPlacementEnm
{
    sesC_CameraLight = 0,
    sesC_ModelLight,
    sesC_CameraPlaneLight  // For compatibility with old test results
};

enum sesCLightingViewpointEnm
{
    sesC_InfiniteViewpoint = 0,
    sesC_LocalViewpoint
};

enum sesCLightShadingEnm
{
    sesC_GouraudShading = 0,
    sesC_PhongShading
};

#endif