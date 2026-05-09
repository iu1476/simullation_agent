/* -*- mode: c++ -*- */
#ifndef rgnFPartSeedProp_h
#define rgnFPartSeedProp_h

//
// Includes
//

// Begin local includes

#include <rgnFPartProperty.h>
#include <caxEnum.h>
#include <caxMeshPropData.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class rgnFPartSeedProp : public rgnFPartProperty
{
public:

    // Constructor for GEOM set (heterogeneous)
    rgnFPartSeedProp(
        ftrFeatureList*,
        uint part_inst_id,
        double part_seed_size,
        double max_relative_sag,
        double min_elem_sz_factor,
        caxSeedStatus,
        caxPartPropKind property_kind = cax_PART_PROPERTY_SEED
    );

    // Operators
    rgnFPartSeedProp(const rgnFPartSeedProp&);
    rgnFPartSeedProp& operator=(const rgnFPartSeedProp&);

    ftrFeature* Copy() const;

    // Member functions

    virtual void AttachValue(gmlGeometricModel* container,
        uint part_inst_id);

    /////////////////////////////////////////////////////////////////
    // Messaging/database interface
    //

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    /*todo
    rgnFPartSeedProp* DeepCopy() const
    {
        return (rgnFPartSeedProp*)(this->rgnFPartProperty::DeepCopy());
    }
    */

private:

    double _part_seed_size;
    double _max_relative_sag;
    double _min_elem_sz_factor;
    caxSeedStatus _seed_status;


    /////////////////////////////////////////////////////////////////
    // Operators (hidden)

    bool operator==(const rgnFPartSeedProp&) const;
    bool operator!=(const rgnFPartSeedProp&) const;

public:

    // Messaging/Database interface
    rgnFPartSeedProp(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef rgnFPartSeedProp_h
