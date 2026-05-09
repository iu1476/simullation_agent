#ifndef resQuaternion_h
#define resQuaternion_h

// Begin local includes
#include <resField.h>
#include <resHolder.h>
#include <cowCOW.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
template <class T> class resVector;
template <class T> class resTensor;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class resQuaternion : public resField
{
    friend class resTensor<T>;
public:
    virtual ~resQuaternion();

    int Dimension() const { return numCompValues; }

    virtual resVector<T>* ToVector(const resFieldDescription& newDesc) const = 0;

    T& Get(int rowIndex, int columnIndex) { return fieldData.Get(rowIndex, columnIndex); }
    T* Get(int rowIndex) { return fieldData.Get(rowIndex); }
    T ConstGet(int rowIndex, int columnIndex) const { return fieldData.ConstGet(rowIndex, columnIndex); }
    const T* ConstGet(int rowIndex) const { return fieldData.ConstGet(rowIndex); }

    T& Get2(int rowIndex, int columnIndex) { return fieldData.Get(rowIndex + ConstFieldDescription().Length(), columnIndex); }
    T* Get2(int rowIndex) { return fieldData.Get(rowIndex + ConstFieldDescription().Length()); }
    T ConstGet2(int rowIndex, int columnIndex) const { return fieldData.ConstGet(rowIndex + ConstFieldDescription().Length(), columnIndex); }
    const T* ConstGet2(int rowIndex) const { return fieldData.ConstGet(rowIndex + ConstFieldDescription().Length()); }

    inline const resHolder<T>& ConstQuaternion() const;

    virtual void Allocate() = 0;

    void SetInitialize(T initValue) { initialize = initValue; }

    void SetQuaternion(resHolder<T> quat);

    virtual resField* Copy() const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    static void  Dtor(clsIntCOW* cow);
    resQuaternion(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual bool operator== (const resQuaternion<T>& rhs) const;
    virtual bool operator== (const odiKFieldData& rhs) const;

    resField* UnaryNegative() const;
    resField* opAbs() const;
    resField* opAmplitude() const;
    resField* opPhase() const;
    resField* opReal() const;
    resField* opImag() const;
    resField* opPower(float exponent) const;
    resField* UnaryOperation(T(*fPtr) (T), QString opLabel) const;

    resField* ComplexAtPhase(float phaseAngle) const;

protected:
    resQuaternion(const resFieldDescriptionShortcut& desc,
        int numCompValues);

    resQuaternion(const resFieldDescriptionShortcut& desc,
        resHolder<T> fieldData,
        int numCompValues);

    resQuaternion(resFieldDescription* desc,
        int numCompValues);

    resQuaternion(resFieldDescription* desc,
        resHolder<T> fieldData,
        int numCompValues);

    resQuaternion();

    resQuaternion(const resQuaternion<T>& copy);

    void  BaseQuaternionCopy(const resQuaternion<T>&);

    int numCompValues;

    resHolder<T> fieldData;
    T initialize;

    void SetInitialize();

private:
    clsUid m_ClsUid;
};

template <class T>
inline const resHolder<T>& resQuaternion<T>::ConstQuaternion() const
{
    return fieldData;
}

#define RESQUATERNION_DECL(TYPE, NAME)\
typedef resQuaternion<TYPE> NAME;

#endif // #ifndef resQuaternion_h