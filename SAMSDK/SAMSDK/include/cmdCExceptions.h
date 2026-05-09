#ifndef cmdCExceptions_h
#define cmdCExceptions_h

// Begin local includes

#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//////// class cmdC_ImportException ////////

enum cmdCImportErrorNoEnm
{
    cmdC_IMPORT_PART_FAILED_DUE_ODB_UPGRADE_FAILURE,
    cmdC_IMPORT_PART_USING_ODB_MORE_RECENT_VERSION,
    cmdC_IMPORT_MODEL_FAILED_DUE_ODB_UPGRADE_FAILURE,
    cmdC_IMPORT_MODEL_USING_ODB_MORE_RECENT_VERSION
};


class cmdCImportException : public nexCommandException
{
private:
    cmdCImportErrorNoEnm  m_ImportErrorNo;
    QString             m_FileName;
    QString             m_ErrMsg;

public:

    cmdCImportException(const QString& filename, cmdCImportErrorNoEnm error, const QString& errMsg)
        : nexCommandException(), m_FileName(filename), m_ImportErrorNo(error), m_ErrMsg(errMsg)
    {

    }

    cmdCImportException(const QString& filename, cmdCImportErrorNoEnm error)
        : nexCommandException(), m_FileName(filename), m_ImportErrorNo(error)
    {

    }

    virtual ~cmdCImportException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         FileName() const { return m_FileName; }
    cmdCImportErrorNoEnm DdbErrorNo() const { return m_ImportErrorNo; }
    QString         ErrMsg() const { return m_ErrMsg; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCImportException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

//////// class cmdCPrintException ////////

enum cmdCPrintErrorNoEnm
{
    cmdC_COPIES_ERROR,
    cmdC_NON_MM_OR_INCHES_UNITS_ERROR,
    cmdC_NON_INCHES_UNITS_ERROR,
    cmdC_NON_PIXEL_UNITS_ERROR,
    cmdC_TOP_MARGIN_ERROR,
    cmdC_BOTTOM_MARGIN_ERROR,
    cmdC_LEFT_MARGIN_ERROR,
    cmdC_RIGHT_MARGIN_ERROR,
    cmdC_LEFT_RIGHT_MARGINS_SUM_ERROR,
    cmdC_TOP_BOTTOM_MARGINS_SUM_ERROR,
    cmdC_IMAGE_MIN_WIDTH_ERROR,
    cmdC_IMAGE_MIN_HEIGHT_ERROR,
    cmdC_IMAGE_MIN_MAX_WIDTH_PIXELS_ERROR,
    cmdC_IMAGE_MIN_MAX_HEIGHT_PIXELS_ERROR,
    cmdC_NO_PRINTCMD_ERROR,
    cmdC_INVALID_PRINTCMD_ERROR
};

class cmdCPrintException : public nexCommandException
{
private:
    cmdCPrintErrorNoEnm m_ErrorNo;
    float               m_SizeMinMax;
    int                m_Units;

public:

    cmdCPrintException(cmdCPrintErrorNoEnm errorNo)
        : m_ErrorNo(errorNo), m_SizeMinMax(-1), m_Units(-1)
    { }

    cmdCPrintException(cmdCPrintErrorNoEnm errorNo,
        float sizeMinMax,
        int units)
        : m_ErrorNo(errorNo), m_SizeMinMax(sizeMinMax), m_Units(units)
    { }

    virtual ~cmdCPrintException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    cmdCPrintErrorNoEnm ErrorNo() const { return m_ErrorNo; }
    float               SizeMinMax() const { return m_SizeMinMax; }
    int                Units() const { return m_Units; }


    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCPrintException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

//////// class cmdCPartException ////////

enum cmdCPartErrorEnm 
{
    cmdC_MIX_NON_AND_AXISYM_ERROR,
    cmdC_MIX_RIGID_AND_DEFORM_ERROR,
    cmdC_ANALYTIC_RIGID_SURFACE_ERROR,
    cmdC_TEST_PRT_ERROR
};

class cmdCPartException : public nexCommandException
{
private:
    cmdCPartErrorEnm m_Error;

public:

    cmdCPartException(cmdCPartErrorEnm error)
        : m_Error(error)
    { }

    virtual ~cmdCPartException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    cmdCPartErrorEnm Error() const { return m_Error; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCPartException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

//////// class cmdCNameException ////////
enum cmdCNameErrorEnm 
{
    cmdC_NAMING_ERROR,
    cmdC_NO_NAME_ERROR,
    cmdC_JOB_NAMING_ERROR
};

class cmdCNameException : public nexCommandException
{
private:
    cmdCNameErrorEnm m_Error;

public:

    cmdCNameException(cmdCNameErrorEnm error)
        : m_Error(error)
    { }

    virtual ~cmdCNameException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    cmdCNameErrorEnm Error() const { return m_Error; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCNameException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

//////// class cmdCStepException ////////

enum cmdCStepErrorEnm 
{
    cmdC_SINGLE_POINT_ERROR,
    cmdC_REFERENCE_POINT_ERROR
};

class cmdCStepException : public nexCommandException
{
private:
    cmdCStepErrorEnm m_Error;

public:

    cmdCStepException(cmdCStepErrorEnm error)
        : m_Error(error)
    { }

    virtual ~cmdCStepException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    cmdCStepErrorEnm Error() const { return m_Error; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCStepException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCMdbException ////////

enum cmdCMdbErrorNoEnm 
{
    cmdC_MDB_OPEN_FAILED,
    cmdC_MDB_OPEN_FAILED_CUSTOMDATA_PROBLEM,
    cmdC_MDB_LOAD_FAILED_CUSTOMDATA_PROBLEM,
    cmdC_MDB_VERIFY_FAILED,
    cmdC_MDB_INITIALIZE_FAILED,
    cmdC_MDB_INVALID_DB_FILE,
    cmdC_MDB_INCORRECT_VERSION,
    cmdC_MDB_MORE_RECENT_VERSION,
    cmdC_MDB_NEW_FAILED,
    cmdC_MDB_CLOSE_FAILED,
    cmdC_MDB_SAVE_FAILED,
    cmdC_MDB_SAVE_FAILED_CUSTOMDATA_PROBLEM,
    cmdC_MDB_PATHNAME_EMPTY,
    cmdC_MDB_SAVEAS_FAILED,
    cmdC_MDB_PATHNAME_INVALID,
    cmdC_MDB_UPGRADE_FAILED,
    cmdC_MDB_OUT_OF_MEMORY_OPERATION,
    cmdC_MDB_OPEN_FAILED_NAN_OR_INFINITY,
    cmdC_MDB_LOAD_FAILED_NAN_OR_INFINITY,
    cmdC_MDB_SAVE_FAILED_NAN_OR_INFINITY,
    cmdC_MDB_STUDENT_VERSION
};

class cmdCMdbException : public nexCommandException
{
private:
    QString         m_FileName;
    cmdCMdbErrorNoEnm m_MdbErrorNo;
    QString         m_ErrMsg;
    int                m_VersionNumber;
    int                m_AbaqusVersion;
    int                m_MajorReleaseVersion;
    int                m_MinorReleaseVersion;
    int                m_UpdateReleaseVersion;
    int                m_VersionType;  //same as utl_VersionTypeEnum
public:

    cmdCMdbException(cmdCMdbErrorNoEnm error, const QString& errMsg);
    cmdCMdbException(const QString& filename, cmdCMdbErrorNoEnm error,
        int version);
    cmdCMdbException(const QString& filename, cmdCMdbErrorNoEnm error,
        const QString& errMsg);
    cmdCMdbException(cmdCMdbErrorNoEnm error);
    cmdCMdbException(const QString& filename, cmdCMdbErrorNoEnm error,
        int version, int abaqusVersion);
    cmdCMdbException(const QString& filename, cmdCMdbErrorNoEnm error,
        int version, int abaqusVersion,
        int majorVersion, int minorVersion, int updateVersion,
        int versionType);
    cmdCMdbException(const QString& filename, cmdCMdbErrorNoEnm error,
        const QString& errMsg, int version, int abaqusVersion);
    cmdCMdbException(const QString& filename, cmdCMdbErrorNoEnm error,
        const QString& errMsg, int version, int abaqusVersion,
        int majorVersion, int minorVersion, int updateVersion,
        int versionType);

    int MajorReleaseVersion() { return m_MajorReleaseVersion; }

    int MinorReleaseVersion() { return m_MinorReleaseVersion; }

    int UpdateReleaseVersion() { return m_UpdateReleaseVersion; }

    int VersionType() { return m_VersionType; }

    QString AbaqusCAEReleaseVersion() const;

    QString CurrentCAEReleaseVersion() const;

    virtual ~cmdCMdbException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         FileName() const { return m_FileName; }
    cmdCMdbErrorNoEnm MdbErrorNo() const { return m_MdbErrorNo; }
    QString         ErrMsg() const { return m_ErrMsg; }
    int                VersionNumber() const { return m_VersionNumber; }
    int                AbaqusVersion() const { return m_AbaqusVersion; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
private:
    void CalcReleaseFromVersionNumber(const int&);


public:

    // Messaging/Database interface
    cmdCMdbException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCVisException ////////

enum cmdCVisErrorNoEnm 
{
    cmdC_VIS_OUT_OF_RANGE_SWEEP_ANGLE,
    cmdC_VIS_UNAVAILABLE_SELECTED_VARIABLE,
    cmdC_VIS_NO_CURRENT_ODB,
    cmdC_VIS_NO_VALID_STEP_DATA,
    cmdC_VIS_INCOMP_STRESS_LINE_INST,
    cmdC_VIS_INVALID_STRESS_LINE_VARIABLES,
    cmdC_VIS_INVALID_STRESS_LINE_POINTS,
    cmdC_VIS_INVALID_STRESS_LINE_COMPONENTS,
    cmdC_VIS_INVALID_STRESS_LINE_ZERO_LENGTH,
    cmdC_VIS_INVALID_PATH_STRESS_LINE,
    cmdC_VIS_INVALID_STRESS_LINE_INVALID_X,
    cmdC_VIS_INVALID_STRESS_LINE_ZERO_RAD,
    cmdC_VIS_USER_LOCAL_COORD_SYSTEM_NOT_DEFINED,
    cmdC_VIS_INVALID_STEP_AND_FRAME,
    cmdC_VIS_INVALID_QUILT_PLOT_OUTPUT_POSITION,
    cmdC_VIS_UNSUPPORTED_VECTOR_PLOT_OUTPUT_POSITION,
    cmdC_VIS_UNSUPPORTED_TENSOR_PLOT_OUTPUT_POSITION,
    cmdC_VIS_INVALID_CONTOUR_PLOT_DATA_TYPE,
    cmdC_VIS_INVALID_SYMBOL_PLOT_DATA_TYPE,
    cmdC_VIS_SYMBOL_PLOT_WITHOUT_VECTOR_COMPONENT,
    cmdC_VIS_SYMBOL_PLOT_WITHOUT_PRINCIPAL_COMPONENT,
    cmdC_VIS_SYMBOL_PLOT_WITHOUT_DIRECT_COMPONENT,
    cmdC_VIS_UNSUPPORTED_SHRINK_WITH_CAXA,
    cmdC_VIS_UNSUPPORTED_SHRINK_WITH_SWEEP_EXTRUDE,
    cmdC_VIS_UNSUPPORTED_CONTOUR_PLOT_RENDER_STYLES,
    cmdC_VIS_UNSUPPORTED_SYMBOL_PLOT_RENDER_STYLES,
    cmdC_VIS_UNSUPPORTED_ORIENT_PLOT_RENDER_STYLES,
    cmdC_VIS_UNSUPPORTED_FAST_PLOT_RENDER_STYLES,
    cmdC_VIS_FAST_PLOT_AND_WIREFRAME,
    cmdC_VIS_OUT_OF_RANGE_AVERAGING_TRESHOLD,
    cmdC_VIS_OUT_OF_RANGE_CONTOUR_INTERVAL,
    cmdC_VIS_OUT_OF_RANGE_SHRINK_FACTOR,
    cmdC_VIS_OUT_OF_RANGE_SCALE_COORD_FACTORS,
    cmdC_VIS_OUT_OF_RANGE_TRANSLUCENCY_FACTOR,
    cmdC_VIS_NO_VIEWPORT_VIS_MODULE_ASSOCIATION,
    cmdC_VIS_INVALID_OUTPUT_POSITION,
    cmdC_VIS_UNAVAILABLE_FIELD_VARIABLE,
    cmdC_VIS_INVALID_REFINEMENT_SPECIFICATION,
    cmdC_VIS_UNSUPPORTED_REFINEMENT_TYPE,
    cmdC_VIS_UNAVAILABLE_INVARIANT,
    cmdC_VIS_UNAVAILABLE_COMPONENT,
    cmdC_VIS_UNAVAILABLE_INVARIANT_OR_COMPONENT,
    cmdC_VIS_REQUIRE_INVARIANT,
    cmdC_VIS_REQUIRE_COMPONENT,
    cmdC_VIS_MISSING_SECTION_POINTS,
    cmdC_VIS_INVALID_SECTION_FOR_CATEGORY,
    cmdC_VIS_UNSUPORTED_DATA_TYPE_IN_CATEGORY,
    cmdC_VIS_UNAVAILABLE_CATEGORY,
    cmdC_VIS_UNAVAILABLE_XY_DATA_IN_PLOT,
    cmdC_VIS_UNSPECIFIED_VALUE,
    cmdC_VIS_UNAVAILABLE_DEFORMED_VARIABLE,
    cmdC_VIS_INCOMPATIBLE_MODEL,
    cmdC_VIS_DEFORMED_VARIABLE_NOT_A_VECTOR,
    cmdC_VIS_INVALID_USER_STEP_AND_FRAME,
    cmdC_VIS_UNUSABLE_PLOT_FOR_RENDER_STYLE,
    cmdC_VIS_NO_EDGES_AND_LINE_CONTOUR,
    cmdC_VIS_CONTOUR_SYMBOL_TOGETHER,
    cmdC_VIS_INSUFFICIENT_CONTOUR_LEVELS,
    cmdC_VIS_NO_SUPPORTED_ELEMENT_TYPES,
    cmdC_VIS_NO_PLOT_MODE_SELECTED,
    cmdC_VIS_MUST_SELECT_ONE_COMP,
    cmdC_VIS_IMPROPER_MIXTURE_OF_FIELD_OUTPUT_TYPES,
    cmdC_VIS_UNSUPPORTED_DATA_TYPE_IN_OPERATION,
    cmdC_VIS_FACE_LABELS_WITH_WIREFRAME,
    cmdC_VIS_PATH_EXTRACT_REQUIRES_1_POINT,
    cmdC_VIS_PATH_EXTRACT_REQUIRES_2_POINT,
    cmdC_VIS_PATH_EXTRACT_NO_VAR_SELECTION,
    cmdC_VIS_PATH_EXTRACT_DMAG_TUPLE,
    cmdC_VIS_PATH_EXTRACT_UNUSABLE_VAR,
    cmdC_VIS_PATH_EXTRACT_EXCESS_SECTION_POINTS,
    cmdC_VIS_ITEM_NOT_FOUND,
    cmdC_VIS_NO_PATH_PLOT_RESULTS,
    cmdC_VIS_INCORRECT_PATH_PLOT_XLABEL,
    cmdC_VIS_ERROR_IN_EXPRESSION,
    cmdC_VIS_XYFROMFIELD_NO_VALID_ITEM,
    cmdC_VIS_XYFROMFIELD_INCOMPAT_ITEM_OUTPOS,
    cmdC_VIS_XYFROMFIELD_ABORTED,
    cmdC_VIS_XYFROMFIELD_INVALID_FREQUENCY,
    cmdC_VIS_XYFROMFIELD_INVALID_ITEM,
    cmdC_VIS_XYFROMFIELD_INVALID_SECTPT,
    cmdC_VIS_XYFROMFIELD_NO_EXTRACTION,
    cmdC_VIS_NO_VAR_SELECTION,
    cmdC_VIS_MORE_THAN_1_VAR_SELECTION,
    cmdC_VIS_TOO_LARGE_DEFORMATION,
    cmdC_VIS_QUATERNION_DATA_NOT_VALID_FOR_PROCEDURE,
    cmdC_VIS_UNSUPPORTED_SYMBOL_PLOT_WITH_SWEEP_STARTANGLE,
    cmdC_VIS_ODB_FILE_CLOSED,
    cmdC_VIS_CYCLIC_SYM_PARTS_ASSEMBLY,
    cmdC_VIS_USER_COORD_CYCLIC_SYM
};

class cmdCVisException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCVisErrorNoEnm m_ErrorNo;
    QString         m_ArgStr1;
    QString         m_ArgStr2;
    QString         m_ArgStr3;
    QString         m_ArgStr4;

public:

    cmdCVisException(const QString& func, cmdCVisErrorNoEnm error)
        : m_Function(func), m_ErrorNo(error)
    { }

    cmdCVisException(const QString& func, cmdCVisErrorNoEnm error,
        const QString& a1)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1)
    { }

    cmdCVisException(const QString& func, cmdCVisErrorNoEnm error,
        const QString& a1, const QString& a2)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1), m_ArgStr2(a2)
    { }

    cmdCVisException(const QString& func, cmdCVisErrorNoEnm error,
        const QString& a1, const QString& a2,
        const QString& a3)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1), m_ArgStr2(a2),
        m_ArgStr3(a3)
    { }

    cmdCVisException(const QString& func, cmdCVisErrorNoEnm error,
        const QString& a1, const QString& a2,
        const QString& a3, const QString& a4)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1), m_ArgStr2(a2),
        m_ArgStr3(a3), m_ArgStr4(a4)
    { }

    virtual ~cmdCVisException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCVisErrorNoEnm ErrorNo() const { return m_ErrorNo; }
    QString         ArgStr1() const { return m_ArgStr1; }
    QString         ArgStr2() const { return m_ArgStr2; }
    QString         ArgStr3() const { return m_ArgStr3; }
    QString         ArgStr4() const { return m_ArgStr4; }


    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    cmdCVisException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

//////// class cmdCOdpException ////////

enum cmdCOdpErrorNoEnm 
{
    cmdC_ODP_OUT_OF_RANGE_SWEEP_ANGLE,
    cmdC_ODP_OUT_OF_RANGE_AVERAGING_TRESHOLD,
    cmdC_ODP_SWEEP_SEGMENT_NUMBER,
    cmdC_ODP_UNAVAILABLE_VARIABLE,
    cmdC_ODP_EXCESSIVE_SECTIONPT_DEF,
    cmdC_ODP_INVALID_SECTIONPT_FOR_CAT,
    cmdC_ODP_NOT_FOUND_SECTION_DESC,
    cmdC_ODP_UNSUPPORTED_REFINEMENT_TYPE,
    cmdC_ODP_INVALID_REFINEMENT_SPEC
};

class cmdCOdpException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCOdpErrorNoEnm m_ErrorNo;
    QString         m_ArgStr1;
    QString         m_ArgStr2;
    QString         m_ArgStr3;
    QString         m_ArgStr4;

public:

    cmdCOdpException(const QString& func, cmdCOdpErrorNoEnm error)
        : m_Function(func), m_ErrorNo(error)
    { }

    cmdCOdpException(const QString& func, cmdCOdpErrorNoEnm error,
        const QString& a1)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1)
    { }

    cmdCOdpException(const QString& func, cmdCOdpErrorNoEnm error,
        const QString& a1, const QString& a2)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1), m_ArgStr2(a2)
    { }

    cmdCOdpException(const QString& func, cmdCOdpErrorNoEnm error,
        const QString& a1, const QString& a2,
        const QString& a3)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1), m_ArgStr2(a2),
        m_ArgStr3(a3)
    { }

    cmdCOdpException(const QString& func, cmdCOdpErrorNoEnm error,
        const QString& a1, const QString& a2,
        const QString& a3, const QString& a4)
        : m_Function(func), m_ErrorNo(error), m_ArgStr1(a1), m_ArgStr2(a2),
        m_ArgStr3(a3), m_ArgStr4(a4)
    { }

    virtual ~cmdCOdpException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCOdpErrorNoEnm ErrorNo() const { return m_ErrorNo; }
    QString         ArgStr1() const { return m_ArgStr1; }
    QString         ArgStr2() const { return m_ArgStr2; }
    QString         ArgStr3() const { return m_ArgStr3; }
    QString         ArgStr4() const { return m_ArgStr4; }


    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    cmdCOdpException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCDgtException ////////

enum cmdCDgtErrorNoEnm {
    cmdC_DGT_CREATE_DEFAULT_DISPLAY_GROUP,
    cmdC_DGT_MODIFY_DEFAULT_DISPLAY_GROUP,
    cmdC_DGT_DELETE_DEFAULT_DISPLAY_GROUP,
    cmdC_DGT_RENAME_DEFAULT_DISPLAY_GROUP,
    cmdC_DGT_RENAME_TO_DEFAULT_DISPLAY_GROUP_MODEL,
    cmdC_DGT_NO_VAR_RESULT_EXTRACTOR,
    cmdC_DGT_RENAME_NONEXISTANT_DG,
    cmdC_DGT_DELETE_NONEXISTANT_DG,
    cmdC_DGT_UPDATE_NONEXISTANT_DG,
    cmdC_DGT_DGNAME_IN_DG,
    cmdC_DGT_INVALID_DG,
    cmdC_DGT_BOUNDS_MISMATCHED
};

class cmdCDgtException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCDgtErrorNoEnm m_DgtErrorNo;
    QString         m_ArgStr1;

public:

    cmdCDgtException(const QString& func, cmdCDgtErrorNoEnm error)
        : m_Function(func), m_DgtErrorNo(error)
    { }

    cmdCDgtException(const QString& func, cmdCDgtErrorNoEnm error,
        const QString& a1)
        : m_Function(func), m_DgtErrorNo(error), m_ArgStr1(a1)
    { }

    virtual ~cmdCDgtException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCDgtErrorNoEnm DgtErrorNo() const { return m_DgtErrorNo; }
    QString         ArgStr1() const { return m_ArgStr1; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    cmdCDgtException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCPrbException ////////
enum cmdCPrbErrorNoEnm 
{
    cmdC_PRB_NO_OBJECT_TO_PROBE,
    cmdC_PRB_INVALID_SORT_ITEM
};

class cmdCPrbException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCPrbErrorNoEnm m_PrbErrorNo;
    QString         m_ArgStr1;

public:

    cmdCPrbException(const QString& func, cmdCPrbErrorNoEnm error)
        : m_Function(func), m_PrbErrorNo(error), m_ArgStr1()
    { }

    cmdCPrbException(const QString& func, cmdCPrbErrorNoEnm error,
        const QString& a1)
        : m_Function(func), m_PrbErrorNo(error), m_ArgStr1(a1)
    { }

    virtual ~cmdCPrbException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCPrbErrorNoEnm PrbErrorNo() const { return m_PrbErrorNo; }
    QString         ArgStr1() const { return m_ArgStr1; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    cmdCPrbException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCPthException ////////
enum cmdCPthErrorNoEnm 
{
    cmdC_PTH_UNSUPPORTED_NODE_DATA,
    cmdC_PTH_UNSUPPORTED_POINT_DATA,
    cmdC_PTH_INCORRECT_PATH_DATA,
    cmdC_PTH_EMPTY_PATH_NAME,
    cmdC_PTH_PATH_NOT_FOUND,
    cmdC_PTH_NO_ODB_PATH_DISPLAY,
    cmdC_PTH_CIRC_PATH_POINTS_COLLINEAR
};

class cmdCPthException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCPthErrorNoEnm m_PthErrorNo;

public:

    cmdCPthException(const QString& func, cmdCPthErrorNoEnm error)
        : m_Function(func), m_PthErrorNo(error)
    { }

    virtual ~cmdCPthException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCPthErrorNoEnm PthErrorNo() const { return m_PthErrorNo; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    cmdCPthException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCFbdException ////////
enum cmdCFbdErrorNoEnm 
{
    cmdC_FBD_EMPTY_FREEBODY_NAME,
    cmdC_FBD_FREEBODY_NOT_FOUND,
    cmdC_FBD_NO_ODB_FREEBODY_DISPLAY
};

class cmdCFbdException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCFbdErrorNoEnm m_FbdErrorNo;

public:

    cmdCFbdException(const QString& func, cmdCFbdErrorNoEnm error)
        : m_Function(func), m_FbdErrorNo(error)
    { }

    virtual ~cmdCFbdException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCFbdErrorNoEnm FbdErrorNo() const { return m_FbdErrorNo; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    cmdCFbdException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


//////// class cmdCLyrException ////////
enum cmdCLyrErrorNoEnm 
{
    cmdC_LYR_EMPTY_LAYER_NAME
};

class cmdCLyrException : public nexCommandException
{
private:
    QString         m_Function;
    cmdCLyrErrorNoEnm m_LyrErrorNo;

public:

    cmdCLyrException(const QString& func, cmdCLyrErrorNoEnm error)
        : m_Function(func), m_LyrErrorNo(error)
    { }

    virtual ~cmdCLyrException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Function() const { return m_Function; }
    cmdCLyrErrorNoEnm LyrErrorNo() const { return m_LyrErrorNo; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:
    // Messaging/Database interface
    cmdCLyrException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* cmdC_Exceptions_h */