/*   -*- mode: c++ -*-   */
#ifndef odmKeyRef_h
#define odmKeyRef_h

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
class odmKey;

//
// SECTION: Class definition
//

class odmKeyRef
{
public:
    odmKeyRef();
    odmKeyRef(odmKey* key); //adopts the key 
    odmKeyRef(const odmKeyRef&);
    virtual ~odmKeyRef();

    odmKeyRef& operator=(const odmKeyRef&);

    int Compare(const odmKeyRef& rhs) const;

    const odmKey* ConstKey() const { return m_keyPtr; }

    odmKey* MutableKey(); //Creates copy and drops current key

    bool IsNull() const { return m_keyPtr == 0; }
private:
    odmKey* m_keyPtr; // 8, 1
    void ReleaseKey();
};

template <class Key>
int BtreeCompare(const Key& key1, const Key& key2);

inline int BtreeCompare(const odmKeyRef& key1, const odmKeyRef& key2)
{
    return key2.Compare(key1);
}

#endif /* odmKeyRef_h */