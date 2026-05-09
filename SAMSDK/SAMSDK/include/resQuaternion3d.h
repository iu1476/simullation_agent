#ifndef resQuaternion3d_h
#define resQuaternion3d_h

// Begin local includes
#include <resQuaternion.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class resQuaternion3d : public resQuaternion<T>
{
public:
     resQuaternion3d( const resFieldDescriptionShortcut& desc );
     resQuaternion3d( const resFieldDescriptionShortcut& desc,
		       resHolder<T> fieldData );

     resQuaternion3d( resFieldDescription* desc );
     resQuaternion3d( resFieldDescription* desc,
		       resHolder<T> fieldData );

     resQuaternion3d();
     resQuaternion3d(const resQuaternion3d<T>& copy);

     ~resQuaternion3d();

     resQuaternion3d<T>& operator=( const resQuaternion3d<T>& );

     void Allocate();

     resVector<T>* ToVector( const resFieldDescription& newDesc ) const;

     virtual resField* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

     // Database interface
     static void* Ctor(clsReadVisitor& rv);
     resQuaternion3d(const clsReadVisitor& rv);
     virtual void DBWrite(const clsWriteVisitor& wv) const;
     static void InitializeMetadata(clsClassRegistrar& reg);

private:
  clsUid m_ClsUid;
};

#define RESQUATERNION3D_DECL(TYPE, NAME)\
typedef resQuaternion3d<TYPE> NAME;

#endif // #ifndef resQuaternion3d_h
