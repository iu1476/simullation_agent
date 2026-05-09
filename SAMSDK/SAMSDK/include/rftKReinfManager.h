/* -*- mode: c++ -*- */
#ifndef rftKReinfManager_h
#define rftKReinfManager_h

// Begin local includes
#include <QStringList>
#include <ftrReinfManager.h>
// Forward Declarations
class ftrPrimaryObject;
//
// Class definition
//

class rftKReinfManager : public ftrReinfManager
{

public:

    // Constructor, Destructor
    rftKReinfManager();
    ~rftKReinfManager();

    // Appends the given set id and marks it as a reinforcement
    // po        - in - part
    // setId     - in - skin feature id to append
    // reinfName - in - reinforcement name to append (NOT feature name)
    // isSkin    - in - skin / stringer
    virtual void AppendReinforcement(ftrPrimaryObject *po,
				     int setId,
				     const QString& reinfName,
				     bool isSkin = true){}

    // Removes the given set id from the reinforcement list
    // po        - in - part
    // reinfName - in - reinforcement name to remove (NOT feature name)
    // isSkin    - in - skin / stringer
    virtual void RemoveReinforcement(ftrPrimaryObject *po,
				     const QString& reinfName,
				     bool isSkin = true) {}
    
    // Renames the set name
    // po       - in - part
    // origName - in - old reinforcement name (NOT feature name)
    // newName  - in - new reinforcement name (NOT feature name)
    virtual void RenameReinforcement(ftrPrimaryObject *po,
				     const QString& origName,
				     const QString& newName,
				     bool isSkin = true) {}

    // Updates the mesh reinforcements and mesh on the part
    virtual void UpdateMeshForReinforcements(ftrPrimaryObject *po) {}

    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // instId       - in  - If value is default, will loop over all instances for assembly
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   int instId = ftrPrimaryObject::DefaultInstId()) const {}

    // Number of skins and stringers
    // po           - in  - accessor primary object
    // numSkins     - out - number of skins
    // numStringers - out - number of stringers
    // modelName    - in  - model name
    // instId       - in  - If value is default, will loop over all instances for assembly
    virtual void NumReinforcements(const ftrPrimaryObject *po,
				   uint& numSkins,
				   uint& numStringers,
				   QString modelName = QString(),
				   int instId = ftrPrimaryObject::DefaultInstId()) const {}

    // Names of the skins and stringers
    // Arguments:
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // stNames        - out - stringer names
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       QStringList& skNames,
				       QStringList& stNames,
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const {}

    // Names of the skins and stringers
    // po             - in  - accessor primary object
    // skNames        - out - skin names
    // stNames        - out - stringer names
    // modelName      - in  - model name (if model name is empty, sesK_SessionState
    //                      - would be used to get the information)
    // appendInstName - in  - append instance name
    // instId         - in  - If value is default, will loop over all instances for assembly
    virtual void GetReinforcementNames(const ftrPrimaryObject *po,
				       QStringList& skNames,
				       QStringList& stNames,
				       QString modelName = QString(),
				       bool appendInstName = false,
				       int instId = ftrPrimaryObject::DefaultInstId()) const {}

};

#endif  // #ifdef rftK_ReinfManager_h


