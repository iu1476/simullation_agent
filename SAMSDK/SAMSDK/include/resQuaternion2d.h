#ifndef resQuaternion2d_h
#define resQuaternion2d_h

// Begin local includes
#include <resQuaternion.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class resQuaternion2d : public resQuaternion<T>
{
public:
     resQuaternion2d( const resFieldDescriptionShortcut& desc );
     resQuaternion2d( const resFieldDescriptionShortcut& desc,
		       resHolder<T> fieldData );

     resQuaternion2d( resFieldDescription* desc );
     resQuaternion2d( resFieldDescription* desc,
		       resHolder<T> fieldData );

     resQuaternion2d();

     resQuaternion2d(const resQuaternion2d<T>& copy);

     ~resQuaternion2d();

     resQuaternion2d<T>& operator=( const resQuaternion2d<T>& );

     void Allocate();

     resVector<T>* ToVector( const resFieldDescription& newDesc ) const;

     virtual resField* Copy() const;

     virtual typTypeTag DynTypeId() const;
     static typTypeTag TypeId();

     // Database interface
     static void* Ctor(clsReadVisitor& rv);
     resQuaternion2d(const clsReadVisitor& rv);
     virtual void DBWrite(const clsWriteVisitor& wv) const;
     static void InitializeMetadata(clsClassRegistrar& reg);

private:
  clsUid m_ClsUid;
};

#define RESQUATERNION2D_DECL(TYPE, NAME)\
typedef resQuaternion2d<TYPE> NAME;

#endif // #ifndef resQuaternion2d_h
