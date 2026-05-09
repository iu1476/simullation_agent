/* -*- mode: c++ -*- */
#ifndef brpImportHolder_h
#define brpImportHolder_h


//
// Includes
//


// Begin local includes

#include <mduKModule.h>
#include <omiSingleton.h>
#include <omuArguments.h>
#include <cowListString.h>
#include <cowListDouble.h>
#include <caxStruct.h>
#include <gmlFile.h>
//
// Forward declarations
//

//
// Class definition
//

class brpImportHolder : public omiSingleton<brpImportHolder>
{

    friend class omiSingleton<brpImportHolder>;

public:

    // Constructor and destructor
    brpImportHolder();
    ~brpImportHolder();

    void Clear();

public:

    // to specify before read
    void SetFile(const QString& fileN, const QString& type);
    void SetBoolOption(QString opt, bool value);
    void SetOption(QString opt, int value);
    void SetRealOption(QString opt, double value);

    // to flesh out the IGES File's particulars
    bool PrepareFile();
    double ObtainUnitAdjustment();
    double ObtainUnitScaleFactor();

    // to actually read from file 
    bool ReadBodies(bool scaleFromFile = false);

    // data access (once file is opened by ctor)
    bool OK() const;
    QString FileName() const;
    bool IsFileLegal() const;
    bool isPlanar() const;

    // data access (once header is read by ReadHeader)
    void GetHeaderLines(cowListString& headerLines) const;

    // data access (once bodies have been created by ReadBodies)
    int NumBodies() const;

    virtual caxBODY GetBody(bool planar, bool axisymm, int partNum = 0);

    const caxENTITY_LIST& GetBodies() const;
    bool IsThreeD(int partNum = 0) const;
    bool IsPlanar2D(int partNum = 0) const;
    bool IsAxisSym(int partNum = 0) const;
    bool IsDeformable(int partNum = 0) const;
    bool IsDiscreteRigidSurf(int partNum = 0) const;
    bool IsAnalRigidSurf(int partNum = 0) const;
    bool IsSpecialCase(int partNum = 0) const;
    bool IsEulerian(int partNum = 0) const;
    double GetMaxGapSize() const;

    inline const cowListDouble& GetScaleFactors() const
    {
        return _fileObject->GetScaleFactors();

    } // GetScaleFactors

public:
    // bad encapsulation

    virtual const gmlFile* ConstGetFile() const;
    gmlFile* GetFile() { return _fileObject; }

    QString FileType() const { return _fileType; }
    void SetFileType(const QString& ft) { _fileType = ft; }

    omuArguments OptionalArgs() const { return _opt_args; }
    void SetOptionalArgs(const omuArguments& args) { _opt_args = args; }

private:
    // IMPLEMENTATION OBJECT
    gmlFile* _fileObject;
    QString _fileType;
    omuArguments _opt_args;
};

#endif  // #ifdef brpImportHolder_h