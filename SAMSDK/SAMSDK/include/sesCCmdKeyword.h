/* -*- mode: c++ -*- */
#ifndef sesCCmdKeyword_h
#define sesCCmdKeyword_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <sesCSesKeyword.h>

//
// SECTION: Color names
//
#define  sesC_COLOR_BLACK_Kwd        "Black"
#define  sesC_COLOR_WHITE_Kwd        "White"
#define  sesC_COLOR_RED_Kwd          "Red"
#define  sesC_COLOR_ORANGE_Kwd       "Orange"
#define  sesC_COLOR_LIGHT_ORANGE_Kwd "Light orange"
#define  sesC_COLOR_PURPLE_Kwd       "Purple"
#define  sesC_COLOR_BLUE_Kwd         "Blue"
#define  sesC_COLOR_MED_BLUE_Kwd     "Medium blue"
#define  sesC_COLOR_SKY_BLUE_Kwd     "Sky blue"
#define  sesC_COLOR_CYAN_Kwd         "Cyan"
#define  sesC_COLOR_AQUA_Kwd         "Aqua"
#define  sesC_COLOR_GREEN_Kwd        "Green"
#define  sesC_COLOR_SPRING_GREEN_Kwd "Spring green"
#define  sesC_COLOR_YELLOW_Kwd       "Yellow"
#define  sesC_COLOR_GOLD_Kwd         "Gold"
#define  sesC_COLOR_DARK_GOLD_Kwd    "Dark gold"
#define  sesC_COLOR_CHARTREUSE_Kwd   "Chartreuse"
#define  sesC_COLOR_GREY20_Kwd       "Grey20"
#define  sesC_COLOR_GREY60_Kwd       "Grey60"
#define  sesC_COLOR_GREY80_Kwd       "Grey80"
#define  sesC_COLOR_DEFAULT_Kwd      "Default"

// HACK: To be obsoleted.
#define  sesC_COLOR_MAGENTA_Kwd      "Magenta"
#define  sesC_COLOR_GREY10_Kwd       "Grey10"
#define  sesC_COLOR_GREY30_Kwd       "Grey30"
#define  sesC_COLOR_GREY40_Kwd       "Grey40"
#define  sesC_COLOR_GREY50_Kwd       "Grey50"
#define  sesC_COLOR_GREY70_Kwd       "Grey70"
#define  sesC_COLOR_GREY90_Kwd       "Grey90"

// session object methods

#define  sesC_ArrowCtor_Kwd          "Arrow"
#define  sesC_TextCtor_Kwd           "Text"
#define  sesC_Session_map_Kwd        "map"
#define  sesC_ViewportCtor_Kwd       "Viewport"

// session object members

#define  sesC_arrowRepository_Kwd    "arrows"
#define  sesC_colorRepository_Kwd    "colors"
#define  sesC_textRepository_Kwd     "texts"
#define  sesC_viewportRepository_Kwd "viewports"

#define  sesC_arrowDefaults_Kwd      "arrowDefaults"
#define  sesC_textDefaults_Kwd       "textDefaults"

#define  sesC_currentViewportName_Kwd "currentViewportName"
#define  sesC_viewportAnnotationOptionsDefaults_Kwd	"defaultViewportAnnotationOptions"

#define  sesC_graphicsInfo_Kwd        "graphicsInfo"
#define  sesC_getGLVendor_Kwd         "glVendor"
#define  sesC_getGLRenderer_Kwd       "glRenderer"
#define  sesC_getGLVersion_Kwd        "glVersion"
#define  sesC_getGLXClientVendor_Kwd  "glxClientVendor"
#define  sesC_getGLXClientVersion_Kwd "glxClientVersion"
#define  sesC_getGLXServerVendor_Kwd  "glxServerVendor"
#define  sesC_getGLXServerVersion_Kwd "glxServerVersion"

// text object

#define  sesC_textObject_Kwd	    "text"

#define  sesC_text_name_Kwd	    "name"
#define  sesC_text_origin_Kwd	    "origin"
#define  sesC_text_text_Kwd	    "text"
#define  sesC_text_color_Kwd	    "color"
#define  sesC_text_font_Kwd	    "font"

// arrow object

#define  sesC_arrowObject_Kwd	    "arrow"

#define  sesC_arrow_name_Kwd	    "name"
#define  sesC_arrow_startPoint_Kwd  "startPoint"
#define  sesC_arrow_endPoint_Kwd    "endPoint"
#define  sesC_arrow_color_Kwd	    "color"
#define	 sesC_arrow_lineStyle_Kwd   "lineStyle"
#define  sesC_arrow_lineThickness_Kwd  "lineThickness"


// viewport methods

#define  sesC_viewport_offset_Kwd	"offset"
#define  sesC_viewport_bringToFront_Kwd "bringToFront"
#define  sesC_viewport_sendToBack_Kwd	"sendToBack"
#define  sesC_viewport_makeCurrent_Kwd	"makeCurrent"
#define  sesC_viewport_maximize_Kwd     "maximize"
#define  sesC_viewport_minimize_Kwd     "minimize"
#define  sesC_viewport_restore_Kwd      "restore"
#define  sesC_viewport_deltaX_Kwd       "deltaX"
#define  sesC_viewport_deltaY_Kwd       "deltaY"

// viewport members

#define  sesC_viewport_name_Kwd	             "name"
#define  sesC_viewport_origin_Kwd            "origin"
#define  sesC_viewport_width_Kwd             "width"
#define  sesC_viewport_height_Kwd            "height"
#define  sesC_viewport_border_Kwd            "border"
#define  sesC_viewport_titleBar_Kwd          "titleBar"
#define  sesC_viewport_titleStyle_Kwd        "titleStyle"
#define  sesC_viewport_customTitleString_Kwd "customTitleString"
#define  sesC_viewportAnnotationOptions_Kwd  "viewportAnnotationOptions"
#define  sesC_viewport_displayMode_Kwd	     "displayMode"
#define  sesC_viewport_visibleLayers_Kwd     "visibleLayers"
#define  sesC_viewport_currentLayer_Kwd      "currentLayer"
#define  sesC_viewport_viewManipLayers_Kwd   "viewManipLayers"
#define  sesC_viewport_plotStateLayers_Kwd   "plotStateLayers"
#define  sesC_viewport_plotOptionsLayers_Kwd "plotOptionsLayers"
#define  sesC_viewport_animationLayers_Kwd   "animationLayers"
#define  sesC_viewport_fieldOutputLayers_Kwd "fieldOutputLayers"
#define  sesC_viewport_layerOffset_Kwd	     "layerOffset"
#define  sesC_viewport_windowState_Kwd       "windowState"
#define  sesC_viewport_iconOrigin_Kwd        "iconOrigin"
#define  sesC_viewport_iconWidth_Kwd         "iconWidth"
#define  sesC_viewport_iconHeight_Kwd        "iconHeight"
#define  sesC_viewport_currentOrigin_Kwd     "currentOrigin"
#define  sesC_viewport_currentWidth_Kwd      "currentWidth"
#define  sesC_viewport_currentHeight_Kwd     "currentHeight"
#define  sesC_viewport_applyLinkedCommands_Kwd "applyLinkedCommands"
#define  sesC_viewport_appendToLayersKwd     "appendToLayers"
#define  sesC_viewport_synchLyrsKwd          "synchLayers"
#define  sesC_viewport_synchTypeKwd          "synchType"

#define  sesC_viewport_layerAttrKwd          "__layerAttributes__"

#define  sesC_LegendUseKwd              "legend"
#define  sesC_LegendBBoxUseKwd          "legendBox"
#define  sesC_LegendNumDigitsKwd        "legendDecimalPlaces"
#define  sesC_LegendPositionKwd         "legendPosition"
#define  sesC_LegendHeightKwd           "legendHeight"
#define  sesC_LegendWidthKwd            "legendWidth"
#define  sesC_LegendFontNameKwd         "legendFont"
#define  sesC_LegendTextColorKwd        "legendTextColor"
#define  sesC_LegendBackgroundKwd       "legendBackground"
#define  sesC_LegendBackgroundStyleKwd  "legendBackgroundStyle"
#define  sesC_LegendNumberFormatKwd     "legendNumberFormat"
#define  sesC_LegendBackgroundColorKwd  "legendBackgroundColor"
#define  sesC_LegendMinMaxUseKwd        "legendMinMax"
#define  sesC_LegendTitleUseKwd         "legendTitle"

#define  sesC_TitleUseKwd               "title"
#define  sesC_TitleBBoxUseKwd           "titleBox"
#define  sesC_TitlePositionKwd          "titlePosition"
#define  sesC_TitleHeightKwd            "titleHeight"
#define  sesC_TitleWidthKwd             "titleWidth"
#define  sesC_TitleFontNameKwd          "titleFont"
#define  sesC_TitleTextColorKwd         "titleTextColor"
#define  sesC_TitleBackgroundKwd        "titleBackground"
#define  sesC_TitleBackgroundStyleKwd   "titleBackgroundStyle"
#define  sesC_TitleBackgroundColorKwd   "titleBackgroundColor"

#define  sesC_StateUseKwd               "state"
#define  sesC_StateBBoxUseKwd           "stateBox"
#define  sesC_StatePositionKwd          "statePosition"
#define  sesC_StateHeightKwd            "stateHeight"
#define  sesC_StateWidthKwd             "stateWidth"
#define  sesC_StateFontNameKwd          "stateFont"
#define  sesC_StateTextColorKwd         "stateTextColor"
#define  sesC_StateBackgroundStyleKwd   "stateBackgroundStyle"
#define  sesC_StateBackgroundColorKwd   "stateBackgroundColor"
#define  sesC_StateBackgroundKwd        "stateBackground"

#define  sesC_AnnotationsUseKwd         "annotations"

//
// SECTION: Element & Node label attribute keywords
//
#define  sesC_LabelFontKwd        "labelFont"
#define  sesC_ElemLabelUseKwd     "elemLabels"
#define  sesC_ElemLabelColorKwd   "elemLabelColor"
#define  sesC_FaceLabelUseKwd     "faceLabels"
#define  sesC_FaceLabelColorKwd   "faceLabelColor"
#define  sesC_NodeLabelUseKwd     "nodeLabels"
#define  sesC_NodeLabelColorKwd   "nodeLabelColor"
#define  sesC_NodeSymbolUseKwd    "nodeSymbols"
#define  sesC_NodeSymbolTypeKwd   "nodeSymbolType"
#define  sesC_NodeSymbolColorKwd  "nodeSymbolColor"
#define  sesC_NodeSymbolSizeKwd   "nodeSymbolSize"

//
// SECTION: Attribute display options
//
#define sesC_LoadKwd              "loads"
#define sesC_BCKwd                "bcs"
#define sesC_FieldKwd             "predefinedFields"

#define sesC_AdaptiveMeshConstraintKwd     "adaptiveMeshConstraints"
#define sesC_DispAdaptiveMeshConstraintKwd "displacementAdaptiveMeshConstraint"
#define sesC_VelAdaptiveMeshConstraintKwd  "velocityAdaptiveMeshConstraint"

// OBSOLETE KEYWORD 6.2
#define sesC_ICKwd                     "ics"

#define sesC_SectionAssignmentKwd      "sectionAssignments"

#define sesC_InteractionKwd            "interactions"
#define sesC_ConstraintKwd             "constraints"
#define sesC_ConnectorKwd              "connectors"
#define sesC_CnxEndPtsKwd              "cnxEndPoints"
#define sesC_CnxAxesKwd                "cnxLocalAxes"
#define sesC_CnxLabelsKwd              "cnxTypeLabels"
#define sesC_CnxTagsKwd                "cnxTagDisplay"
#define sesC_EnggFtrKwd                "engineeringFeatures"


#define sesC_MechanicalKwd             "mechanical"
#define sesC_ThermalKwd                "thermal"
#define sesC_FluidKwd                  "fluid"
#define sesC_ElectricalKwd             "electrical"
#define sesC_AcousticKwd               "acoustic"
#define sesC_MassDiffusionKwd          "massDiffusion"
#define sesC_OtherKwd                  "other"

#define sesC_ConcentratedForceKwd      "concentratedForce"
#define sesC_MomentKwd                 "moment"
#define sesC_PressureKwd               "pressure"
#define sesC_PipePressureKwd           "pipePressure"
#define sesC_ShellEdgeLoadKwd          "shellEdgeLoad"
#define sesC_SurfaceTractionKwd        "surfaceTraction"
#define sesC_BodyForceKwd              "bodyForce"
#define sesC_LineLoadKwd               "lineLoad"
#define sesC_GravityKwd                "gravity"
#define sesC_BoltLoadKwd               "boltLoad"
#define sesC_PEGLoadKwd                "pegLoad"
#define sesC_RotationalInertialKwd     "rotationalInertialLoad"
#define sesC_CoriolisForceKwd          "coriolisForce"
#define sesC_ConnectorForceKwd         "connectorForce"
#define sesC_ConnectorMomentKwd        "connectorMoment"
#define sesC_FluidRefPressureKwd       "fluidRefPressure"

#define sesC_BodyHeatFluxKwd           "bodyHeatFlux"
#define sesC_SurfaceHeatFluxKwd        "surfaceHeatFlux"
#define sesC_ConcentratedHeatFluxKwd   "concentratedHeatFlux"

#define sesC_ConcentratedPoreFluidKwd  "concentratedPoreFluid"
#define sesC_SurfacePoreFluidKwd       "surfacePoreFluid"
#define sesC_HydroFluidFlowKwd         "hydroFluidFlow"

#define sesC_ConcentratedChargeKwd     "concentratedCharge"
#define sesC_ConcentratedCurrentKwd    "concentratedCurrent"
#define sesC_SurfaceChargeKwd          "surfaceCharge"
#define sesC_SurfaceCurrentKwd         "surfaceCurrent"
#define sesC_BodyChargeKwd             "bodyCharge"
#define sesC_BodyCurrentKwd            "bodyCurrent"

#define sesC_InwardVolAccelKwd         "inwardVolAccel"

#define sesC_BodyConcentrationFluxKwd         "bodyConcentrationFlux"
#define sesC_SurfaceConcentrationFluxKwd      "surfaceConcentrationFlux"
#define sesC_ConcentratedConcentrationFluxKwd "concentratedConcentrationFlux"

#define sesC_AdaptiveMeshConstraintKwd        "adaptiveMeshConstraints"

#define sesC_DisplacementAdaptiveMeshConstraintKwd "displacementAdaptiveMeshConstraint"
#define sesC_VelocityAdaptiveMeshConstraintKwd "velocityAdaptiveMeshConstraint"

#define sesC_DisplacementKwd                  "displacement"
#define sesC_VelocityKwd                      "velocity"
#define sesC_AccelerationKwd                  "acceleration"
#define sesC_SymmetryKwd                      "symmetry"
#define sesC_AntiSymmetryKwd                  "antiSymmetry"
#define sesC_EncastreKwd                      "encastre"
#define sesC_PinnedKwd                        "pinned"
#define sesC_ConnectorDisplacementKwd         "connectorDisplacement"
#define sesC_ConnectorVelocityKwd             "connectorVelocity"
#define sesC_ConnectorAccelerationKwd         "connectorAcceleration"
#define sesC_InertiaReliefKwd                 "inertiaRelief"

#define sesC_FluidWallConditionKwd            "fluidWallCondition"
#define sesC_FluidInletOutletKwd              "fluidInletOutlet"

#define sesC_TemperatureKwd                   "temperature"
#define sesC_SolidTemperatureKwd              "solidTemperature"
#define sesC_ShellTemperatureKwd              "shellTemperature"

#define sesC_EulerianKwd                      "eulerianBC"
#define sesC_EulerianMotionKwd                "eulerianMotionBC"
#define sesC_MassFlowKwd                      "materialFlow"
#define sesC_PorePressureKwd                  "porePressure"
#define sesC_FluidCavityPressureKwd           "fluidCavityPressure"

#define sesC_AcousticPressureKwd              "acousticPressure"
#define sesC_SubmodelKwd                      "submodel"
#define sesC_SubmodelStressBasedKwd           "submodel"
#define sesC_ElectricPotentialKwd             "electricPotential"
#define sesC_ConcentrationKwd                 "concentration"

#define sesC_TemperatureFieldKwd              "temperatureField"
#define sesC_VelocityFieldKwd                 "velocityField"
#define sesC_GeneralFieldKwd                  "generalField"
#define sesC_StressFieldKwd                   "stressField"
#define sesC_HardeningFieldKwd                "hardeningField"
#define sesC_InitialStateFieldKwd             "initialStateField"
#define sesC_MaterialAsgmtFieldKwd            "materialAsgmtField"

#define sesC_FluidDensityKwd                  "fluidDensity"
#define sesC_FluidThermalEnergyKwd            "fluidThermalEnergy"
#define sesC_FluidTurbulenceKwd               "fluidTurbulence"
#define sesC_FluidVelocityKwd                 "fluidVelocity"

#define sesC_SurfaceContactKwd                "surfaceContact"
#define sesC_SelfContactKwd                   "selfContact"
#define sesC_ElasticFoundationKwd             "elasticFoundation"
#define sesC_IncidentWaveKwd                  "incidentWave"
#define sesC_CavityRadiationKwd               "cavityRadiation"
#define sesC_AcousticImpedanceKwd             "acousticImpedance"
#define sesC_ActuatorSensorKwd                "actuatorSensor"
#define sesC_RadiationAmbientKwd              "radiationAmbient"
#define sesC_FilmConditionKwd                 "filmCondition"
#define sesC_ConcRadiationToAmbientKwd        "concentratedRadiationToAmbient"
#define sesC_ConcFilmConditionKwd             "concentratedFilmCondition"
#define sesC_CyclicSymmetryKwd                "cyclicSymmetry"
#define sesC_StdXplCosimulationKwd            "stdXplCosimulation"
#define sesC_ModelChangeKwd                   "modelChange"
#define sesC_PressurePenetrationKwd           "pressurePenetration"
#define sesC_FluidStructCosimulationKwd       "fluidStructCosimulation"

#define sesC_ConstraintEquationKwd            "constraintEquation"
#define sesC_TieConstraintKwd                 "tieConstraint"
#define sesC_RigidBodyConstraintKwd           "rigidBodyConstraint"
#define sesC_DisplayBodyConstraintKwd         "displayBodyConstraint"
#define sesC_EmbeddedRegionKwd                "embeddedRegion"
#define sesC_CouplingConstraintKwd            "couplingConstraint"
#define sesC_ShellSolidCouplingKwd             "shellToSolidCoupling"
#define sesC_MPCConstraintKwd "mpcConstraint"

#define sesC_DiscreteFastenerKwd "discreteFasteners"
#define sesC_PointFastenerKwd "pointFasteners"

#define sesC_PointMassInertiaKwd    "pointMassInertia"
#define sesC_NonstructuralMassKwd   "nonstructuralMass"
#define sesC_HeatCapacitanceKwd     "heatCapacitance"
#define sesC_ContourIntegralKwd     "contourIntegral"
#define sesC_XFEMCrackKwd           "xfemCrack"
#define sesC_SpringToGroundKwd      "springToGround"
#define sesC_TwoPointSpringKwd      "twoPointSpring"

// Attribute symbol size and distribution
//
#define sesC_ScalarSymbolSizeKwd      "otherSymbolSize"
#define sesC_VectorSymbolSizeKwd      "arrowSymbolSize"

#define sesC_BodySymbolDensityKwd     "bodySymbolDensity"
#define sesC_FaceSymbolDensityKwd     "faceSymbolDensity"
#define sesC_EdgeSymbolDensityKwd     "edgeSymbolDensity"
#define sesC_MeshSymbolFractionKwd    "meshSymbolFraction"
#define sesC_ShowFieldsKwd            "showFields"

#endif // sesCCmdKeyword_h