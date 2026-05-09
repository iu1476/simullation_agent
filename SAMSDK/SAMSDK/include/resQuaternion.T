#ifndef resQuaternion_T
#define resQuaternion_T

#include <resQuaternion.h>

template <class T>
resQuaternion<T>::~resQuaternion()
{

}

template <class T>
void resQuaternion<T>::SetQuaternion(resHolder<T> quat)
{
    // todo
}

template <class T>
resField* resQuaternion<T>::Copy() const
{
    return 0;
}

template <class T>
void* resQuaternion<T>::Ctor(clsReadVisitor& rv)
{
    return 0;
}

template <class T>
void resQuaternion<T>::Dtor(clsIntCOW* cow)
{
    // todo
}

template <class T>
resQuaternion<T>::resQuaternion(const clsReadVisitor& rv)
{
    // todo
}

template <class T>
void resQuaternion<T>::DBWrite(const clsWriteVisitor& wv) const
{
    // todo
}

template <class T>
void resQuaternion<T>::InitializeMetadata(clsClassRegistrar& reg)
{
    // todo
}

template <class T>
bool resQuaternion<T>::operator== (const resQuaternion<T>& rhs) const
{
    // todo
    return true;
}

template <class T>
bool resQuaternion<T>::operator== (const odiKFieldData& rhs) const
{
    // todo
    return true;
}


template <class T>
resField* resQuaternion<T>::UnaryNegative() const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::opAbs() const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::opAmplitude() const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::opPhase() const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::opReal() const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::opImag() const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::opPower(float exponent) const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::UnaryOperation(T(*fPtr) (T), QString opLabel) const
{
    // todo
    return 0;
}

template <class T>
resField* resQuaternion<T>::ComplexAtPhase(float phaseAngle) const
{
    // todo
    return 0;
}

template <class T>
resQuaternion<T>::resQuaternion(
    const resFieldDescriptionShortcut& desc,
    int numCompValues
)
{
    // todo
}


template <class T>
resQuaternion<T>::resQuaternion(
    const resFieldDescriptionShortcut& desc,
    resHolder<T> fieldData,
    int numCompValues
)
{
    // todo
}

template <class T>
resQuaternion<T>::resQuaternion(
    resFieldDescription* desc,
    int numCompValues
)
{
    // todo
}

template <class T>
resQuaternion<T>::resQuaternion(
    resFieldDescription* desc,
    resHolder<T> fieldData,
    int numCompValues
)
{
    // todo
}

template <class T>
resQuaternion<T>::resQuaternion()
{
    // todo
}

template <class T>
resQuaternion<T>::resQuaternion(const resQuaternion<T>& copy)
{
    // todo
}

template <class T>
void resQuaternion<T>::BaseQuaternionCopy(const resQuaternion<T>&)
{
    // todo
}

template <class T>
void resQuaternion<T>::SetInitialize()
{
    // todo
}
#endif // #ifndef resQuaternion_h