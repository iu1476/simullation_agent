/*   -*- mode: c++ -*-   */
#ifndef odmCategoryRef_h
#define odmCategoryRef_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <omiBtree.h>

//
// SECTION: Forward declarations
//
class odmCategoryRef;
class odmCategoryKey;
class odmCategory;

OMIBTREE_DECL(odmCategoryKey, odmCategoryRef, odmCategoryTree);
//
// SECTION: Class definition
//

class odmCategoryRef
{
public:
    odmCategoryRef();
    odmCategoryRef(odmCategory* cat); //adopts the category 
    odmCategoryRef(const odmCategoryRef&);
    virtual ~odmCategoryRef();

    odmCategoryRef& operator=(const odmCategoryRef&);
    bool operator==(const odmCategoryRef& rhs) const;
    bool operator!=(const odmCategoryRef& rhs) const
    {
        return  !(*this == rhs);
    }

    const odmCategory* ConstCategory() const { return m_categoryPtr; }
    odmCategory* Category() { return m_categoryPtr; }

    bool IsNull() const { return m_categoryPtr == 0; }
private:
    odmCategory* m_categoryPtr; // 8, 1
    void ReleaseCategory();
};


#endif /* odmCategoryRef_h */