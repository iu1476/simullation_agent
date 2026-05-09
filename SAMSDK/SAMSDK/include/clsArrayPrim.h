#ifndef clsArrayPrim_h
#define clsArrayPrim_h

// Begin local includes
#include <typTypeTag.h>

#include <clsPTrie.h>

#include <cowCountedHld.h>

#include <clsPC.h>
#include <clsUid.h>
#include <clsAgentListPrim.h>

// End local includes

enum { CLS_LIST_PRIM_BUFFER_SIZE = 2048 };

template <class V>
class clsArrayPrimBuffer;

class clsReadVisitor;
class clsWriteVisitor;

template <class V>
class clsArrayPrimBufferImpl
{
    friend class clsArrayPrimBuffer<V>;

private:
    clsArrayPrimBufferImpl() : m_RefCount(1), m_Dirty(false) {};

    int m_RefCount;
    bool m_Dirty;

    V m_Data[CLS_LIST_PRIM_BUFFER_SIZE];
};

template <class V>
class clsArrayPrimBuffer
{
public:
    clsArrayPrimBuffer() : m_Impl(new clsArrayPrimBufferImpl<V>) { };
    clsArrayPrimBuffer(const clsArrayPrimBuffer<V>& source);
    clsArrayPrimBuffer<V>& operator= (const clsArrayPrimBuffer<V>& source);
    ~clsArrayPrimBuffer();

    inline void MarkDirty() { m_Impl->m_Dirty = true; };
    inline void MarkClean() const { m_Impl->m_Dirty = false; };
    inline bool Dirty() const { return m_Impl->m_Dirty; };

    inline V* DataPtr() { return m_Impl->m_Data; };
    inline const V* ConstDataPtr() const { return m_Impl->m_Data; };

private:
    clsArrayPrimBufferImpl<V>* m_Impl; // 0, 0
};

template <class V>
class clsArrayPrim : public clsPC
{
public:
    clsArrayPrim();
    clsArrayPrim(const clsArrayPrim<V>& source);
    clsArrayPrim(const clsReadVisitor& rv);
    virtual ~clsArrayPrim();

    clsArrayPrim<V>& operator= (const clsArrayPrim<V>& source);

    virtual void DBWrite(const clsWriteVisitor& rv) const;
    void DBWriteBody(const clsWriteVisitor& rv) const;

    virtual typTypeTag DynTypeId() const;
    static  typTypeTag TypeId();
    static  void* Ctor(clsReadVisitor& rv);

    virtual void Flush() const;
    virtual void Detach();

    int Snap(void) const;

    int Size() const;

    void SetLength(int length);

    void Append(const V& item);
    void AppendBlock(const V* data, int len);

    const V& ConstGet(int index) const;

    V& Get(int index);

    void Release() const;

protected:

    typedef clsArrayPrim<V> MyClass;

    void Prune(int index);

    inline int PageIndex(int index) const { return index & ~(CLS_LIST_PRIM_BUFFER_SIZE - 1); };
    inline int PageOffset(int index) const { return index & (CLS_LIST_PRIM_BUFFER_SIZE - 1); };

    clsArrayPrimBuffer<V>* GetBuffer(int index);

    //cowCountedHld<omi_IntTable<clsArrayPrimBuffer<V> > > m_Map;
    cowCountedHld<clsPTrie<int, clsArrayPrimBuffer<V>, 1> > m_Map;

    clsAgentListPrim<V>* m_Agent; // 40, 5

    int m_Size; // 48, 12

    clsUid m_ClsUid; // 56
};

#define CLS_ARRAYPRIM_DECL(TYPE, NAME)\
typedef clsArrayPrim<TYPE> NAME;

#define CLS_ATTR_ARRAYPRIM(MEMBER,CLASS,COLTYPE) CLS_ATTR_COLOBJ(MEMBER,CLASS,COLTYPE)
#define CLS_ATTR_ARRAYPRIM_I(MEMBER,CLASS,COLTYPE) CLS_ATTR_COLOBJ_I(MEMBER,CLASS,COLTYPE)

#endif
