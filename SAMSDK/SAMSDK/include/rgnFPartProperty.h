/* -*- mode: c++ -*- */
#ifndef rgnFPartProperty_h
#define rgnFPartProperty_h

//
// Includes
//


// Begin local includes

#include <ftrFeature.h>
#include <rgnCTypes.h>
#include <bdoTypes.h>
#include <caxEnum.h>
#include <typTypeTag.h>
#include <clsUid.h>



class ftrFeatureList;
class gmlGeometricModel;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;




//
// Class definition
//

class rgnFPartProperty : public ftrFeature
{
public:

    rgnFPartProperty(
        ftrFeatureList*,                  	// Feature list
        uint part_inst_id,                    // ID of PI to which property belongs
        caxPartPropKind property_kind);


    rgnFPartProperty(const rgnFPartProperty&);
    rgnFPartProperty& operator= (const rgnFPartProperty&);

    // Does this feature occlude another feature (which one?)
    virtual bool IsOccludeProp(typTypeTag& occludedType) const;

    // Member functions

    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    void UpdateTimeStamps();

    bool Regenerate(ftrFeatureList*);

    virtual void AttachValue(gmlGeometricModel*, uint part_inst_id) = 0;

    virtual int GetEditedInstance(bool geometry_change)const;
    // Query methods

    uint GetPartInstance() const { return _part_inst_id; }
    bool OK() const { return  true; }

    virtual bool EditableInLockedList() const;

    virtual bool IsDetachable() const { return true; }

    /////////////////////////////////////////////////////////////////
    // Messaging/database interface
    //

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    /* todo
    rgnFPartProperty* DeepCopy() const
    {
        return (rgnFPartProperty*)(this->ftrFeature::DeepCopy());
    }
    */


protected:

    uint _part_inst_id;
    caxPartPropKind _part_prop_kind;

    /////////////////////////////////////////////////////////////////
    // Operators (hidden)

    bool operator==(const rgnFPartProperty&) const;
    bool operator!=(const rgnFPartProperty&) const;

public:

    // Messaging/Database interface
    rgnFPartProperty(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef rgnFPartProperty_h