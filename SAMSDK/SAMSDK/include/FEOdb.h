#ifndef _FE_ODB_H_
#define _FE_ODB_H_

#include <FEOdbAssembly.h>
#include <FEOdbPart.h>
#include <FEOdbStep.h>
#include <FESectionCategory.h>
#include <FEOdbNode.h>

#include <vector>
#include <map>



/** Assembly*/
class FEOdbAssembly;

/** Part*/
class FEOdbPart;

/** Property*/
class FEMaterial;
class FESection;
class FEProfile;

/** Step*/
class FEOdbStep;
class FESectionCategory;
class IFEOdbDrawable;

enum feodb_DimensionEnum {
    THREE_D,
    TWO_D_PLANAR,
    AXISYMMETRIC,
    UNKNOWN_DIMENSION
};
enum feodb_PartTypeEnum {
    DEFORMABLE_BODY,
    DISCRETE_RIGID_SURFACE,
    ANALYTIC_RIGID_SURFACE
};
enum feodb_DomainEnum {
    TIME,
    FREQUENCY,
    MODAL,
    ARC_LENGTH
};

enum feodb_BoxEnm
{
    OFF,
    ON
};

enum feodb_ResultPositionEnum {
    UNDEFINED_POSITION,
    NODAL,
    ELEMENT_NODAL,
    INTEGRATION_POINT,
    CENTROID,
    ELEMENT_FACE,
    ELEMENT_FACE_INTEGRATION_POINT,
    SURFACE_INTEGRATION_POINT,
    WHOLE_ELEMENT,
    WHOLE_REGION,
    WHOLE_PART_INSTANCE,
    WHOLE_MODEL,
    GENERAL_PARTICLE,
    SURFACE_FACET,
    SURFACE_NODAL,
    NUM_OUTPUT_POSITION
};

enum feodb_DataTypeEnum {
    FE_BOOLEAN,
    INTEGER,
    SCALAR,
    VECTOR,
    MATRIX,
    TENSOR_3D_FULL,
    TENSOR_3D_PLANAR,
    TENSOR_3D_SURFACE,
    TENSOR_2D_PLANAR,
    TENSOR_2D_SURFACE,
    QUATERNION_3D,
    QUATERNION_2D,
    UNDEFINED_DATATYPE
};

enum feodb_InvariantEnum {
    UNDEFINED_INVARIANT,
    MAX_PRINCIPAL,
    MID_PRINCIPAL,
    MIN_PRINCIPAL,
    MISES,
    TRESCA,
    PRESS,
    INV3,
    MAGNITUDE,
    MAX_INPLANE_PRINCIPAL,
    MIN_INPLANE_PRINCIPAL,
    OUTOFPLANE_PRINCIPAL,
    SPL
};

enum feodb_ExtrapolationEnum {
    SHAPE_FN,
    AVERAGE,
    CENTER,
    MIN,
    MAX
};

enum connectorSection_assembledType { NONE=1, BEAM, BUSHING, CVJOINT, CYLINDRICAL, HINGE, PLANAR, RETRACTOR, SLIPRING, TRANSLATOR, UJOINT, WELD };
enum beamSection_integration { BEFORE_ANALYSIS=1, DURING_ANALYSIS };

class FEDdb;

class FEOdb
{
public:
    FEOdb(std::string name, std::string path="", std::string analysisTitle="");
    virtual ~FEOdb();
    FEOdbAssembly*  rootAssembly;
    std::map<std::string, FEOdbPart*>   parts;
    std::map<std::string, FEOdbStep*>   steps;
    std::map<std::string, FESectionCategory*>   sectionCategories;
    IFEOdbDrawable *pOdbDrawer;
public:
    /** Properties*/
    std::string analysisTitle;
    std::string name;
    std::string path;
public:
    FEOdbPart* Part(std::string name, int embeddedSpace, int type);
    FEOdbStep* Step(std::string name, std::string description, int domain, double timePeriod=0.0);
    FESectionCategory* SectionCategory(std::string name, std::string description);
    //bool showPlot();
    void save() {};
    void close() {};
    void RectangularProfile(std::string name, int a, int b) {};
    void TProfile(std::string name, double b, double h, double l, double tf, double tw) {};
    void Material(std::string name) {};
    std::string ConnectorSection(std::string name, int assembledType) { return name; };
    std::string TrussSection(std::string name, std::string material) { return name; };
    std::string BeamSection(std::string name, int integration, std::string profile, std::string material) { return name; };
    std::string HomogeneousShellSection(std::string name, std::string material, double thickness) { return name; };
    std::string HomogeneousSolidSection(std::string name, std::string material, double thickness) { return name; };

	std::string createHistoryRegion(std::string stepName, std::string fieldName, std::string componentName, int refinement, int type, std::string idString, float coordx, float coordy, float coordz, std::string instanceName, int complexType);
	std::vector<std::vector<double>> getHistoryOutputData(std::string stepName, std::string historyRegionName, std::string historyOutputName);

	void exportMaxStressAndDisplacement(std::string stepName,int frameNo);
	float getMaxFieldCompData(std::string stepName, int frameNo, std::string fieldName, std::string refineLabel);
    std::vector<std::vector<double>> getFieldOutputData(std::string stepName, std::string fieldName, std::string componentName, int refinement, std::string idString, std::string instanceName, int complexType);

public:
    // ddb
    FEDdb* ddb() const;
private:
    FEDdb* _ddb;
};

class HistoryPoint
{
public:
    HistoryPoint(FEOdbAssembly* assembly = nullptr, FEOdbNode* node = nullptr) {};
};
#endif