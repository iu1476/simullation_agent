/* -*- mode: c++ -*- */
#ifndef skcDisplayOptions_h
#define skcDisplayOptions_h

//
// Includes
//

// Begin local includes

#include <gslPoint.h>
#include <gslVector.h>
#include <typTypeTag.h>
#include <gdrImage.h>

#include <skcTypes.h>
#include <clsUid.h>

class bioOfilter;
class bioIfilter;
class pntPrettyPrint;
class skcSketch;


class skcDisplayOptions
{
public:

    skcDisplayOptions();
    skcDisplayOptions(const skcDisplayOptions&);
    virtual ~skcDisplayOptions();

    // Operators 
    skcDisplayOptions& operator=(const skcDisplayOptions&);

    bool GetShowGrid()const { return _showGrid; }
    bool GetShowMinorGrid()const { return _showMinorGrid; }
    double GetSheetSize()const { return _sheetSize; }
    double GetGridSize()const { return _gridSize; }
    bool GetSheetAuto()const { return _sheetAuto; }
    bool GetGridAuto()const { return _gridAuto; }
    int GetGridFrequency()const { return _gridFrequency; }
    double GetDimensionTextHeight()const { return _dimensionTextHeight; }
    int GetDimensionPrecision()const { return _dimensionPrecision; }
    const gdrImage& GetImageOptions()const { return _imageOptions; }

    void SetShowGrid(bool tf) { _showGrid = tf; }
    void SetShowMinorGrid(bool tf) { _showMinorGrid = tf; }
    void SetSheetSize(double val) { _sheetSize = val; }
    void SetGridSize(double val);
    void SetSheetAuto(bool tf) { _sheetAuto = tf; }
    void SetGridAuto(bool tf) { _gridAuto = tf; }
    void SetGridFrequency(int val) { _gridFrequency = val; }
    void SetDimensionTextHeight(double val) { _dimensionTextHeight = val; }
    void SetDimensionPrecision(int val) { _dimensionPrecision = val; }
    void SetImageOptions(const gdrImage& val) { _imageOptions = val; }

    // for database streaming 
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcDisplayOptions(const clsReadVisitor& rv); //new constructor for database

public:
    bool   _showGrid; // 8
    bool _showMinorGrid; // 9
    double _gridSize; // 16, 2
    double _sheetSize; // 24, 3
    bool _sheetAuto; // 32
    bool _gridAuto; // 33
    int _gridFrequency; // 36, 9

    // Initially minor grid lines were specified by min/max number of LINES. Now,
    // we are using INTERVALS. The folowing data members are not renamed because it
    // would include a version change and new schema file will have to be added.
    // So, eventhough their name mentions lines, it really means intervals.
    int _minNumMinorGridLines; // 40, 10 no longer used
    int _maxNumMinorGridLines; // 44, 11

    double _dimensionTextHeight; // 48, 6
    int _dimensionPrecision;  // 56, 14 number of digits after decimal
    gdrImage _imageOptions; // 64

private:
    clsUid    m_ClsUid;

};

#endif  // #ifdef skcDisplayOptions_h