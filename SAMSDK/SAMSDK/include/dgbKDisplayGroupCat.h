/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupCat_h
#define dgbKDisplayGroupCat_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <expEnums.h>
#include <omuPrimType.h>

#include <cowMap.h>
#include <cowListString.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuPrimList;
class dgbKDisplayGroup;
class expLeaf;

// Catalog type defs
typedef dgbKDisplayGroup* dgbKDisplayGroupPtr;
COWMAP_ITER_DECL(QString, dgbKDisplayGroupPtr, dgbKDisplayGroupMap);

//
// SECTION: Class definition
//

class dgbKDisplayGroupCat : public omiSingleton<dgbKDisplayGroupCat>
{
    friend class omiSingleton<dgbKDisplayGroupCat>;

public:
    ~dgbKDisplayGroupCat();

    // Create Display Group.
    dgbKDisplayGroup* Create(
        const QString& groupName,
        dgbKDisplayGroup* group,
        bool userDef,
        bool sysDef
    );

    dgbKDisplayGroup* Create(
        const QString& groupName,
        expLeaf*,
        bool userDef,
        bool sysDef
    );

    // Clear all dg of a particular type
    void Clear(omuObjectToDisplayTypeEnm type);

    //
    // Get a display group by name
    dgbKDisplayGroup* Retrieve(const QString& groupName);
    const dgbKDisplayGroup* ConstGet(const QString& groupName) const;

    // Delete a Display Group
    bool Delete(const QString& groupName);

    // Rename a display group
    void Rename(const QString& oldGroupName, const QString& newGroupName);

    // Check for membership of group
    bool IsMember(const QString& groupName)
    {
        return map.IsMember(groupName);
    }

    // Return characteristics of catalog
    uint Size() const { return map.Size(); }
    cowListString Keys(expDgTypeEnm dgType);

    omuPrimitive* Summary(expDgTypeEnm dgType) const;

private:
    dgbKDisplayGroupMap map;

    // Hide this
    dgbKDisplayGroupCat();

    //
    // Update the display group and any dependent display groups.
    bool Update(
        const QString& groupName,
        dgbKDisplayGroup* group,
        bool userDef,
        bool sysDef
    );
};

#endif // #ifdef dgbKDisplayGroupCat_h