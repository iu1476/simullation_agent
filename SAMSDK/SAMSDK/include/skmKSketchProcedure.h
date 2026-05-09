/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: skmKSketchProcedure.h
// 
// Description:

#ifndef skmKSketchProcedure_h
#define skmKSketchProcedure_h

//
// Begin Local Includes
//
#include <modCProcedure.h>
//
// Constants
//

//
// Forward declare 
//
class modCDialogStep;
class skcSketch;
class skcKSketchToolsetStep;
class modCErrorStep;
class modCWarningStep;

// the maximum diameter of a part-enclosing sphere (#def avoids static init)
#define PART_MAX_SPHERE_DIAM                1.0e5

// the maximum size of any length parameter on any part feature
static const double PART_MAX_LENGTH = PART_MAX_SPHERE_DIAM;

// the minimum size of any detail (i.e. parameter) on any part feature,
// e.g. a hole depth, a blend radius, a revolved angle
static const double PART_MIN_DETAIL = 1.0e-5;

// the maximum sheet size for a sketch
static const double PART_MAX_SHEET_SIZE = PART_MAX_SPHERE_DIAM;

// the minimum sheet size for a sketch, any smaller causes sketching problems
static const double PART_MIN_SHEET_SIZE = 1.0e-3;

#define GET_SKETCH_NAME_SEQ_NO 1
//

// Class definition
//

class skmKSketchProcedure : public modCProcedure
{
public:

    // Enums

    enum FeatureMode {
        CleanSheetCreate,
        CleanSheetEdit
    };

    enum ErrorCondition {
        ErrorBackUp = 999,
        ErrorEndMode,
        ErrorFeatCreate,
        ErrorSketchRetrieve
    };

    // Constructors, Destructor

    skmKSketchProcedure(
        FeatureMode);              // which sketch procedure to follow

    ~skmKSketchProcedure();

    static bool CallbackVerifySketch(modCProcedure*, int);

protected:
    //
    // Required virtuals from the base class.
    //
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepAbortHook(const modCStep&);
    void BackupHook(const modCStep&);
    void CancelHook(const modCStep&);
    int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);
    int BackupOKHook(int unsavedGuiData, QString& outConfirmationMsg);

    bool VerifySketch(int seq);

private:

    // call to create a new clean-sheet sketch
    void CreateSketch(const QString& name);

    // call to delete a named sketch
    void DeleteSketch(const QString& name);
    void RenameSketch(const QString& source, const QString& target);

    // Called when CleanSheet mode is aborted
    void CleanSheetAbort();

    // which type of sketched feature?
    FeatureMode featureMode; // 1840, 460

    //
    // Steps needed by procedure
    //
    modCDialogStep* abortStep; // 1848, 231
    skcKSketchToolsetStep* sketchStep; // 1856, 232

    modCDialogStep* nameStep; // 1864, 233

    //  variables to be set in step 
    bool baseFeature; // 1872
    double sheetSize; // 1880, 235
    QString sketchName; // 1888, 236; 1896, 237 clean sheet sketch name
    int sketchCounter; // 1904, 476

    const skcSketch* crashedSketch; // 1912, 239

    modCErrorStep* errorStep;  // 1920, 240
    modCWarningStep* warningStep; // 1928, 241
    int curSeq; // 1936, 484
    double _sketchTimeStamp; // 1944, 243
};

#endif  // #ifdef skmKSketchProcedure_h