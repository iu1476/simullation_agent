/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptoK_Part.h
//
// Description:
//
//    This file contains the definition of the ptoK_Part class.
//

#ifndef ptoKPart_h
#define ptoKPart_h

// Begin local includes
#include <bdoTheory.h>
#include <ftrPrimaryObject.h>
#include <typTypeTag.h>
#include <ptoCPartAttributeList.h>
#include <ptoKReinforcementMgr.h>
#include <ptoCCompositeLayupCont.h>
/* todo
#include <rnfF_Reinforcement.h>
*/
#include <clsUid.h>

// Forward Declarations
class basNewModel;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class ptoKPart : public ftrPrimaryObject
{
public:
    // Constructor, Destructor
    ptoKPart(bdoTheory theory, const QString& name);

    ptoKPart();

    virtual~ptoKPart();

    void RewirePart(const QString& newPartName);

    virtual ftrPrimaryObject* Copy() const;
    ptoKPart* CopyCompress(const QString& newPartName) const;

    bdoSpace GetSpace() const;
    bdoAnalysis GetAnalysis() const;
    bdoTheory GetTheory() const;
    bool HasTwistDof() const;
    uint GetStartNodeLabel() const { return _startNodeLabel; }
    uint GetStartElemLabel() const { return _startElemLabel; }

    double Timestamp(ftrTimeStamp = anyTS) const;

    void SetAnalysis(bdoAnalysis a);
    void SetSpace(bdoSpace s);
    void SetTwistDof(bool tf);
    void SetStartNodeLabel(uint label);
    void SetStartElemLabel(uint label);
    void SetNodeLabelsForGlobalNumbering(bmeMesh* mesh = 0, bool setMesh = false);
    void SetElemLabelsForGlobalNumbering(bmeMesh* mesh = 0, bool setMesh = false);


    // Methods to retrieve attribute lists on the Part
    virtual ptoCPartAttributeList& GetSectionAssignments();
    virtual const ptoCPartAttributeList& ConstGetSectionAssignments() const;

    virtual const ptoCPartAttributeList& ConstGetConnectorOrientations() const;
    virtual ptoCPartAttributeList& GetConnectorOrientations();

    virtual ptoCCompositeLayupContainer &GetCompositeLayups();
    virtual const ptoCCompositeLayupContainer &ConstGetCompositeLayups() const;

    ptoCPartAttributeList& GetBeamOriList() { return beamOrientList; };

    const ptoCPartAttributeList& ConstGetBeamOriList() const { return beamOrientList; };

    ptoCPartAttributeList& GetBeamOffset1List() { return beamOffset1List; };

    const ptoCPartAttributeList& ConstGetBeamOffset1List() const { return beamOffset1List; };

    ptoCPartAttributeList& GetBeamOffset2List() { return beamOffset2List; };

    const ptoCPartAttributeList& ConstGetBeamOffset2List() const { return beamOffset2List; };

    ptoCPartAttributeList& GetMatOriList() { return matOrientList; };

    const ptoCPartAttributeList& ConstGetMatOriList() const { return matOrientList; };

    ptoCPartAttributeList& GetRebarOriList() { return rebarOrientList; };

    const ptoCPartAttributeList& ConstGetRebarOriList() const { return rebarOrientList; };

    ptoCPartAttributeList& GetPlateList() { return plateList; };

    const ptoCPartAttributeList& ConstGetPlateList() const { return plateList; };
    /* todo
    rnfFReinforcementMap &GetReinforcementMap() { return reinforcementMap; }

    const rnfFReinforcementMap &ConstGetReinforcementMap() const { return reinforcementMap; }
    */
    virtual void SetValidity(bool tf);
    virtual void SetValidity(int instd, bool tf);

    void FixShellNormals(bdoSpace space);

    bool IsValid() const;

    bool IsPrecise() const;

    bool PreRegenerate(cowListInt& featuresToRegenerate, omiBlkBitVect& instancesToRegenerate);

    bool Regenerate(basNewModel&);
    void Restore();
    void Backup();

    // Copy partial reinforcement information to the featurelist
    void UpdateReinforcements();

    // Update scene
    void UpdateScene();

    // IsLocked
    bool IsLocked() const;

    // Lock
    bool Lock();

    // Unlock
    bool UnLock(basNewModel&, const QString& modelName, QString& errors);

    // IsdatabaseLocked
    bool IsDatabaseLocked() const;


    // Reinforcement manager
    ftrReinfManager* ReinforcementMgr() { return &_reinfManager; }
    const ftrReinfManager* ConstReinforcementMgr() const { return &_reinfManager; }

    // Call with caution!
    bool SetDatabaseLocked();

    QString GetName() const { return _name; }

    bool IsLinked(QString& modelName, QString& partName) const;
    bool IsLinked() const;
    void SetLinked(const QString& modelName, const QString& partName)
    {
        _linkedModelName = modelName; _linkedPartName = partName;
    }

    ///
    // Returns the owner name.
    //
    QString OwnerName() const { return _name; } // OwnerName

    void SetName(const QString& newPartName);

    bool VerifyIfEditIsLegal(bdoSpace space, bdoAnalysis anal);

    void UpdateAllTimeStamps();

    ///
    // Gets the color of the part. Returns empty string if there is no
    // color associated with the part.
    //
    // NOTE: The returned string is in the format "#E5FFC2". RGB int values are
    //       packed into hex string.
    //
    QString GetColor() const;

    bool IsAcoustics() const;
    void SetAcoustics(bool val);
    int hasAssociatedElements(QString nodeLabels) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    ///
    // Rewire the regions owner name when there is part name changes.
    //
    // newPartName - in - Name of the new owner.
    //
    void RewireRegionsOwner(const QString& newPartName);

    bool CanKeepNativeMesh(const cowListInt& featsToRegen) const;

private:
    //section assignment attributes
    ptoCPartAttributeList sectionList; // 144
    ptoCCompositeLayupContainer compositeLayups; // 208
    //beam orientations attributes (only for wire regions)
    ptoCPartAttributeList beamOrientList; // 360

    ptoCPartAttributeList beamOffset1List; // todo
    ptoCPartAttributeList beamOffset2List; // todo

    //material orientations attributes
    ptoCPartAttributeList matOrientList; // 424

    //rebar orientations attributes
    ptoCPartAttributeList rebarOrientList; // 488
    /* todo
    //reinforcement map
    rnfF_ReinforcementMap reinforcementMap; // 552
    */
    // reinforcement manager
    ptoKReinforcementMgr _reinfManager; // 584

    // plate attributes
    ptoCPartAttributeList plateList; // todo
    //////////////////////////////////////////
    // Operators (hidden) with no definition
    bool operator ==(const ptoKPart&) const;
    bool operator !=(const ptoKPart&) const;


    ////////////////////////////////////////////
    bool _is_valid;  //  592 no longer used and to be removed
    bool _database_locked; // 593
    QString _name; // 600, 75; 608, 76
    uint _startNodeLabel; // 616, 154
    uint _startElemLabel; // 620, 155
    QString _linkedModelName; // 624, 78; 632, 79
    QString _linkedPartName; // 640, 80; 648, 81

    bool isAcoustics;

public:

    // Messaging/Database interface
    ptoKPart(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

#endif // #ifdef ptoK_Part_h