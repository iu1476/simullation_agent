/* -*- mode: c++ -*- */
#ifndef odpCBasicOptionsCTX_h
#define odpCBasicOptionsCTX_h

//
// SECTION: System includes
//
#include <math.h>

//
// Begin Local Includes
//
#include <odpCEnums.h>
#include <odpCUtils.h>

#include <QString>
#include <cowListInt.h>

#include <odpCResultOptionsCTX.h>
#include <odpCMirrorOptionsCTX.h>

//
// SECTION: Constants
//
#define odpC_HAS_AXI 0x01
#define odpC_HAS_AXI_TWIST 0x02
#define odpC_HAS_CAXA 0x04
#define odpC_HAS_ARS 0x08
#define odpC_HAS_SECTOR 0x10

//
// SECTION: Class definition
//

class odpCSweepExtrudeBasicCTX
{
public:
	odpCSweepExtrudeBasicCTX();
	odpCSweepExtrudeBasicCTX(const odpCSweepExtrudeBasicCTX&);

	odpCSweepExtrudeBasicCTX& operator=(const odpCSweepExtrudeBasicCTX&);
	bool operator==(const odpCSweepExtrudeBasicCTX&) const;
	bool operator!=(const odpCSweepExtrudeBasicCTX& rhs) const;

	int SweepModelType() const { return sweepModelType; }
	bool ModelCanExtrude() const { return modelCanExtrude; }

	int NumSectors() const { return numSectors; }
	float SectorAngle() const { return sectorAngle; }

	void SetSweepModelType(int val) { sweepModelType = val; }
	void SetModelCanExtrude(bool val) { modelCanExtrude = val; }

	void SetNumSectors(int val) { numSectors = val; }
	void SetSectorAngle(float val) { sectorAngle = val; }

	bool UseArs() const;

private:
	int sweepModelType; // 0
	bool modelCanExtrude; // 4

	int numSectors; // 8, 2
	float sectorAngle; // 12, 3
};

class odpCSweepExtrudeOptsCTX
{
public:
	bool sweepElementUse; // 0
	int sweepNumSegment; // 4, 1
	float sweepStartAngle; // 8, 2
	float sweepEndAngle; // 12, 3

	bool extrudeElementUse; // 16
	float extrudeDepth; // 20, 5
	float extrudeFraction; // 24, 6

	odpCSweepExtrudeOptsCTX(bool ars)
		: sweepElementUse(ars ? true : false),
		sweepNumSegment(ars ? 20 : 10),
		sweepStartAngle(0.0),
		sweepEndAngle(ars ? 360.0 : 180.0),
		extrudeElementUse(ars ? true : false),
		extrudeDepth(1.0),
#if defined (SUPPORT_EXTRUDE_FRACTION)
		extrudeFraction(0.5)
#else
		extrudeFraction(0.0)
#endif
	{}

	odpCSweepExtrudeOptsCTX(const odpCSweepExtrudeOptsCTX& cp)
		: sweepElementUse(cp.sweepElementUse),
		sweepNumSegment(cp.sweepNumSegment),
		sweepStartAngle(cp.sweepStartAngle),
		sweepEndAngle(cp.sweepEndAngle),
		extrudeElementUse(cp.extrudeElementUse),
		extrudeDepth(cp.extrudeDepth),
		extrudeFraction(cp.extrudeFraction)
	{}

	odpCSweepExtrudeOptsCTX& operator=(const odpCSweepExtrudeOptsCTX&);
	bool operator==(const odpCSweepExtrudeOptsCTX&) const;
	bool operator!=(const odpCSweepExtrudeOptsCTX& rhs) const
	{
		return !(*this == rhs);
	}

	float SweepAngle() const;

private:

};

class odpCBasicOptionsCTX
{
public:
	odpCBasicOptionsCTX();
	odpCBasicOptionsCTX(const odpCBasicOptionsCTX& context);
	~odpCBasicOptionsCTX();

	odpCBasicOptionsCTX& operator=(const odpCBasicOptionsCTX& context);
	bool operator==(const odpCBasicOptionsCTX&) const;
	bool operator!=(const odpCBasicOptionsCTX&) const;

	// These two methods are used to track whether the object has been used
	// to create a plot.
	void setAccessed() { accessed = true; }
	bool getAccessed() const { return accessed; }

	// Get methods
	odpCShpRefinementLevelEnm RefinementLevel() const { return refinementLevel; }
	float FeatureAngle() const { return featureAngleInDegrees; }
	QString NoResultsColor() const { return noResultsColor; }
	bool UseTranslSort() const { return useTranslSort; }

	bool BcSymbolUse() const { return bcSymbolUse; }
	bool CouplingSymbolUse() const { return couplingSymbolUse; }
	bool ConnectorSymbolUse() const { return connectorSymbolUse; }
	bool HighlightConnectorPts() const { return highlightConnectorPts; }
	bool ShowConnectorAxes() const { return showConnectorAxes; }
	bool ShowConnectorType() const { return showConnectorType; }
	bool CoordSystemSymbolUse() const { return coordSystemSymbolUse; }
	bool ScratchCoordSystemSymbolUse() const { return scratchCoordSystemSymbolUse; }

	bool ShowPointElems() const { return showPointElems; }
	bool ShowRefPoints() const { return showRefPoints; }
	bool ShowMassElems() const { return showMassElems; }
	bool ShowSpringElems() const { return showSpringElems; }
	bool ShowSpotWelds() const { return showSpotWelds; }
	bool ShowParticles() const { return showParticles; }

	bool AccountForExcludedElems() const { return accountForExcludedElems; }

	bool RenderBeamProfiles() const { return renderBeamProfiles; }
	float BeamScaleFactor() const { return beamScaleFactor; }
	bool RenderShellThickness() const { return renderShellThickness; }
	float ShellScaleFactor() const { return shellScaleFactor; }

	bool BcMagnitudeUse() const { return bcMagnitudeUse; }
	bool BcScalingUse() const { return bcScalingUse; }
	float BcMaxSymbolSF() const { return bcMaxSymbolSF; }

	const odpCSweepExtrudeBasicCTX& SweepExtBasicOpts() const { return sweepExtBasicOpts; }

	bool ElemSweepUse() const { return sweepExtElemOpts.sweepElementUse; }
	float ElemSweepAngle() const;
	float ElemSweepStartAngle() const { return sweepExtElemOpts.sweepStartAngle; }
	float ElemSweepEndAngle() const { return sweepExtElemOpts.sweepEndAngle; }
	int ElemSweepNumSegment() const { return sweepExtElemOpts.sweepNumSegment; }

	bool ElemExtrudeUse() const { return sweepExtElemOpts.extrudeElementUse; }
	float ElemExtrudeDepth() const { return sweepExtElemOpts.extrudeDepth; }
	float ElemExtrudeFraction() const { return sweepExtElemOpts.extrudeFraction; }

	bool ArsSweepUse() const { return sweepExtArsOpts.sweepElementUse; }
	float ArsSweepAngle() const;
	float ArsSweepStartAngle() const { return sweepExtArsOpts.sweepStartAngle; }
	float ArsSweepEndAngle() const { return sweepExtArsOpts.sweepEndAngle; }
	int ArsSweepNumSegment() const { return sweepExtArsOpts.sweepNumSegment; }

	bool ArsExtrudeUse() const { return sweepExtArsOpts.extrudeElementUse; }
	float ArsExtrudeDepth() const { return sweepExtArsOpts.extrudeDepth; }
	bool ArsExtrudeAutoDepth() const { return autoDepth; }
	float ArsAutomaticExtrudeDepth() const { return automaticExtrudeDepth; }
	float ArsExtrudeFraction() const { return sweepExtArsOpts.extrudeFraction; }

	bool SectorSweepElementUse() const { return sectorSweepElementUse; }
	odpCSectorSelectionTypeEnm SectorSelectionType() const { return sectorSelectionType; }

	float SectorSweepStartAngle() const { return sectorSweepStartAngle; }
	float SectorSweepEndAngle() const { return sectorSweepEndAngle; }
	const cowListInt& ActiveSectors() const;

	bool CameraMovesWithCsys() const { return cameraMovesWithCsys; }
	const QString& CameraCsysName() const { return cameraCsysName; }
	bool CameraFollowsRotation() const { return cameraFollowsRotation; }
	bool CullSolidBackFaces() const { return cullSolidBackFaces; }
	float OtherSymbolSize() const { return otherSymbolSize; }

	const odpCResultOptionsCTX& ConstResultOptionsCTX() const { return m_resultOptionsCTX; }
	const odpCMirrorOptionsCTX& ConstMirrorOptionsCTX() const { return m_mirrorOptionsCTX; }
	odpCResultOptionsCTX& ResultOptionsCTX() { return m_resultOptionsCTX; }

	// Set methods
	// 
	// methods that modify the object plotted on the screen must 
	// update the modifyCount used in generating display lists
	//
	void SetRefinementLevel(odpCShpRefinementLevelEnm value);
	void SetFeatureAngle(float value);
	void SetNoResultsColor(QString value);
	void SetUseTranslSort(bool value);

	void SetBcSymbolUse(bool);
	void SetCouplingSymbolUse(bool);
	void SetConnectorSymbolUse(bool);
	void SetHighlightConnectorPts(bool);
	void SetShowConnectorAxes(bool);
	void SetShowConnectorType(bool);
	void SetCoordSystemSymbolUse(bool);
	void SetScratchCoordSystemSymbolUse(bool);
	void SetBcMagnitudeUse(bool);
	void SetBcScalingUse(bool);
	void SetBcMaxSymbolSF(float);

	void SetShowPointElems(bool);
	void SetShowRefPoints(bool);
	void SetShowMassElems(bool);
	void SetShowSpringElems(bool);
	void SetShowSpotWelds(bool);
	void SetShowParticles(bool);

	void SetAccountForExcludedElems(bool);

	void SetRenderBeamProfiles(bool);
	void SetBeamScaleFactor(float);
	void SetRenderShellThickness(bool);
	void SetShellScaleFactor(float);

	void SetSweepExtBasicOpts(const odpCSweepExtrudeBasicCTX&);

	void SetElemSweepUse(bool value);
	void SetElemSweepNumSegment(int value);
	void SetElemSweepStartAngle(float value);
	void SetElemSweepEndAngle(float value);

	void SetElemExtrudeUse(bool value);
	void SetElemExtrudeDepth(float value);
	void SetElemExtrudeFraction(float value);

	void SetArsSweepUse(bool value);
	void SetArsSweepNumSegment(int value);
	void SetArsSweepStartAngle(float value);
	void SetArsSweepEndAngle(float value);

	void SetArsExtrudeUse(bool value);
	void SetArsExtrudeDepth(float value);
	void SetArsExtrudeAutoDepth(bool value);
	void SetArsAutomaticExtrudeDepth(float value);
	void SetArsExtrudeFraction(float value);

	void SetSectorSweepElementUse(bool value);
	void SetSectorSelectionType(odpCSectorSelectionTypeEnm value);

	void SetSectorSweepStartAngle(float value);
	void SetSectorSweepEndAngle(float value);
	void SetActiveSectors(const cowListInt& value);

	void ComputeTmpActiveSectors();

	void SetCameraMovesWithCsys(bool);
	void SetCameraCsysName(const QString&);
	void SetCameraFollowsRotation(bool);
	void SetCullSolidBackFaces(bool);
	void SetOtherSymbolSize(float);

	void SetResultOptionsCTX(const odpCResultOptionsCTX& value);
	void SetMirrorOptionsCTX(const odpCMirrorOptionsCTX& value);

	void ResetSectorAttrs();
	void SetSectorAttrs(const odpCBasicOptionsCTX& ctx);
	void SetSweepExtAttrs(const odpCBasicOptionsCTX& ctx);

	// Method to obtain current count of display group.
	// This is required for generating display lists
	uint ModifyCount() const { return modifyCount; }

private:
	odpCShpRefinementLevelEnm refinementLevel; // 0
	float featureAngleInDegrees; // 4, 1
	QString noResultsColor; // 8, 1; 16, 2
	bool useTranslSort; // 24

	bool bcSymbolUse;		// 25 flag for displaying BC symbols
	bool couplingSymbolUse;	// 26 flag for displaying coupling symbols
	bool connectorSymbolUse; // 27 flag for displaying connector symbols
	bool highlightConnectorPts; // 28 flag for displaying connector wireframe spheres
	bool showConnectorAxes; // 29 flag for displaying connector orientations
	bool showConnectorType; // 30 flag for displaying connector type text
	bool coordSystemSymbolUse;	// 31 flag for displaying coordSystem
	bool scratchCoordSystemSymbolUse; // 32

	// Point element toggles
	bool showPointElems; // 33
	bool showRefPoints; // 34
	bool showMassElems; // 35
	bool showSpringElems; // 36
	bool showSpotWelds; // 37
	bool showParticles; // 38
	bool showPc3d; // 39

	bool accountForExcludedElems; // 40

	// beam rendering
	bool renderBeamProfiles; // 41
	float beamScaleFactor; // 44, 11

	// shell thickness rendering
	bool renderShellThickness; // 48
	float shellScaleFactor; // 52, 13

	// The following three members are part of a future development
	// Although they have been declared, they are hidden from the user.
	// The user has no control over the values of these members
	bool bcMagnitudeUse;	// 56 flag for displaying BC magnitudes
	bool bcScalingUse;		// 57 flag for scaling symbols based on magnitudes
	float bcMaxSymbolSF;	// 60, 15 maximum scaling factor for BC symbols

	// Sweep/Sector selection data
	odpCSweepExtrudeBasicCTX sweepExtBasicOpts; // 64
	odpCSweepExtrudeOptsCTX sweepExtElemOpts; // 80
	odpCSweepExtrudeOptsCTX sweepExtArsOpts; // 108
	bool autoDepth; // 136
	float automaticExtrudeDepth; // 140, 35

	bool sectorSweepElementUse; // 144
	odpCSectorSelectionTypeEnm sectorSelectionType; // 148, 37
	float sectorSweepStartAngle; // 152, 38
	float sectorSweepEndAngle; // 156, 39
	cowListInt activeSectors; // 160, 40
	cowListInt tmpActiveSectors; // 192, 48

	bool cameraMovesWithCsys; // 224
	QString cameraCsysName; // 232, 29; 240, 30
	bool cameraFollowsRotation; // 248
	bool cullSolidBackFaces; // 249
	float otherSymbolSize; // 252, 63
	float symbolSize; // 256, 64 todo, check name
	bool accessed; // 260

	odpCResultOptionsCTX m_resultOptionsCTX; // 264
	odpCMirrorOptionsCTX m_mirrorOptionsCTX; // 376

	// count required for display lists
	uint modifyCount; // 480, 120

	// method for updating the modifyCount
	void UpdateModifyCount();
};

#endif /* odpCBasicOptionsCTX_h */