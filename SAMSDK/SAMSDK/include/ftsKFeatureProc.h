/* -*- mode: c++ -*- */
#ifndef ftsKFeatureProc_h
#define ftsKFeatureProc_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <cowListInt.h>

// Constants
class ftrFeatureList;
class ftrPrimaryObject;
class ftsKFeatureClient;
class gdyEditor;
class ftsKCommandObj;
class omuPrimTuple;
class modCErrorStep;
class gcuScene;

// Class definition
class ftsKFeatureProc : public modCPickProcedure
{
public:
    // Constructors, Destructor
    ftsKFeatureProc();
    virtual ~ftsKFeatureProc();
    virtual bool CheckPreRequisites(QString& errorStr);

protected:
    void InstallHook(const omuPrimitive*) = 0;
    void StepTerminatedHook(const modCStep&) = 0;

    cowListInt featids; // 1848

    const ftrPrimaryObject* primObj; // 1880, 235
    const ftrFeatureList* flist; // 1888, 236
    ftsKFeatureClient* client; // 1896, 237
    gdyEditor* editor; // 1904, 238
    gcuScene* currentScene; // 1912, 239

    ftsKCommandObj* cmdObj; // 1920, 240


    void UnhighlightHighlited();

    void HighlightFeature(const cowListInt& featids,
        bool hilite = true, bool refreshscn = false);
    int HighlightFeatureAndChildren(const cowListInt& featids,
        bool hilite = true);

    // Reset primary object and featurelist (this is needed whenever a command
    // issued by a mode would check in new version of primary object)
    void RereadPrimObjAndFeatureList();

    bool CheckValidity(const cowListInt& selectedIds);

    void DisplayError(const QString& errorString, int seqNum);


protected:
    modCErrorStep* errorStep; // 1928, 241
    omuPrimTuple optValues; // 1936, 242 option dialog box initial data

    cowListInt hilitedfeatids; // 2096
    cowListInt hilitedcache; // 2128
};

#endif  // #ifdef ftsKFeatureProc_h
