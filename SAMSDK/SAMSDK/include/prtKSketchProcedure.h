/* -*- mode: c++ -*- */
#ifndef prtKSketchProcedure_h
#define prtKSketchProcedure_h

//
// Begin Local Includes
//
#include <QString>
#include <QString>
#include <prtKPartProcedure.h>
#include <skcKSymConst.h>
#include <gslPoint.h>
#include <skcSketch.h>
//
// Constants
//

//
// Forward declare 
//
class modCDialogStep;
class modCFloatStep;
class modCKeyinPointStep;
class modCYesNoStep;
class modCStringStep;
class gslStLine;
class gslPlane;
class skcSketch;
class ftrFeature;
class ptoKPart;
class skcKSketchToolsetStep;
class modCErrorStep;
class modCWarningStep;
class pslPickStep;
class pslBasicPickStep;
class skcKPickStep;
class SAMCommand;
class SAMBoolKeyword;
class SAMFloatKeyword;
class SAMIntKeyword;
class SAMIntKeyword;
//

// Class definition
//

class prtKSketchProcedure : public prtKPartProcedure
{
public:
    // Enums
    enum FeatureMode 
    {
        NewPart,
        SolidExtrude,
        SolidRevolve,
        SolidSweep,
        ShellExtrude,
        ShellRevolve,
        ShellSweep,
        ShellPlane,
        WirePlane,
        Point,
        CutExtrude,
        CutRevolve,
        CutSweep,

        AnalyticRigidSurfExtrude,
        AnalyticRigidSurfRevolve,
        AnalyticRigidSurf2DPlanar,
        AnalyticRigidSurfAxisym,

        CleanSheetCreate,
        CleanSheetEdit
    };

    enum SimonSays 
    {
        DoNewPart,
        DoThruOrBlindOrUpto,
        DoBlindOrUpto,
        DoPlane,
        DoFlip, /// not used anymore
        DoUp,
        DoPathUp,
        DoSheetSize,
        DoSheetPathSize,
        DoSketch,
        DoSketchPath,
        DoDepth,
        DoCenterline,
        DoAngle,
        DoDone,
        DoUptoFace,
        DoName,
        DoPointKeyin,
        DoTwistCenter,
        DoPitchDirection,
        DoBlind,
        DoSketchOrigin
    };

    enum ErrorCondition 
    {
        ErrorBackUp = 999,
        ErrorEndMode,
        ErrorFeatCreate,
        ErrorSketchPath,
        ErrorSketchRetrieve,
        ErrorBackUpTwoSteps,
        ErrorTooManyEntities
    };

    struct Action
    {
        SimonSays doThis;
        QString prompt;
    };

    enum EndCondition 
    {
        BlindDepth = 0,
        UptoFace,
        ThruAll
    };

    // Constructors, Destructor
    // which sketch procedure to follow
    prtKSketchProcedure(FeatureMode);              

    ~prtKSketchProcedure();

    static bool CallbackVerifySketch(modCProcedure*, int);

    bool CheckPreRequisites(QString& errorStr);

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
    void OptionDataCB(void*, void*);

    bool VerifySketch(int seq);
    virtual void ValueChangedHook(const  modCStep& CurrentStep);

    virtual void AddSpecialOptions() {}

private:


    // special magic number for extract stage of each step
    enum {
        EXTRACT = 10101
    };

    bool WriteScript();

    bool GetNewPart(int seq);
    bool GetThruOrBlindOrUpto(int seq, bool thru = false, bool blind = false,
        bool Upto = false, int extract_phase = 0);
    //bool GetBlindOrUpto(int seq, int extract_phase=0);
    bool GetPlane(int seq);
    bool GetUp(int seq);
    bool GetPathUp(int seq);
    bool GetSheetSize(int seq);
    bool GetSheetPathSize(int seq);
    bool GetSketch(int seq);
    bool GetSketchPath(int seq);
    bool GetDepth(int seq);
    bool GetAngle(int seq);
    bool GetKeyedInPoint(int seq);
    bool ModifyFeatureSketch(int seq);
    bool Done();
    bool GetName(int seq);
    bool GetUptoFace(int seq);
    bool GetCenterline(int seq);
    bool GetTwistCenter(int seq);
    bool GetSketchOrigin(int seq);

    bool IssuePointPartCommand();
    void DeletePart(const QString& name);

    skcKOrientationEnm GetRightLeftTopBottom(const pslBasicPickStep*) const;

    // call to check repository for temporary sketches
    QString OldSketchesPresent();

    // call to create a new clean-sheet sketch
    void CreateSketch(const char* name);

    // call to delete a named sketch
    void DeleteSketch(const QString& name);
    void RenameSketch(const char* source, const char* target);

    // Called when CleanSheet mode is aborted
    void CleanSheetAbort();

    // which type of sketched feature?
    FeatureMode featureMode; // 1848, 462

    // script of steps depending on feature type
    Action* script; // 1856, 232

    //
    // Steps needed by procedure
    //
    modCDialogStep* abortStep; // 1864, 233
    modCDialogStep* newPartStep; // 1872, 234
    skcKSketchToolsetStep* sketchStep; // 1880, 235
    skcKSketchToolsetStep* sketchPathStep; // 1888, 236


    modCKeyinPointStep* keyinPointStep; // 1896, 237

    modCFloatStep* depthStep; // 1904, 238
    modCFloatStep* sheetStep; // 1912, 239
    modCFloatStep* sheetPathStep; // 1920, 240
    pslBasicPickStep* planeStep; // 1928, 241
    pslBasicPickStep* upStep; // 1936, 242
    pslBasicPickStep* pathUpStep; // 1944, 243
    modCYesNoStep* endContitionStep; // 1952, 244
    modCYesNoStep* orientationStep; // 1960, 245
    modCYesNoStep* pathOrientationStep; // 1968, 246
    pslPickStep* uptoFaceStep; // 1976, 247
    modCDialogStep* nameStep; // 1984, 248
    skcKPickStep* pickLineStep; // 1992, 249
    skcKPickStep* pickSpotStep; // 2000, 250
    pslBasicPickStep* sketchOriginStep; // 2008, 251

    //Steps needed by changes to sketch procedure(dialog based) - extrude with twist
    modCDialogStep* paramStep; // 2016, 252
    SAMCommand* pScmd; // 2024, 253
    SAMIntKeyword* endConditionKw; // 2032, 254
    SAMFloatKeyword* depthKw; // 2040, 255
    SAMBoolKeyword* hasTwistKw; // 2048, 256
    SAMFloatKeyword* twist_pitchKw; // 2056, 257
    SAMBoolKeyword* hasDraftKw; // 2064, 258
    SAMFloatKeyword* draftAngleKw; // 2072, 259
    SAMBoolKeyword* extrudeDirKw; // 2080, 260
    SAMBoolKeyword* keepInternalBoundariesKw; // 2088, 261

    //  variables to be set in step 
    bool                    baseFeature; // 2096
    double                  depth; // 2104, 263
    double                  angle; // 2112, 264
    gslPoint               keyedInPoint; // 2120, 265
    double                  sheetSize; // 2160, 270
    double                  sheetPathSize; // 2168, 271
    bool                    flipped; // 2176
    int                   flip; // 2180, 545
    EndCondition            endCondition; // 2184, 546
    skcKOrientationEnm     orientation; // 2188, 547
    skcKOrientationEnm     pathOrientation; // 2192, 548
    QString              sketchName;      //  2200, 275; 2208, 276 clean sheet sketch name
    int                   sketchCounter; // 2216, 554

    QString              partName; // 2224, 278; 2232, 279
    int                   partDimn; // 2240, 560
    int                   partType; // 2244, 561
    int                   partShape; // 2248, 562
    int                   partSubShape; // 2252, 563
    double                  partSize; // 2256, 282
    bool                    twistDof; // 2264
    bool                    isothermal; // 2265

    gslStLine* upStLinep; // 2272, 284
    gslPlane* flatPlanep; // 2280, 285
    int                   centerlineId; // 2288, 572
    int                   twistcenterId; // 2292, 573

    modCErrorStep* errorStep; // 2296, 287
    modCWarningStep* warningStep; // 2304, 288
    modCDialogStep* timeWarnStep; // 2312, 289
    int curSeq; // 2320, 580
    QString whichSketch;  // 2328, 291; 2336, 292 variable which tracks which (if any )
    bool sketchCheck;     // 2344 flag to ensure that the check for old sketches
    // is perfomed only once.
    // temporary sketch is existing in the repository.
    bool hasTwist; // 2345
    double twist_pitch; // 2352, 294
    bool hasDraft; // 2360
    double draftAngle; // 2368, 296
    bool extrudeDirSwitch; // 2376
    bool keepInternalBoundaries; // 2377
    // functionality for dialog based revolve
    modCDialogStep* angleStep; // 2384, 298
    double revolve_pitch; // 2392, 299
    bool hasPitch; // 2400
    bool flip_axis_dir; // 2401
    bool cw_ccw_rev; // 2402 False means same as (convention X flip flag ), true means opposite
    bool coil_like; // 2403
    SAMCommand* angCmd; // 2408, 301
    SAMFloatKeyword* angleKw; // 2416, 302
    SAMBoolKeyword* hasPitchKw; // 2424, 303
    SAMFloatKeyword* revolve_pitchKw; // 2432, 304
    SAMBoolKeyword* flip_axis_dirKw; // 2440, 305
    SAMBoolKeyword* cw_ccw_revKw; // 2448, 306
    SAMBoolKeyword* coil_likeKw; // 2456, 307

    double sketchStartUpTimeStamp; // 2464, 308
    double sketchPathStartUpTimeStamp; // 2472, 309
    bool ignoreLargeNumEnts; // 2480
    static bool alwaysIgnoreLargeNumEnts;
};

#endif  // #ifdef prtKSketchProcedure_h