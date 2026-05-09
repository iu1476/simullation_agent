/* -*- mode: c++ -*- */
#ifndef odbOdb_h
#define odbOdb_h

// Begin local includes
/* todo
#include <odbUserData.h>
#include <odbCustomData.h>
#include <odbJobData.h>
*/
#include <odbApiExtension.h>
#include <odbTypes.h>

#include <ddbStateVariableEnums.h>

// Forward declarations
class QString;
class odbFrame;
class odbPart;
class odbStep;
class odbSectionCategory;
class odbDiagnosticData;
class odiKModel;
class ddbDdb;
COWCOW_DECL(ddbDdb);

class odbPartRepository;
COWCOW_DECL(odbPartRepository);

class odbSectionCategoryRepository;
COWCOW_DECL(odbSectionCategoryRepository);

class odbStepRepository;
COWCOW_DECL(odbStepRepository);
class odbAssembly;
COWCOW_DECL(odbAssembly);

class odbMaterialRepository;
COWCOW_DECL(odbMaterialRepository);

class odbSectionRepository;
COWCOW_DECL(odbSectionRepository);

class odbBCRepository;
COWCOW_DECL(odbBCRepository);

class odbIPRepository;
COWCOW_DECL(odbIPRepository);

class odbContactControlsRepository;
COWCOW_DECL(odbContactControlsRepository);

class odbInteractionRepository;
COWCOW_DECL(odbInteractionRepository);

class odbPredefinedFieldRepository;
COWCOW_DECL(odbPredefinedFieldRepository);

class odbLoadRepository;
COWCOW_DECL(odbLoadRepository);

class odbConstraintRepository;
COWCOW_DECL(odbConstraintRepository);

class odbFieldOutputRequestRepository;
class odbHistoryOutputRequestRepository;
COWCOW_DECL(odbHistoryOutputRequestRepository);
COWCOW_DECL(odbFieldOutputRequestRepository);

class odbSectorDefinition;

class odbOdb
{
public:
    // member access
    QString name() const;
    QString analysisTitle() const;
    QString description() const;
    QString globalJob() const;
    QString shellGlobalModelToSolid() const;
    // member mutator
    void setAnalysisTitle(const QString& title);
    void setDescription(const QString& desc);
    void setGlobalJob(const QString& globalJob);
    void setTopLevelSolverInput(const QString& fileHeader);
    QString topLevelSolverInput() const;
    void setShellGlobalModelToSolid(bool shellToSolid);
    void setCyclicSymmetry(const odbSequenceFloat& ptA,
        const odbSequenceFloat& ptB,
        int numSectors,
        const odbSequenceString& tieConstraintNames);
    QString path() const;
    /*
    odbJobData jobData() const;
    odbDiagnosticData diagnosticData() const;
    odbStepRepository& steps();
    */
    odbStepRepository& steps();
    const odbStepRepository& steps() const;
    odbPartRepository& parts();
    odbSectionCategoryRepository& sectionCategories();
    const odbSectionCategoryRepository& sectionCategories() const;

    /*
    odbBCRepository& boundaryConditions();
    odbIPRepository& interactionProperties();
    odbContactControlsRepository& contactControls();
    odbInteractionRepository& interactions();
    odbPredefinedFieldRepository& predefinedFields();
    odbLoadRepository& loads();
    odbConstraintRepository& constraints();
    odbFieldOutputRequestRepository& fieldOutputRequests();
    odbHistoryOutputRequestRepository& historyOutputRequests();
    */
    // methods
    void save(QString path = "");

    void export2Vtk(QString path = "");
    /*
    odbFrame getFrame(double frameValue,
        odbEnum::odbMatchEnum = odbEnum::CLOSEST);
    */
    // part
    odbPart& Part(const QString& name,
        odbEnum::odbDimensionEnum space,
        odbEnum::odbPartTypeEnum type);


    // step
    odbStep& Step(const QString& name,
        const QString& description,
        odbEnum::odbDomainEnum domain,
        double timePeriod = 0.0,
        const QString& previousStepName = "",
        const QString& procedure = "",
        double totalTime = -1.0);


    // sectionCategory
    odbSectionCategory& SectionCategory(
        const QString& name,
        const QString& description
    );

    // rootAssembly
    odbAssembly& rootAssembly();
    // isReadOnly
    void setReadOnly(bool iRO) { m_readOnly = iRO; }
    bool isReadOnly() const { return m_readOnly; }

    void setReadInternalSets(bool is) { m_readInternalSets = is; }
    bool readInternalSets() const { return m_readInternalSets; }
    /*
    // userData
    odbUserData& userData();
    odbCustomData& customData();
    */

    bool update();
    /*
    bool hasSectorDefinition() const;
    const odbSectorDefinition sectorDefinition() const;
    */
    // solverInput snippet
    void setSolverInput(const QString& solverInput);
    QString solverInput() const;

    void close();


private:
    ddbDdbCOW m_ddb; // 0
    QString m_name; // 16
    QString m_description; // 32
    QString m_analysisTitle; // 48
    QString m_path; // 64
    bool m_onlyHasUserDefinedData; // 80

    // COWs are used to only to prevent excessive compiles
    // Do not use ContainerCOW.Get() in implementation,
    // use the respective containers() method instead


    odbStepRepositoryCOW m_stepContainer; // 88

    odbPartRepositoryCOW m_partContainer; // 104
    odbSectionCategoryRepositoryCOW m_sectCatCon; // 120
    odbAssemblyCOW m_rootAssembly; // 136, 17; 144, 18
    /* todo
    odbBCRepositoryCOW m_bcContainer;
    odbIPRepositoryCOW m_ipContainer;
    odbContactControlsRepositoryCOW m_ccContainer;
    odbInteractionRepositoryCOW m_interactionContainer;
    odbPredefinedFieldRepositoryCOW m_predefinedFieldContainer;
    odbLoadRepositoryCOW m_loadContainer;
    odbConstraintRepositoryCOW m_constraintContainer;
    odbFieldOutputRequestRepositoryCOW m_fieldOutputRequestContainer;
    odbHistoryOutputRequestRepositoryCOW m_historyOutputRequestContainer;

    odbUserData                  m_userData; // 296
    odbCustomData                m_customData; // 608
    */
    bool m_readOnly; // 624
    bool m_isScratch; // 625
    odbAssemblyCOW m_scratchAssembly; // 632
    bool isRead; // 648
    /*todo
    odbApiExtensionRepositoryCOW m_extensionContainer;
    */
    bool m_readInternalSets; // 672

    QString m_globalJob; // 680, 85; 688, 86
    bool m_shellGlobalModelToSolid; // 696


public:   // undocumented and unsupported
    odbOdb();
    odbOdb(const QString name,
        const QString analysisTitle,
        const QString descrip,
        const QString path,
        ddbDdb& ddb,
        bool readOnly,
        bool createUserData = true,
        bool readInternalSets = false);

    void Read();
    void ReadStepCon();
    void ReadStep(const QString& stepName,
        const QString& previousStepName);
    void ReadParts();
    void ReadSectionCategories();
    void ReadRootAssy();
    void ReadUserData();
    void setOnlyHasUserDefinedData(bool);
    bool onlyHasUserDefinedData() const { return m_onlyHasUserDefinedData; }
    void setScratch(bool isS, const odbAssembly& rootAss);
    bool isScratch() const { return m_isScratch; }
    const odbAssembly& ScratchAssembly() const { return m_scratchAssembly.ConstGet(); }
    bool isClosed() const;


    ddbDdb ddb() const;
    ddbProcedureTypeEnm procedureTypeToEnum(const QString& procedure) const;
    const odiKModel& model() const;

    const odbAssembly& constRootAssembly() const;
    /*todo
    void extendApi(odbApiTypeEnm type, odbApiExtension& extension);
    odbApiExtension getApiExtension(odbApiTypeEnm type) const;
    void removeExtension(odbApiTypeEnm type);
    */
    void release() const;
};

#endif // odbOdb_h
