#ifndef clsSimpleArrayPrim_h
#define clsSimpleArrayPrim_h

// Begin local includes

#include <typTypeTag.h>
#include <clsPC.h>
#include <clsUid.h>
#include <clsAgentListPrim.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class V>
class clsSimpleArrayPrim : public clsPC
{
public:
    clsSimpleArrayPrim(int columns = 1);
    clsSimpleArrayPrim(const clsSimpleArrayPrim<V>& source);

    // These constructors are intended for objects that are temporarily
    // created for persistence. The have their UID stored in the owner.
    clsSimpleArrayPrim(const clsUid& externalUid, int columns = 1);
    clsSimpleArrayPrim(const clsUid& externalUid, const clsSimpleArrayPrim<V>& source);

    clsSimpleArrayPrim(const clsReadVisitor& rv, clsUid* externalUid = 0);

    virtual ~clsSimpleArrayPrim();

    clsSimpleArrayPrim<V>& operator= (const clsSimpleArrayPrim<V>& source);

    virtual void DBWrite(const clsWriteVisitor& rv) const;

    virtual typTypeTag DynTypeId() const;
    static  typTypeTag TypeId();
    static  void* Ctor(clsReadVisitor& rv);

    virtual void Flush(void) const;
    virtual void Detach();

    bool Snap(void) const;

    void Seek(int pos);

    int Size() const;
    inline int Columns() const { return m_Columns; };

    void Write(const V* data, int len);
    int Read(V* data, int len);

protected:

    typedef clsSimpleArrayPrim<V> MyClass;

    clsAgentListPrim<V>* m_Agent; // 24, 3

    int m_Cursor; // 32, 8
    int m_Columns; // 36, 9

    clsUid m_ClsUid; // 40, 5
    clsUid* m_ExternalUid; // 48, 6

    bool m_dirty;
};

#define CLS_SIMPLE_ARRAYPRIM_DECL(TYPE, NAME)\
typedef clsSimpleArrayPrim<TYPE> NAME;

#define CLS_ATTR_SIMPLE_ARRAYPRIM(MEMBER,CLASS,COLTYPE) CLS_ATTR_COLOBJ(MEMBER,CLASS,COLTYPE)
#define CLS_ATTR_SIMPLE_ARRAYPRIM_I(MEMBER,CLASS,COLTYPE) CLS_ATTR_COLOBJ_I(MEMBER,CLASS,COLTYPE)

#endif