/* -*- mode: c++ -*- */
#ifndef gmlFile_h
#define gmlFile_h
//
// Begin Local Includes
//

#include <omuObjVarray.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>
#include <gslListTransform.h>
#include <caxStruct.h>
#include <cowBtreeStringInt.h>
#include <cowBtreeStringFloat.h>
#include <cowListString.h>
#include <cowListDouble.h>


class gmlFile
{
public:

    // Constructors, Destructor
    gmlFile(const QString& fileN, const QString& IOtype);

    virtual ~gmlFile();

    // member access
    bool OK() const { return _ok; }
    QString FileName() const { return _dataFilename; }
    bool IsThreeD(int partNum = 0) const;
    bool IsPlanar2D(int partNum = 0) const;
    bool IsAxisSym(int partNum = 0) const;
    bool IsDeformable(int partNum = 0) const;
    bool IsDiscreteRigidSurf(int partNum = 0) const;
    bool IsAnalRigidSurf(int partNum = 0) const;
    bool IsSpecialCase(int partNum = 0) const;
    bool IsEulerian(int partNum = 0) const;
    caxBODY GetBody(bool planar, bool axisymm, int partNum, bool* isGoodbdy);

    int NumBodies() const { return _caxbodies.num_ents; }
    int NumCaxBodies() const { return _caxbodies.num_ents; }

    void SetBodies(caxENTITY_LIST& caxEntList);

    void MakeSketchSheetForFile(caxBODY* wireBodies);

    const caxENTITY_LIST& GetCaxBodies() const { return _caxbodies; }

    // MAIN FUNCTIONALITY
    virtual bool ReadBodies(bool scaleFromFile = false);
    virtual bool WriteBodies(const omuVarrayPtr& xforms);
    virtual void GetHeaderLines(cowListString& headerLines) const;

    //
    // Gets array of scale factors associate with the bodies.
    //
    // NOTE: The array is built during ReadBodies() call.
    //
    const cowListDouble& GetScaleFactors() const
    {
        return _scaleFactors;

    } // GetScaleFactors

    // UTILITIES
    // should in general NOT be reimplemented in subclass
public:
    virtual void SetPartName(const QString& name);
    virtual void SetBoolOption(QString opt, bool value);
    virtual void SetOption(QString opt, int value);
    virtual void SetRealOption(QString opt, double value);
    virtual void PrintLog();
    virtual double ObtainUnitScaleFactor();
protected:
    virtual void AnalyzeBodies();
    virtual void TransferOptionsToAcis();

    virtual bool PrepareWrite(const omuVarrayPtr& xforms, caxENTITY_LIST& caxEntList);


    // SHOULD BE IMPLEMENTED IN SUBCLASS
protected:
    virtual bool ReadEntityList(caxENTITY_LIST*& caxEntList) = 0;
    virtual bool WriteEntityList(caxENTITY_LIST* caxEntList) = 0;
public:
    virtual QString Extension() = 0;
    virtual bool PrepareFile() = 0;
    virtual bool ReadHeader() = 0;
    virtual bool Scan() = 0;
    virtual double ObtainUnitAdjustment() = 0;
    bool SetLegal();
    void RenameLogFileIfNeeded();

    void SetUnitFlag(int flag) { _unitFlag = flag; }
    int GetUnitFlag() { return _unitFlag; }
    void SetBodiesPlanarFlag(bool planar) { _bodiesPlanar = planar; }
    bool GetBodiesPlanarFlag() const { return _bodiesPlanar; }
    bool IsLegal() const { return _fileLegal; }
    double GetMaxGapSize() const { return _maxGapSize; }

    void SetFileName(const QString&);

private:
    bool GetBodiesFromEntityList(caxENTITY_LIST& entityList, bool scaleFromFile = false);

protected:
    QString            _IOtype; // import or export
    cowListString _headerLines;
    cowListDouble _scaleFactors;
    caxPartTheoryArray   _partTheoryArray;  // array of part theories
    caxENTITY_LIST       _caxbodies;
    gslListTransform 	  _to_planar;
    gslListTransform 	  _to_axisymm;

    bool                  _ok; // if the file exists
    int                 _unitFlag;
    bool                  _fileLegal;
    bool                  _bodiesPlanar;
    double                _maxGapSize;

    QString _partname;
    QString _logFilename;
    QString _dataFilename;
    cowBtreeStringInt _boolOptions;
    cowBtreeStringInt _intOptions;
    cowBtreeStringFloat _realOptions;

};

#endif