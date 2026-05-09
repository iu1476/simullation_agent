/* -*- mode: c++ -*- */
#ifndef sesCDisplayOptions_h
#define sesCDisplayOptions_h

//
// Includes
//


//
// Begin local includes
//

#include <QString>
#include <clsxpListString.h>
#include <omuShortcut.h>
#include <sesCCanvasEnums.h>
#include <typTypeTag.h>
#include <g3dColor.h>
#include <sesCAttDisplayOptions.h>
#include <clsUid.h>

class omuPrimTuple;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

static const int sesCMAX_HIGHLIGHT_LEVEL = 10;
static const int sesCPRESELECT_HIGHLIGHT_LEVEL = 9;
//
// Constants
//

const float sesCDEFAULT_FEATURE_ANGLE = 20.0f;

//
// Class definition
//

class sesCDisplayOptions
{
public:

    // Constructor, Destructor
    sesCDisplayOptions();
    ~sesCDisplayOptions();

    // Set General Options
    void SetRenderStyle(sesCRenderStyleEnm style) { renderStyle = style; }
    void SetGeomHiddenEdges(bool onoff);
    void SetGeomEdgesInShaded(bool onoff);
    void SetGeomSilhouetteEdges(bool onoff) { geomSilhouetteEdges = onoff; }

    // Get General options
    sesCRenderStyleEnm GetRenderStyle() const { return renderStyle; }
    bool GetGeomHiddenEdges() const { return geomHiddenEdges; }
    bool GetGeomEdgesInShaded() const { return geomEdgesInShaded; }
    bool GetGeomSilhouetteEdges() const { return geomSilhouetteEdges; }

    // Idealized geometry display options
    bool GetRenderBeamProfiles() const { return renderBeamProfiles; }
    void SetRenderBeamProfiles(bool onoff);

    float GetBeamScaleFactor() const { return beamScaleFactor; }
    void SetBeamScaleFactor(float val);

	bool GetBeamOrientation() const { return renderBeamOrientation; }
	void SetBeamOrientation(bool onoff);

    bool GetRenderShellThickness() const { return renderShellThickness; }
    void SetRenderShellThickness(bool onoff);

    float GetShellScaleFactor() const { return shellScaleFactor; }
    void SetShellScaleFactor(float val);

    // Set Assembly Options
    void SetStep(const omuShortcut& stp);
    //  method used to set name be fore shipping to gui
    void SetStepNameFromShortcut();
    void SetColorCoding(bool onoff);

    // View Cut Set options
    void SetShowCut(bool onoff);
    void SetActiveCutName(const QString& cutName);
    void SetCapWidth(double w);
    void SetCutCapColor(const QString& color);

    void SetInvisibleInstances(const cowListString& invisInst);
    void AddInvisibleInstance(const QString& instName);
    void RemoveInvisibleInstance(const QString& instName);
    const cowListString& InvisibleInstances() const { return invisibleInstances; }

    void SetVisibleInstances(const cowListString& visInst);
    void AddVisibleInstance(const QString& instName);
    void RemoveVisibleInstance(const QString& instName);
    const cowListString& VisibleInstances() const { return visibleInstances; }

    // Set Highlight Options
    void SetHighlightColor(int level, const g3dColor& color);
    void SetDefaultHighlightColors();
    void SetDefaultHighlightThickness();
    void SetHighlightThickness(double th) { highlightThickness[0] = th; }
    void SetHighlightThickness(int level, double th);
    void SetHighlightStyle(g3dLineStyleEnum  sty) { highlightStyle = sty; }
    void SetHighlightMarker(g3dMarkerEnum m);
    void SetHighlightMarkerSize(double sz) { highlightMarkerSize = sz; }
    void SetHighlightTinyEdgeMarker(bool tf, int level = -1);

    // Set attribute display options
    void SetLoads(bool onoff);
    void SetBcs(bool onoff);
    void SetFields(bool  onoff);
    void SetInteractions(bool onoff);
    void SetConstraints(bool onoff);
    void SetConnectors(bool onoff);
    void SetEngineeringFeatures(bool onoff);
    void SetSectionAssignments(bool onoff);
    void SetAdaptiveMeshConstraints(bool onoff);
    void SetCnxEndPts(bool onoff);
    void SetCnxAxes(bool onoff);
    void SetCnxLabels(bool onoff);
    void SetCnxTags(bool onoff);
    void SetGeometricRestrictions(bool onoff);
    void SetStopConditions(bool onoff);
    void SetTasks(bool onoff);

    void SetConcentratedForce(bool onoff);
    void SetMoment(bool onoff);
    void SetPressure(bool onoff);
    void SetPipePressure(bool onoff);
    void SetShellEdgeLoad(bool onoff);
    void SetSurfaceTraction(bool onoff);
    void SetBodyForce(bool onoff);
    void SetLineLoad(bool onoff);
    void SetGravity(bool onoff);
    void SetBoltLoad(bool onoff);
    void SetPEGLoad(bool onoff);
    void SetRotationalInertialLoad(bool onoff);
    void SetCoriolisForce(bool onoff);
    void SetConnectorForce(bool onoff);
    void SetConnectorMoment(bool onoff);
    void SetInertiaRelief(bool onoff);
    void SetFluidRefPressure(bool oo);

    void SetBodyHeatFlux(bool onoff);
    void SetSurfaceHeatFlux(bool onoff);
    void SetConcentratedHeatFlux(bool onoff);

    void SetConcentratedPoreFluid(bool onoff);
    void SetSurfacePoreFluid(bool onoff);
    void SetHydroFluidFlow(bool onoff);

    void SetConcentratedCharge(bool onoff);
    void SetConcentratedCurrent(bool onoff);
    void SetSurfaceCharge(bool onoff);
    void SetSurfaceCurrent(bool onoff);
    void SetBodyCharge(bool onoff);
    void SetBodyCurrent(bool onoff);

    void SetInwardVolAccel(bool onoff);

    void SetBodyConcentrationFlux(bool onoff);
    void SetSurfaceConcentrationFlux(bool onoff);
    void SetConcentratedConcentrationFlux(bool onoff);

    void SetDisplacementAdaptiveMeshConstraint(bool onoff);
    void SetVelocityAdaptiveMeshConstraint(bool onoff);

    void SetDisplacement(bool onoff);
    void SetVelocity(bool onoff);
    void SetAcceleration(bool onoff);
    void SetSymmetry(bool onoff);
    void SetConnectorDisplacement(bool onoff);
    void SetConnectorVelocity(bool onoff);
    void SetConnectorAcceleration(bool onoff);

    void SetFluidWallCondition(bool oo);
    void SetFluidInletOutlet(bool oo);

    void SetEulerianBC(bool onoff);
    void SetEulerianMotionBC(bool onoff);
    void SetTemperature(bool onoff);
    void SetMassFlow(bool onoff);
    void SetPorePressure(bool onoff);
    void SetFluidCavityPressure(bool onoff);
    void SetElectricPotential(bool onoff);
    void SetConcentration(bool onoff);
    void SetAcousticPressure(bool onoff);
    void SetSubmodel(bool onoff);
    void SetSubmodelStressBased(bool onoff);

    void SetTemperatureField(bool onoff);
    void SetVelocityField(bool onoff);
    void SetGeneralField(bool onoff);
    void SetStressField(bool onoff);
    void SetHardeningField(bool onoff);
    void SetInitialStateField(bool onoff);
    void SetMaterialAsgmtField(bool onoff);
    void SetFluidDensity(bool oo);
    void SetFluidTurbulence(bool oo);
    void SetFluidThermalEnergy(bool oo);
    void SetFluidVelocity(bool oo);

    void SetSurfaceContact(bool onoff);
    void SetSelfContact(bool onoff);
    void SetElasticFoundation(bool onoff);
    void SetIncidentWave(bool onoff);
    void SetCavityRadiation(bool onoff);
    void SetAcousticImpedance(bool onoff);
    void SetActuatorSensor(bool onoff);
    void SetRadiationAmbient(bool onoff);
    void SetFilmCondition(bool onoff);
    void SetConcRadiationToAmbient(bool onoff);
    void SetConcFilmCondition(bool onoff);
    void SetCyclicSymmetry(bool onoff);
    void SetStdXplCosimulation(bool onoff);
    void SetModelChange(bool onoff);
    void SetPressurePenetration(bool onoff);
    void SetFluidStructCosimulation(bool onoff);

    void SetConstraintEquation(bool onoff);
    void SetTieConstraint(bool onoff);
    void SetRigidBodyConstraint(bool onoff);
    void SetDisplayBodyConstraint(bool onoff);
    void SetCouplingConstraint(bool onoff);
    void SetShellSolidCoupling(bool onoff);
    void SetEmbeddedRegion(bool onoff);
    void SetMPCConstraint(bool onoff);

    void SetDiscreteFastener(bool onoff);
    void SetPointFastener(bool onoff);

    void SetPointMassInertia(bool onoff);
    void SetNonstructuralMass(bool onoff);
    void SetHeatCapacitance(bool onoff);
    void SetSeamCrack(bool onoff);
    void SetContourIntegral(bool onoff);
    void SetXFEMCrack(bool onoff);
    void SetSpringToGround(bool onoff);
    void SetTwoPointSpring(bool onoff);

    void SetScalarSymbolSize(int size);
    void SetVectorSymbolSize(int size);

    void SetFaceSymbolDensity(int density);
    void SetEdgeSymbolDensity(int density);
    void SetMeshSymbolFraction(double fraction);
    void SetShowFields(const bool onoff);

    void SetShowReferenceGeom(const bool onoff);

    // Get Assembly Options
    QString Step() const;
    omuShortcut StepSC() const { return stepSC; }
    QString OptimizationTask() const;
    omuShortcut OptimizationTaskSC() const { return optimizationSC; }

    bool ColorCoding() const { return colorCoding; }

    //View cut options
    bool ShowCut() const { return _showCut; }
    QString ActiveCutName() const { return _activeCutName; }
    QString CutCapColor() const { return _cutCapColor; }
    double CapWidth() const { return _capWidth; }

    // Set Datum Options
    void SetDatumPlaneDisplay(bool tf = true);
    void SetDatumAxisDisplay(bool tf = true);
    void SetDatumPointDisplay(bool tf = true);
    void SetDatumCsysDisplay(bool tf = true);

    // Get Datum Options
    bool DatumPlaneDisplay() const { return show_datum_planes; }
    bool DatumAxisDisplay() const { return show_datum_axes; }
    bool DatumPointDisplay() const { return show_datum_points; }
    bool DatumPointLabels() const { return show_dtm_pnt_lbls; }
    bool DatumCsysDisplay() const { return show_datum_csys; }

    int SuppressedDatums() const;

    // Highlight mode options
    sesCHighlightEnm HighlightMode() const { return _highlightMode; }
    void SetHighlightMode(sesCHighlightEnm newMode);

    // Highlighting with depth sorting
    bool GeomHighlightWithDepth() const { return _geomHighlightWithDepth; }
    bool MeshHighlightWithDepth() const { return _meshHighlightWithDepth; }
    void SetGeomHighlightWithDepth(bool tf = true);
    void SetMeshHighlightWithDepth(bool tf = true);

    // Ref point options
    void SetRefPointLabels(bool tf = true) { show_ref_pt_labels = tf; }
    void SetRefPointSymbols(bool tf = true) { show_ref_pt_symbols = tf; }

    bool RefPointLabels()const { return show_ref_pt_labels; }
    bool RefPointSymbols()const { return show_ref_pt_symbols; }

    // Set Mesh Options
    void SetMeshVisibleEdges(sesCVisibleEdgesEnm ed);
    void SetFeatureAngle(float angle);

    void SetShowNativeMesh(bool tf);
    void SetShowSeeds(bool tf);
    void SetShowMeshTechnique(bool tf);
    void SetShowNativeNodes(bool tf);
    void SetElementLabels(bool tf = true);
    void SetNodeLabels(bool tf = true);
    void SetElementNormals(bool tf = true);
    void SetShrinkElements(bool tf = true);
    void SetElementShrinkFactor(float factor);
    void SetMeshEdgesInShaded(bool tf);
    void SetPickTolerance(double tol);
    void SetShowBUGeom(bool tf = true);
    void SetShowNonBUGeom(bool tf = true);
    void SetShowSoftVertices(bool tf);
    void SetShowSoftEdges(bool tf);
	void SetNodes(bool tf = true);
	void SetSubstructureTranslucent(bool tf = true);

    double PickTolerance() const { return pickTolerance; }


    void SetDistinguishBackFace(bool flag);
    void SetFrontColor(g3dColor& color);
    void SetBackColor(g3dColor& color);
    bool DistinguishBackFace() const { return distinguishBackFace; }
    g3dColor FrontColor() const { return frontColor; }
    g3dColor BackColor() const { return backColor; }

    // Get Mesh Options
    sesCVisibleEdgesEnm  GetMeshVisibleEdges() const { return meshVisibleEdges; }
    float FeatureAngle() const { return feature_angle; }
    bool ShowNativeMesh() const { return show_native_mesh; }
    bool ShowNativeNodes() const { return show_native_nodes; }
    bool ShowSeeds() const { return show_seeds; }
    bool ShowMeshTechnique() const { return show_mesh_technique; }
    bool ElementLabels() const { return show_elem_labels; }
    bool NodeLabels() const { return show_node_labels; }
    bool ElementNormals() const { return show_elem_normals; }
    bool ShrinkElements() const { return shrink_elements; }
    float ElementShrinkFactor() const { return element_shrink_factor; }
    bool MeshEdgesInShaded() const { return meshEdgesInShaded; }
    bool ShowBUGeom() const { return showBUGeom; }
    bool ShowNonBUGeom() const { return showNonBUGeom; }
    bool ShowSoftVertices() const { return showSoftVertices; }
    bool ShowSoftEdges() const { return showSoftEdges; }
    bool ShowReferenceGeom() const { return _showReferenceGeom; }
    bool SubstructureTranslucent() const { return substructureTranslucent; }
	bool Nodes() const { return show_nodes; }

    
    // Get Highlight Options
    const g3dColor& GetHighlightColor(int level)const;
    double HighlightThickness()const { return highlightThickness[0]; }
    double HighlightThickness(int level)const;
    g3dLineStyleEnum HighlightStyle()const { return highlightStyle; }
    g3dMarkerEnum HighlightMarker() const { return highlightMarker; }
    double HighlightMarkerSize() const { return highlightMarkerSize; }
    bool HighlightTinyEdgeMarker(int level = -1) const;

    void SetHighlightPreview(bool tf) { highlightPreview = tf; }
    bool HighlightPreview()const { return highlightPreview; }

    // Get attribute display options
    const sesCAttDisplayOptions& AttDisplayOptions() const { return attDispOpt; }

    bool Loads() const { return attDispOpt.loads; }
    bool Bcs() const { return attDispOpt.bcs; }
    bool Fields() const { return attDispOpt.fields; }
    bool Interactions() const { return attDispOpt.interactions; }
    bool Constraints() const { return attDispOpt.constraints; }
    bool Connectors() const { return attDispOpt.connectors; }
    bool EngineeringFeatures() const { return attDispOpt.engineeringFeatures; }
    bool SectionAssignments() const { return attDispOpt.sectionAssignments; }
    bool AdaptiveMeshConstraints() const { return attDispOpt.adaptiveMeshConstraints; }
    bool CnxEndPts() const { return attDispOpt.cnxEndPts; }
    bool CnxAxes() const { return attDispOpt.cnxAxes; }
    bool CnxLabels() const { return attDispOpt.cnxLabels; }
    bool CnxTags() const { return attDispOpt.cnxTags; }
    
    bool Tasks() const { return attDispOpt.tasks; }
    bool GeometricRestrictions() const { return attDispOpt.geometricRestrictions; }
    bool StopConditions() const { return attDispOpt.stopConditions; }

    bool ConcentratedForce() const { return attDispOpt.concentratedForce; }
    bool Moment() const { return attDispOpt.moment; }
    bool Pressure() const { return attDispOpt.pressure; }
    bool PipePressure() const { return attDispOpt.pipePressure; }
    bool ShellEdgeLoad() const { return attDispOpt.shellEdgeLoad; }
    bool SurfaceTraction() const { return attDispOpt.surfaceTraction; }
    bool BodyForce() const { return attDispOpt.bodyForce; }
    bool LineLoad() const { return attDispOpt.lineLoad; }
    bool Gravity() const { return attDispOpt.gravity; }
    bool BoltLoad() const { return attDispOpt.boltLoad; }
    bool PEGLoad() const { return attDispOpt.pegLoad; }
    bool RotationalInertialLoad() const { return attDispOpt.rotationalInertialLoad; }
    bool CoriolisForce() const { return attDispOpt.coriolisForce; }
    bool ConnectorForce() const { return attDispOpt.connectorForce; }
    bool ConnectorMoment() const { return attDispOpt.connectorMoment; }
    bool InertiaRelief() const { return attDispOpt.inertiaRelief; }
    bool FluidRefPressure() const { return attDispOpt.fluidRefPressure; }

    bool BodyHeatFlux() const { return attDispOpt.bodyHeatFlux; }
    bool SurfaceHeatFlux() const { return attDispOpt.surfaceHeatFlux; }
    bool ConcentratedHeatFlux() const { return attDispOpt.concentratedHeatFlux; }

    bool ConcentratedPoreFluid() const { return attDispOpt.concentratedPoreFluid; }
    bool SurfacePoreFluid() const { return attDispOpt.surfacePoreFluid; }
    bool HydroFluidFlow() const { return attDispOpt.hydroFluidFlow; }

    bool ConcentratedCharge() const { return attDispOpt.concentratedCharge; }
    bool ConcentratedCurrent() const { return attDispOpt.concentratedCurrent; }
    bool SurfaceCharge() const { return attDispOpt.surfaceCharge; }
    bool SurfaceCurrent() const { return attDispOpt.surfaceCurrent; }
    bool BodyCharge() const { return attDispOpt.bodyCharge; }
    bool BodyCurrent() const { return attDispOpt.bodyCurrent; }

    bool InwardVolAccel() const { return attDispOpt.inwardVolAccel; }

    bool BodyConcentrationFlux() const { return attDispOpt.bodyConcentrationFlux; }
    bool SurfaceConcentrationFlux() const { return attDispOpt.surfaceConcentrationFlux; }
    bool ConcentratedConcentrationFlux() const { return attDispOpt.concentratedConcentrationFlux; }

    bool Displacement() const { return attDispOpt.displacement; }
    bool Velocity() const { return attDispOpt.velocity; }
    bool Acceleration() const { return attDispOpt.acceleration; }
    bool Symmetry() const { return attDispOpt.symmetry; }
    bool ConnectorDisplacement() const { return attDispOpt.connectorDisplacement; }
    bool ConnectorVelocity() const { return attDispOpt.connectorVelocity; }
    bool ConnectorAcceleration() const { return attDispOpt.connectorAcceleration; }

    bool DisplacementAdaptiveMeshConstraint() const { return attDispOpt.displacementAdaptiveMeshConstraint; }
    bool VelocityAdaptiveMeshConstraint() const { return attDispOpt.velocityAdaptiveMeshConstraint; }

    bool FluidWallCondition() const { return attDispOpt.fluidWallCondition; }
    bool FluidInletOutlet() const { return attDispOpt.fluidInletOutlet; }

    bool EulerianBC() const { return attDispOpt.eulerianBC; }
    bool EulerianMotionBC() const { return attDispOpt.eulerianMotionBC; }
    bool Temperature() const { return attDispOpt.temperature; }
    bool MassFlow() const { return attDispOpt.massFlow; }
    bool PorePressure() const { return attDispOpt.porePressure; }
    bool FluidCavityPressure() const { return attDispOpt.fluidCavityPressure; }
    bool ElectricPotential() const { return attDispOpt.electricPotential; }
    bool Concentration() const { return attDispOpt.concentration; }
    bool Submodel() const { return attDispOpt.submodel; }
    bool SubmodelStressBased() const { return attDispOpt.submodelStressBased; }

    bool AcousticPressure() const { return attDispOpt.acousticPressure; }

    bool TemperatureField() const { return attDispOpt.temperatureField; }
    bool VelocityField() const { return attDispOpt.velocityField; }
    bool GeneralField() const { return attDispOpt.generalField; }
    bool StressField() const { return attDispOpt.stressField; }
    bool HardeningField() const { return attDispOpt.hardeningField; }
    bool InitialStateField() const { return attDispOpt.initialStateField; }
    bool MaterialAsgmtField() const { return attDispOpt.materialAsgmtField; }

    bool FluidDensity() const { return attDispOpt.fluidDensity; }
    bool FluidThermalEnergy() const { return attDispOpt.fluidThermalEnergy; }
    bool FluidTurbulence() const { return attDispOpt.fluidTurbulence; }
    bool FluidVelocity() const { return attDispOpt.fluidVelocity; }

    bool SurfaceContact() const { return attDispOpt.surfaceContact; }
    bool SelfContact() const { return attDispOpt.selfContact; }
    bool ElasticFoundation() const { return attDispOpt.elasticFoundation; }
    bool IncidentWave() const { return attDispOpt.incidentWave; }
    bool CavityRadiation() const { return attDispOpt.cavityRadiation; }
    bool AcousticImpedance() const { return attDispOpt.acousticImpedance; }
    bool ActuatorSensor() const { return attDispOpt.actuatorSensor; }
    bool RadiationAmbient() const { return attDispOpt.radiationAmbient; }
    bool FilmCondition() const { return attDispOpt.filmCondition; }
    bool ConcRadiationToAmbient() const { return attDispOpt.concRadiationToAmbient; }
    bool ConcFilmCondition() const { return attDispOpt.concFilmCondition; }
    bool CyclicSymmetry() const { return attDispOpt.cyclicSymmetry; }
    bool StdXplCosimulation() const { return attDispOpt.stdXplCosimulation; }
    bool ModelChange() const { return attDispOpt.modelChange; }
    bool PressurePenetration() const { return attDispOpt.pressurePenetration; }
    bool FluidStructCosimulation() const { return attDispOpt.fluidStructCosimulation; }

    bool EmbeddedRegion() const { return attDispOpt.embeddedRegion; }
    bool ConstraintEquation() const { return attDispOpt.constraintEquation; }
    bool TieConstraint() const { return attDispOpt.tieConstraint; }
    bool RigidBodyConstraint() const { return attDispOpt.rigidBodyConstraint; }
    bool DisplayBodyConstraint() const { return attDispOpt.displayBodyConstraint; }
    bool CouplingConstraint() const { return attDispOpt.couplingConstraint; }
    bool ShellSolidCoupling() const { return attDispOpt.shellSolidCoupling; }
    bool MPCConstraint() const { return attDispOpt.mpcConstraint; }

    bool PointFastener() const { return attDispOpt.pointFastener; }
    bool DiscreteFastener() const { return attDispOpt.discreteFastener; }

    bool PointMassInertia() const { return attDispOpt.pointMassInertia; }
    bool NonstructuralMass() const { return attDispOpt.nonstructuralMass; }
    bool HeatCapacitance() const { return attDispOpt.heatCapacitance; }
    bool SeamCrack() const { return attDispOpt.seamCrack; }
    bool ContourIntegral() const { return attDispOpt.contourIntegral; }
    bool XFEMCrack() const { return attDispOpt.xfemCrack; }
    bool SpringToGround() const { return attDispOpt.springToGround; }
    bool TwoPointSpring() const { return attDispOpt.twoPointSpring; }

    float ScalarSymbolSize() const;
    float VectorSymbolSize() const;

    float FaceSymbolDensity() const;
    float EdgeSymbolDensity() const;
    double MeshSymbolFraction() const;

    int ScalarSymbolGuiSize() const { return attDispOpt.scalarSymbolSize; }
    int VectorSymbolGuiSize() const { return attDispOpt.vectorSymbolSize; }

    int FaceSymbolGuiDensity() const { return attDispOpt.faceSymbolDensity; }
    int EdgeSymbolGuiDensity() const { return attDispOpt.edgeSymbolDensity; }
    double MeshSymbolGuiFraction() const { return attDispOpt.meshSymbolFraction; }
    bool ShowFields() const { return attDispOpt.showFields; }

    // Timestamp
    void UpdateTimeStamp();
    double GetTimeStamp() const { return _timestamp; }

    void UpdateAttributesTimestamp();
    double GetAttributesTimestamp() const
    {
        return _attributesTimestamp;
    }

    void UpdateVisibleInstancesTimeStamp();
    double GetVisibleInstancesTimeStamp()const
    {
        return _visibleInstancesTimeStamp;
    }

    bool InteractionsChanged(const sesCDisplayOptions&) const;
    bool ConstraintsChanged(const sesCDisplayOptions&) const;
    bool ConnectorsChanged(const sesCDisplayOptions&) const;
    bool LoadsChanged(const sesCDisplayOptions&) const;
    bool BCsChanged(const sesCDisplayOptions&) const;
    bool FieldsChanged(const sesCDisplayOptions&) const;
    bool EngineeringFeaturesChanged(const sesCDisplayOptions&) const;
    bool SectionAssignmentsChanged(const sesCDisplayOptions&) const;
    bool AdaptiveMeshConstraintsChanged(const sesCDisplayOptions&) const;

    // Messaging/database interface
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;

private:

    // General Options.
    sesCRenderStyleEnm renderStyle; // 8, 2
    bool geomHiddenEdges; // 12
    bool geomEdgesInShaded; // 13
    bool geomSilhouetteEdges; // 14

    bool renderBeamProfiles; // 15
    float beamScaleFactor; // 16, 4

    bool renderBeamOrientation;

    bool renderShellThickness; // 20, 20
    float shellScaleFactor; // 24, 6

    // Assembly Options.
    QString step; // 32, 4; 40, 5
    omuShortcut stepSC; // 48
    QString optimizationTask; // 72, 9; 80, 10
    omuShortcut optimizationSC; // 88

    bool colorCoding; // 112

    // Datum options
    bool show_datum_planes; // 113
    bool show_datum_axes; // 114
    bool show_datum_points; // 115
    bool show_dtm_pnt_lbls; // 116
    bool show_datum_csys; // 117

    // Ref point options
    bool show_ref_pt_symbols; // 118
    bool show_ref_pt_labels; // 119

    // Mesh Display
    bool show_native_mesh; // 120
    bool show_native_nodes; // 121
    bool show_seeds; // 122
    bool show_mesh_technique; // 123
    float feature_angle; // 124, 31
    sesCVisibleEdgesEnm meshVisibleEdges; // 128, 32
    bool meshEdgesInShaded; // 132
    bool show_elem_labels; // 133
    bool show_node_labels; // 134
    bool show_elem_normals; // 135
    bool shrink_elements; // 136
    float element_shrink_factor; // 140, 35
    bool showBUGeom; // 144
    bool showNonBUGeom; // 145
    bool showSoftVertices; // 146
    bool showSoftEdges; // 147
	bool show_nodes;

    // the following is used to display faces using different colors
    // for the front and for the back
    bool distinguishBackFace; // 148
    g3dColor frontColor; // 152, 38; 156, 39; 160, 40; 164, 41
    g3dColor backColor; // 168, 42; 172, 43; 176, 44; 180, 45

    // Color options
    g3dColor highlightColors[sesCMAX_HIGHLIGHT_LEVEL]; // 184, 46
    double highlightThickness[sesCMAX_HIGHLIGHT_LEVEL]; // 344, 43
    g3dLineStyleEnum highlightStyle; // 424, 106
    g3dMarkerEnum highlightMarker; // 428, 107
    double highlightMarkerSize; // 432, 54

    // Draw marker when edge to highlight is very small in viewport
    bool tinyEdgeHLMarker[sesCMAX_HIGHLIGHT_LEVEL]; // 440

    // show preview in highlight color
    bool highlightPreview; // 450

    clsxpListString invisibleInstances; // 456
    clsxpListString visibleInstances; // 496

    // Attribute display options
    sesCAttDisplayOptions attDispOpt; // 536

    double _timestamp; // 736, 92
    double _attributesTimestamp; // 744, 93
    double _visibleInstancesTimeStamp; // 752, 94
    double pickTolerance; // 760, 95

    sesCHighlightEnm _highlightMode; // 768, 192
    // Option to highlight with depth sorting
    // If set to true, highlights hidden behind
    // other entities will not be seen
    bool _geomHighlightWithDepth; // 772
    bool _meshHighlightWithDepth; // 773

    bool _showReferenceGeom; // 774
    bool _referenceGeomTranslucent; // 775
    bool substructureTranslucent; // 776
    // View cut options
    bool _showCut; // 777
    QString _activeCutName; // 784, 98; 792, 99
    QString _cutCapColor; // 800, 100, 808, 101 
    double _capWidth; // 816, 102

public:

    // Messaging/Database interface
    sesCDisplayOptions(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef sesCDisplayOptions_h