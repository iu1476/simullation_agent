/* -*- mode: c++ -*- */
#ifndef rgnKSetDictIntObj_h
#define rgnKSetDictIntObj_h

//
// Forward declarations
//
class rgnFSet;
class ftrFeatureList;

//
// Begin Local Includes
//
#include <cowListInt.h>
#include <ftrPrimaryObjShortcut.h>
#include <omuDictIntObjInst.h>
#include <rgnCSetType.h>

//
// Class definition.
//
class rgnKSetDictIntObj : public omuDictIntObjStrABC
{
public:

    ///
    // Constructs rgnKSetDictIntObj object.
    //
    // baseSC    - ???
    // primObjSC - Short cut to primary object.
    // type      - Region set type.
    //
    // NOTE: Type "rgnCNONE" implies show all sets.
    //
    rgnKSetDictIntObj(const omuShortcut& baseSC,
        const ftrPrimaryObjShortcut& primObjSC,
        rgnCSetType type_ = rgnC_NONE);

    ///
    // Constructs rgnKSetDictIntObj object.
    //
    // baseSC    - ???
    // primObjSC - Short cut to primary object.
    // instId    - Instance identifier.
    // partName  - Name of the part.
    // type      - Region set type.
    //
    // NOTE: Type "rgnCNONE" implies show all sets.
    //
    rgnKSetDictIntObj(const omuShortcut& baseSC,
        const ftrPrimaryObjShortcut& primObjSC,
        int                            instId,
        const QString& partName,
        rgnCSetType                   type_ = rgnC_NONE);

    ///
    // Destroys rgnKSetDicIntObj object.
    //
    ~rgnKSetDictIntObj();

    ///
    // Type name of the class.
    //
    static const char* TypeName();

    ///
    // Gets the length of the map.
    //
    int Length() const;

    ///
    // Gets the interface object for the given key.
    //
    // key - Key to fetch the interface object.
    //
    virtual omuPrimitive* Subscript(const QString& key) const;

    ///
    // Assign the given value to the given key.
    //
    // key   - Key to assign the given value.
    // value - Value to assign to the given key.
    //
    virtual int Assign(const QString& key,
        omuPrimitive* value);

    ///
    // Removes the value for the given key.
    //
    // key - Key to remove the entry from the dictionary.
    //
    virtual int Remove(const QString& key);

    ///
    // Returns the values from the dictionary
    //
    virtual omuPrimList* Values() const;

    ///
    // Returns the keys from the dictionary.
    //
    virtual cowListString Keys() const;

    ///
    // Checks if the given key is in the dictionary.
    //
    // key - Key to be verified in the dictionary.
    //
    virtual bool HasKey(const QString& key) const;

    ///
    // Changes the key in the dictionary.
    //
    // oldKey - Old key.
    // newKey - New key.
    //
    virtual omuPrimitive* ChangeKey(const QString& oldKey,
        const QString& newKey);

    ///
    // Gets the items (entries) from the dictionary.
    //
    virtual omuPrimList* Items() const;

    ///
    // Returns a summary of the items in the dictionary.
    //
    virtual omuPrimitive* Summary() const;

    ///
    // Returns summary of given entry with the given key.
    //
    // key - Key to identify the entry.
    // ndx - ???
    //
    virtual omuPrimitive* SummaryRow(const QString& key,
        int& ndx) const;

    ///
    // Process the delta query. ????
    //
    virtual bool ProcessDeltaQuery() const;

    ///
    // Copies the dictionary.
    //
    virtual omuPrimitive* Copy() const;

    ///
    // Constructs a command path based on the given input.
    //
    // path   - Path to the method.
    // method - Name of the method.
    // args   - Arguments to the method.
    //
    virtual QString CommandPath(const QString& path,
        const QString& method,
        omuArguments& args) const;

private:

    ///
    // Match the filter type.
    //
    // set  - Reference to the set.
    // type - Type of set.
    //
    bool MatchesFilterType(const rgnFSet& set,
        rgnCSetType     type) const;

    ////
    // Gets the set ids.
    //
    // flist - Feature list.
    //
    void GetIds(const ftrFeatureList& flist,
        cowListInt& ids) const;

    ////
    // Gets the set ids.
    //
    void GetIds(cowListInt& ids) const;

    ///
    // Gets the set from the primary object with the given identifier.
    //
    // primObj   - Primary object.
    // id        - Id of the set.
    // modelName - Name of the model.
    //
    const rgnFSet* GetSet(const ftrPrimaryObject& primObj,
        int                       id,
        const QString& modelName) const;

    ///
    // Gets the set from the primary object with the given identifier.
    //
    // primObj   - Primary object.
    // name      - Name of the set.
    // modelName - Name of the model.
    //
    const rgnFSet* GetSet(const ftrPrimaryObject& primObj,
        const QString& name,
        const QString& modelName) const;

private:
    ///
    // Shortcut to the primary object.
    //
    ftrPrimaryObjShortcut   accessor;

    ///
    // Instance identifier.
    //
    int                     _instId;

    ///
    // Instance part name.
    //
    QString              _inst_part_name;

    ///
    // Type of set.
    //
    rgnCSetType             type;

}; // Class rgnKSetDicIntObj

#endif  // #ifdef rgnKSetDictIntObj_h
