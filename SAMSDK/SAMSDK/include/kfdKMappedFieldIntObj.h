/*   -*- mode: c++ -*-   */
#ifndef kfdKMappedFieldIntObj_h
#define kfdKMappedFieldIntObj_h

// Includes

// Begin local includes

#include <kfdCMappedField.h>
#include <kfdKFieldShortcut.h>
#include <kfdKFieldIntObj.h>
#include <basShortcut.h>

// Forward declarations
class omuArguments;
class basMdb;


basMEMBER_SHORTCUT_DECL_ADD(kfdCAnalyticalField, kfdCOdbMeshRegionData, 1, kfdKOdbMeshRegionDataInMappedFieldShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kfdCAnalyticalField, kfdCCGNSMeshRegionData, 1, kfdKCGNSMeshRegionDataInMappedFieldShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kfdCAnalyticalField, kfdCH5MeshRegionData, 1, kfdKH5MeshRegionDataInMappedFieldShortcut);


class kfdKMappedFieldIntObj: public kfdKFieldIntObj
{
public:
    kfdKMappedFieldIntObj();

	kfdKMappedFieldIntObj(const kfdKAnalyticalFieldShortcut&);

    ~kfdKMappedFieldIntObj();



    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;


    // Method functions
    omuPrimitive* SetValues(omuArguments&);



    // Member functions
    omuPrimitive* GetCsys() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetCsysPartName() const;
	omuPrimitive* GetBoundarySearchTol();
	omuPrimitive* GetCoordinateScalingFactors();
	omuPrimitive* GetDefaultMappedValue();
	omuPrimitive* GetFieldDataType();
	omuPrimitive* GetGridPointData();
	omuPrimitive* GetGridPointDataInternal();
	omuPrimitive* GetGridPointPlane();
	omuPrimitive* GetMappedFieldData();
	omuPrimitive* GetMappingAlgorithm();
	omuPrimitive* GetNegativeNormalSearchTol();
	omuPrimitive* GetNeighborhoodSearchTol();
	omuPrimitive* GetOdbMeshRegionData();
	omuPrimitive* GetCGNSMeshRegionData();
	omuPrimitive* GetH5MeshRegionData();
	omuPrimitive* GetPartLevelData();
	omuPrimitive* GetPointDataFormat();
	omuPrimitive* GetPositiveNormalSearchTol();
	omuPrimitive* GetRegionType();
	omuPrimitive* GetScaleCoordinates();
	omuPrimitive* GetSearchTolType();
	omuPrimitive* GetXYZPointData();
	omuPrimitive* GetXYZPointDataInternal();
	omuPrimitive* OdbMeshRegionData(omuArguments &);

#ifdef _WIN32
	omuPrimitive* CGNSMeshRegionData(omuArguments&);
	omuPrimitive* H5MeshRegionData(omuArguments&);
	cow2DArray<double > loadCGNS(QString CGNSFileName);
#endif

	omuPrimitive* RemoveGridPointData(omuArguments &);
	omuPrimitive* AddGridPointData(omuArguments &);

    // Helper Functions
	void CheckField(kfdCField const &, QString const &);

    virtual void ReadParameters(kfdCField &field, omuArguments &args, const bool inEditMode=false);

	const kfdKAnalyticalFieldShortcut& Shortcut() const { return shortcut; }
	const omuShortcut &BaseShortcut() const { return shortcut; }
	static const char* TypeName() { return kfdCMappedField::constructorCmd(); }
	QStringList kfdKMappedFieldIntObj::getAllFiles(QString path, QString Prefilename);


	// create point field
	void CreatePointField(cow2DArray<double > pointField);
protected:
	kfdKAnalyticalFieldShortcut shortcut;
};


#endif
