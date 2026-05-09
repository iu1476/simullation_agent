/*   -*- mode: c++ -*-   */
#ifndef rgnCRegion_h
#define rgnCRegion_h


// Includes

//
// Begin local includes
#include <clsUid.h>
#include <cowCOW.h>
#include <cowListString.h>
#include <clsIntCOW.h>
#include <clsxpListString.h>
#include <rgnCSetDataShortcut.h>
#include <rgnCSetType.h>
#include <rgnCSpaceDimBits.h>

//
// Forward declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Region class containing minimum data to be accessed from GUI. The same
// data (space, internal, setTypeBits) exists in rgnF_Set as well.
//
class rgnCRegion
{
public:

    ///
    // Constructs rgnC_Region object.
    //
    rgnCRegion();

    ///
    // Constructs rgnC_Region object.
    //
    // setName   - in - Name of the set.
    // ownerName - in - Name of the owner.
    // spaceMask - in - Space type of the region.
    // typeMask  - in - Type of region.
    // qInternal - in - Flag to indicate if it is internal region.
    //
    rgnCRegion(const QString& setName,
        const QString& ownerName = "",
        rgnCSpaceBits      spaceMask = rgnC_UNKNOWN_SPACE,
        rgnCSetTypeBits    typeMask = rgnC_UNKNOWN_SET_TYPE,
        bool                qInternal = false);

    ///
    // Constructs rgnC_Region object.
    //
    // setName   - in - Name of the set.
    // ownerName - in - Name of the owner.
    // spaceMask - in - Space type of the region.
    // typeMask  - in - Type of region.
    // qInternal - in - Flag to indicate if it is internal region.
    //
    rgnCRegion(const QString& setName,
        const cowListString& ownerNames,
        rgnCSpaceBits          spaceMask = rgnC_UNKNOWN_SPACE,
        rgnCSetTypeBits        typeMask = rgnC_UNKNOWN_SET_TYPE,
        bool                    qInternal = false);

    ///
    // Constructs rgnC_Region object.
    //
    // setDataShortcut - in - Reference to the data short cut.
    //
    rgnCRegion(const rgnCSetDataShortcut& setDataShortcut);

    ///
    // Destructs rgnC_Region.
    //
    virtual ~rgnCRegion();

    ///
    // Copies and return a new rgnC_Region object.
    //
    rgnCRegion* Copy() const;

    ///
    // Returns the name of the region.
    //
    const QString& Name() const
    {
        return name;

    } // Name


    // Sets the name of the region
    void SetRegionName(const QString& rgnName)
    {
        name = rgnName;

    }
    ///
    // Returns the full name of the region.
    //
    // NOTE:
    //    For an instanced set, yields "<instance name>.<set name>"
    //
    QString FullName() const;

    ///
    // Returns the space associated with the region.
    //
    rgnCSpaceBits Space() const
    {
        return _space;

    } // Space

    ///
    // Returns the type mask.
    //
    rgnCSetTypeBits TypeBits() const
    {
        return _setTypeBits;

    } // TypeBits

    // Adds skin identifier to the set
    void SetSkinRegion()
    {
        _setTypeBits |= rgnC_SKIN_SET_TYPE;
    }

    // Adds stringer identifier to the set
    void SetStringerRegion()
    {
        _setTypeBits |= rgnC_STRINGER_SET_TYPE;
    }

    ///
    // Checks if the region contains geometry.
    //
    bool ContainsGeometry() const
    {
        return _setTypeBits & rgnC_GEOMETRY_SET_TYPE;

    } // ContainsGeometry

    ///
    // Checks if the region contains nodes.
    //
    bool ContainsNodes() const
    {
        return _setTypeBits & rgnC_NODE_SET_TYPE;

    } // ContainsNodes

    ///
    // Checks if the region contains elements.
    //
    bool ContainsElements() const
    {
        return _setTypeBits & rgnC_ELEMENT_SET_TYPE;

    } // ContainsElements

    ///
    // Checks if the region contains only geometry.
    //
    bool ContainsOnlyGeometry() const
    {
        return  ContainsGeometry() && !ContainsNodes() && !ContainsElements();

    } // ContainsOnlyGeometry

    ///
    // Checks if the region contains only nodes.
    //
    bool ContainsOnlyNodes() const
    {
        return ContainsNodes() && !ContainsGeometry() && !ContainsElements();

    } // ContainsOnlyNodes

    ///
    // Checks if the region contains only elements.
    //
    bool ContainsOnlyElements() const
    {
        return ContainsElements() && !ContainsGeometry() && !ContainsNodes();

    } // ContainsOnlyElements

    ///
    // Checks if the region is surface type region.
    //
    bool IsSurfaceRegion() const
    {
        return _setTypeBits & rgnC_SURF_SET_TYPE;

    } // IsSurfaceRegion

    ///
    // Checks if the region is skin type region.
    //
    bool IsSkinRegion() const
    {
        return _setTypeBits & rgnC_SKIN_SET_TYPE;

    } // IsSkinRegion

    ///
    // Checks if the region is stringer type region.
    //
    bool IsStringerRegion() const
    {
        return _setTypeBits & rgnC_STRINGER_SET_TYPE;

    } // IsSurfaceRegion

    ///
    // Checks if the region is set type region.
    //
    bool IsSetRegion() const
    {
        return !IsSurfaceRegion();

    } // IsSetRegion

    ///
    // Checks if the region is valid one.
    //
    // NOTE:
    //    Simplistic validity check (rgnK_Region::IsValid is more reliable)
    //
    bool IsValid() const
    {
        return _setTypeBits != rgnC_UNKNOWN_SET_TYPE;

    } // IsValid

    ///
    // Checks if the region is internal.
    //
    bool Internal() const
    {
        return internal;

    } // Internal

    ///
    // Returns the owner names.
    //
    const cowListString& OwnerNames() const
    {
        return _ownerNames;

    } // OwnerNames

    ///
    // Returns the owner names.
    //
    cowListString& OwnerNames()
    {
        return _ownerNames;

    } // OwnerNames

    ///
    // Returns the reference to the set data short cut.
    //
    const rgnCSetDataShortcut& SetDataShortcut() const
    {
        return setData;

    } // SetDataShortcut

    ///
    // Clears the set data short cut.
    //
    void ClearSetData()
    {
        setData = rgnCSetDataShortcut();

    } // ClearSetData

    ///
    // Returns reference to the set data.
    //
    const rgnCSetData& ConstSet() const;

    ///
    // Compares the set name and the owner names.
    //
    bool CompareNames(const rgnCRegion& region) const
    {
        return (name == region.name && _ownerNames == region._ownerNames);

    } // CompareNames

public:
    //---------------------------------------------------------------------
    // Operator methods.
    //---------------------------------------------------------------------

    ///
    // Equality operator.
    //
    // region - in - Reference to a region.
    //
    bool operator==(const rgnCRegion& region) const;

    ///
    // Inequality operator.
    //
    // region - in - Reference to a region.
    //
    bool operator!=(const rgnCRegion&) const;
    public:
        //---------------------------------------------------------------------
        // Runtime type defintion methods.
        //---------------------------------------------------------------------

        ///
        // Returns dynamic type identifier.
        //
        virtual typTypeTag DynTypeId() const;

        ///
        // Returns the type identifier of the class.
        //
        static typTypeTag TypeId();


public:
    //---------------------------------------------------------------------
    // Database related methods
    //---------------------------------------------------------------------

    ///
    // Constructor used during database read.
    //
    // readVisitor - in - Reference to the read visitor.
    //
    rgnCRegion(const clsReadVisitor& readVisitor);

    ///
    // Writes the tracking data using the write visitor.
    //
    // writeVisitor - in - Reference to the write visitor.
    //
    virtual void DBWrite(const clsWriteVisitor& writeVisitor) const;

    ///
    // Initializes the meta data for database operations.
    //
    // classRegistrar - Reference to the class registrar.
    //
    static void InitializeMetadata(clsClassRegistrar& classRegistrar);

    ///
    // Constructor used during database read for COW.
    //
    // readVisitor - in - Reference to the read visitor.
    //
    static void* Ctor(clsReadVisitor& readVisitor);

    ///
    // Destructor used during database read for COW.
    //
    // pIntCOW - in - Pointer to the cow object to be destroyed.
    //
    static void CowDtor(clsIntCOW* pIntCOW);

private:
    //---------------------------------------------------------------------
    // Persistent Data.
    //---------------------------------------------------------------------

    ///
    // Name of the set
    //
    QString name; // 8, 1; 16, 2

    ///
    // Flag to indicate if it is internal set.
    //
    bool internal; // 24

    ///
    // Set data short cut.
    //
    rgnCSetDataShortcut setData; // 32

    //
    // First name is name of primary object on which it was created. Second
    // name exists if the set was instanced in another primary obejct. It
    // will be name of this other primary object.
    //
    clsxpListString _ownerNames; // 64

    ///
    // Space mask.
    //
    rgnCSpaceBits _space; // 104, 26

    ///
    // Type mask.
    //
    rgnCSetTypeBits _setTypeBits; // 108, 27

private:
    //---------------------------------------------------------------------
    // Data for database operations.
    //---------------------------------------------------------------------

    clsUid m_ClsUid; // 112

}; // Class rgnC_Region

COWCOW2_DECL(rgnCRegion, cowVirtual);

#endif // #rgnCRegion_h