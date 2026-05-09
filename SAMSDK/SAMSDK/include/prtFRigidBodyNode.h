/* -*- mode: c++ -*- */
#ifndef prtFRigidBodyNode_h
#define prtFRigidBodyNode_h

//
// Includes
//


// Begin local includes

#include <prtFFeature.h>
#include <typTypeTag.h>
#include <gslDot.h>
#include <clsUid.h>

class ftrFeatureList;
class ftrPrimaryObject;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//

//
// Class definition
//

class prtFRigidBodyNode : public prtFFeature
{
public:
    // Constructors, Destructor

    prtFRigidBodyNode(
        uint pnum,
        ftrPrimaryObject*, 	// owner part
        const gslDot*,                   // datum pnt
        int nodeLabel,
        QString instanceName = QString());

    virtual ~prtFRigidBodyNode();

    // Copy
    virtual ftrFeature* Copy() const;

    // Operators

    bool operator==(const prtFRigidBodyNode&) const;
    bool operator!=(const prtFRigidBodyNode&) const;

    // Member functions

    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    virtual void Suppress(bool user_supp = true);

    bool Regenerate(ftrFeatureList* fl);

    bool IsDetachable() const { return true; }

    virtual void PreDelete(bool deleteFromIntermediateGMs,
        bool deletingAllFeatures);

    bool OK() const;                         // is feature sanity OK?

    void UpdateTimeStamps();

    virtual int GetEditedInstance(bool geometry_change) const;

    virtual bool RemoveAttachmentsFromGM() { return true; }
    virtual bool AddSavedAttachmentsToGM() { return true; }

    virtual QString GetDescription() const;
    virtual QString GetSpecDescription() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    prtFRigidBodyNode* DeepCopy() const
    {
        return (prtFRigidBodyNode*)(this->ftrFeature::DeepCopy());
    }


    // Variables.  MUST be declared const since they're public

protected:

private:
    void RemoveAttr(bool deleteFromIntermediateGMs);

    bool              _ok;
    gslDotCOW         dot; // 608
    int _nodeLabel;
    QString _instanceName;

public:

    // Messaging/Database interface
    prtFRigidBodyNode(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#include <ftrAccessor.h>
typedef ftrAccessor<prtFRigidBodyNode> prtFRigidBodyPointAC;

#endif  // #ifdef prtFRigidBodyNode_h