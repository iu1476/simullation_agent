#ifndef resLoadBC_h
#define resLoadBC_h

// Begin local includes
#include <resLoadBCBase.h>
#include <resHolder.h>

#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

template <class T>
class resLoadBC : public resLoadBCBase
{
public:
    resLoadBC(const resLoadBCDescriptionShortcut& desc);
    resLoadBC(const resLoadBCDescriptionShortcut& desc, resHolder<T> lbcData);

    ~resLoadBC();

    void Allocate();

    T& Get(const int row, const int column);
    T ConstGet(const int row, const int column) const;
    T* Get(const int row);

    void SetData(resHolder<T> data);

    virtual resLoadBCBase* Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB interface
    static void* Ctor(clsReadVisitor& rv);
    resLoadBC(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    resHolder<T> lbcData;
    T initialize;
    void SetInitialize();

    clsUid m_ClsUid;
};

#define RESLOADBC_DECL(TYPE, NAME)\
typedef resLoadBC<TYPE> NAME;

#endif