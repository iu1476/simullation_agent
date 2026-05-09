#ifndef resQuaternion3d_T
#define resQuaternion3d_T

#include <resQuaternion3d.h>
#include <resTypeTable.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>

#include <resQuaternion.T>

template <class T>
resQuaternion3d<T>::resQuaternion3d(const resFieldDescriptionShortcut& description)
    : resQuaternion<T>::resQuaternion(description,0)
{
    // todo
}

template <class T>
resQuaternion3d<T>::resQuaternion3d(
    const resFieldDescriptionShortcut& description,
    resHolder<T> vectorData
)
    : resQuaternion<T>::resQuaternion(description, vectorData,4)
{
    // todo
}

template <class T>
resQuaternion3d<T>::resQuaternion3d(resFieldDescription* description)
    : resQuaternion<T>::resQuaternion(description,0)
{
    // todo
}

template <class T>
resQuaternion3d<T>::resQuaternion3d(
    resFieldDescription* description,
    resHolder<T> vectorData
)
    : resQuaternion<T>::resQuaternion(description, vectorData,4)
{
    // todo;
}

template <class T>
resQuaternion3d<T>::resQuaternion3d()
    : resQuaternion<T>::resQuaternion()
{
    // todo
}

template <class T>
resQuaternion3d<T>::resQuaternion3d(const resQuaternion3d<T>& copy)
    : resQuaternion<T>::resQuaternion(copy)
{
    // todo
}

template <class T>
resQuaternion3d<T>::~resQuaternion3d()
{
    // todo
}

template <class T>
resQuaternion3d<T>& resQuaternion3d<T>::operator=(const resQuaternion3d<T>& rhs)
{
    // todo
    return *this;
}

template <class T>
void resQuaternion3d<T>::Allocate()
{
    // todo

}
template <class T>
resVector<T>* resQuaternion3d<T>::ToVector(const resFieldDescription& newDesc) const
{
    // todo
    return 0;

}
template <class T>
resField* resQuaternion3d<T>::Copy() const
{
    return new resQuaternion3d<T>(*this);
}

// Database interface
template <class T>
void* resQuaternion3d<T>::Ctor(clsReadVisitor& rv)
{
    return new resQuaternion3d<T>(rv);
}

template <class T>
resQuaternion3d<T>::resQuaternion3d(const clsReadVisitor& rv)
    : resQuaternion<T>::resQuaternion(CLS_READ_BASE(rv))
{
    // todo
}

template <class T>
void resQuaternion3d<T>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, resQuaternion<T>::resQuaternion);
    // todo
}

template <class T>
void resQuaternion3d<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // todo
}
#endif // #ifndef resQuaternion3d_h