#ifndef resQuaternion2d_T
#define resQuaternion2d_T

#include <resQuaternion2d.h>
#include <resTypeTable.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>

#include <resQuaternion.T>

template <class T>
resQuaternion2d<T>::resQuaternion2d(const resFieldDescriptionShortcut& description)
    : resQuaternion<T>::resQuaternion(description,0)
{
    // todo
}

template <class T>
resQuaternion2d<T>::resQuaternion2d(
    const resFieldDescriptionShortcut& description,
    resHolder<T> vectorData
)
    : resQuaternion<T>::resQuaternion(description, vectorData,2)
{
    // todo
}

template <class T>
resQuaternion2d<T>::resQuaternion2d(resFieldDescription* description)
    : resQuaternion<T>::resQuaternion(description,0)
{
    // todo
}

template <class T>
resQuaternion2d<T>::resQuaternion2d(
    resFieldDescription* description,
    resHolder<T> vectorData
)
    : resQuaternion<T>::resQuaternion(description, vectorData,2)
{
    // todo;
}

template <class T>
resQuaternion2d<T>::resQuaternion2d()
    : resQuaternion<T>::resQuaternion()
{
    // todo
}

template <class T>
resQuaternion2d<T>::resQuaternion2d(const resQuaternion2d<T>& copy)
    : resQuaternion<T>::resQuaternion(copy)
{
    // todo
}

template <class T>
resQuaternion2d<T>::~resQuaternion2d()
{
    // todo
}

template <class T>
resQuaternion2d<T>& resQuaternion2d<T>::operator=(const resQuaternion2d<T>& rhs)
{
    // todo
    return *this;
}

template <class T>
void resQuaternion2d<T>::Allocate()
{
    // todo

}
template <class T>
resVector<T>* resQuaternion2d<T>::ToVector(const resFieldDescription& newDesc) const
{
    // todo
    return 0;

}
template <class T>
resField* resQuaternion2d<T>::Copy() const
{
    return new resQuaternion2d<T>(*this);
}

// Database interface
template <class T>
void* resQuaternion2d<T>::Ctor(clsReadVisitor& rv)
{
    return new resQuaternion2d<T>(rv);
}

template <class T>
resQuaternion2d<T>::resQuaternion2d(const clsReadVisitor& rv)
    : resQuaternion<T>::resQuaternion(CLS_READ_BASE(rv))
{
    // todo
}

template <class T>
void resQuaternion2d<T>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, resQuaternion<T>::resQuaternion);
    // todo
}

template <class T>
void resQuaternion2d<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // todo
}
#endif // #ifndef resQuaternion2d_h