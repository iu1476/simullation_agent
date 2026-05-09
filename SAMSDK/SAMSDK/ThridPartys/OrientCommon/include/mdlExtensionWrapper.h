#ifndef mdlExtensionWrapper_h
#define mdlExtensionWrapper_h

// Begin local includes
#include <mdlExtension.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

template <class Value>
class mdlExtensionWrapper : public mdlExtension
{
public:
    mdlExtensionWrapper(const Value& val);
    virtual ~mdlExtensionWrapper();

    virtual mdlExtension* Copy() const;
    virtual void NewUid();

    mdlExtension& GetValue();
    const mdlExtension& ConstGetValue() const;

    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;

    static void* Ctor( clsReadVisitor& rv );
    mdlExtensionWrapper( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:
    Value extension;

private:
    clsUid m_ClsUid;
};

#define MDLEXTENSION_WRAPPER_IMPL(VALUE,NAME) \
template <>\
typTypeTag mdlExtensionWrapper<VALUE>::TypeId() { return TYP_TIX_ ## NAME; }\
template <>\
typTypeTag mdlExtensionWrapper<VALUE>::DynTypeId() const\
{\
     return mdlExtensionWrapper<VALUE>::TypeId(); \
}\
template class mdlExtensionWrapper<VALUE>;

#define MDLEXTENSION_WRAPPER_DECL(VALUE,NAME) \
typedef mdlExtensionWrapper<VALUE> NAME;
#endif
