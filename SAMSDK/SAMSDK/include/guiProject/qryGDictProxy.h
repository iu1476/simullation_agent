/* -*- mode: c++ -*- */
#ifndef qryGDictProxy_h
#define qryGDictProxy_h

#ifdef InterfacePragma
#pragma interface
#endif


//
// Includes
//

// Begin local includes
#include <cowBtreeStringListString.h>
#include <cowBtreeStringInt.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <qryGProxy.h>


//
// Forward declarations
//



/// Flags for the type of delta change.
enum qryGDeltaReason 
{
    qryG_DeltaInsert,
    qryG_DeltaModify,
    qryG_DeltaRemove,
    qryG_DeltaRename,
    qryG_DeltaOldStyle

};


// signature of static method supplied for registered delta notification
typedef void (*DeltaQryCB)(		// callback procedure
    qryGDeltaReason,    // Reason for change
    void*,		// client data - client's this ptr
    const cowListInt		// flag indicating id dict valid
    );
// list typedefs
COWLIST_DECL(DeltaQryCB, DeltaCbListType)

//
// Class definition
//

class qryGDictProxy : public qryGProxy
{

public:

    // Constructor

    // A proxy can either track renames along the context path or use a sesG_CurrentContext to track currency.
    // It cannot use both because the rename will trigger the creation of new context not a current context.
    qryGDictProxy(bool trackRenames = false);

    // Destructor:

    virtual ~qryGDictProxy();

    // keys are sorted in the kernel
    virtual cowListString Keys();

    // Contents of the matrix may be used to populate a Manager (martins)
    // Default implement/ just places the names of the items in the container
    virtual cow2DArrayString Summary();

    // Returns the index of the given key.
    int KeyPosition(const QString& key);

    // virtuals from the base class that are overwritten to handle the
    // tuple of tuples returned by dictionaries

    virtual bool IsValid();

    virtual void CheckDict();

    virtual void SplitPath(QString& containerContext, QString& name) const;
    virtual QString CopyCommand(const QString& source,
        const QString& target) const;

    // provide public accessor for path
    const omuPrimPath& Path() const { return intObjPath; }

    // provide name of the container and Copy Constructor
    virtual QString ContainerName() const;
    virtual QString CopyConstructorCmd() const;

    void
        RegisterDeltaCB(
            DeltaQryCB,              // client notification method
            void*		// client this ptr data
        );


    void
        UnregisterDeltaCB(
            DeltaQryCB,              // client notification method
            void*		// client this ptr data
        );

    bool TrackingRenames() const { return trackRenames; }

protected:

    //method to process tuple to build key list and dictionary mapping
    virtual void CreateKeys();
    virtual void ProcessKeys();
    virtual void ComputeSummary();
    virtual void ProcessDeltaChanges();
    virtual void ProcessDeltaDelete(const cowListInt& delList);
    virtual void ProcessDeltaInsert(const cowBtreeStringListString&, const cowListString&, int, cowListInt&);

    // virtuals from the base class that are overwritten to handle the
    // tuple of tuples returned by dictionaries

    virtual void SynchRegister();

    virtual void SynchUnRegister();

    virtual void QryHandler(const omuQueryPathMsg*);

    // intercept ResetPath
    virtual void ResetPath(const omuPrimPath&, bool forceQuery = false);

    //  data member to hold keys in ordered list
    cowListString keys; // 360

    cow2DArrayString summary; // 392
    // stores tuple of tuple 
    omuPrimTuple* values; // 408, 51

    omuPrimTuple* deltaData; // 416, 52
    // method to processed the returned primitive
    bool SetValues(const omuPrimitive*);
    void ProcessSummaryRow(int r, cow2DArrayString& sum, omuPrimTuple row);


    void NotifyDelta(qryGDeltaReason, const cowListInt data);
    bool notifyOnModify; // 424, flag for gex dictionaries so customizers can be notified of modify

private:

    // Copy constructor and operators with no definitions:
    qryGDictProxy(const qryGDictProxy&);
    qryGDictProxy& operator=(const qryGDictProxy&);
    int operator==(const qryGDictProxy&) const;
    int operator!=(const qryGDictProxy&) const;

    // save notification method and client data supplied during deltaregistration
    DataListType    dataList; // 432
    DeltaCbListType deltaCbList; // 464

    //  list to keep track of registers that occur during delta notify processing
    DataListType    pendingRegDataList; // 496
    DeltaCbListType pendingRegDeltaCbList; // 528

    //  list to keep track of unregisters that occur during delta notify processing
    DataListType    pendingUnregDataList; // 560
    DeltaCbListType pendingUnregDeltaCbList; // 592

    bool            notifyingDelta; // 624 
    qint8           typeChar; // 625

    cowBtreeStringInt keyIndices;  // 632

protected:
    omuPrimPath* primaryRenamePath; // 648, 81
    omuPrimPath* secondaryRenamePath; // 656, 82

    QString primaryRenameKey; // 664, 83; 672, 84
    QString secondaryRenameKey; // 680, 85; 688, 86

    void lookForRenames(const omuQueryPathMsg* msg);
    bool trackRenames; // 696

};


#endif  // #ifdef qryGDictProxy_h