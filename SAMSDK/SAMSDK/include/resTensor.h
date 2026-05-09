#ifndef resTensor_h
#define resTensor_h

// Begin local includes
#include <resField.h>
#include <resHolder.h>
#include <resQuaternion.h>
#include <resFieldFrameShortcut.h>
#include <cowCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations
template <class T> class resScalar;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class resTensor : public resField
{
    typedef cowCOW< resQuaternion<T>, cowVirtual< resQuaternion<T> > > quatCOW;
public:
    virtual ~resTensor();

    const resQuaternion<T>& ConstPrinToGlobalQuat() const;
    const resQuaternion<T>& ConstGlobalToLocalQuat() const;

    // Returns number of prin values for this tensor
    int NumPrincipalValues() const { return numPrinValues; }

    // Returns number of components
    int NumComponents() const { return numCompValues; }

    bool AsPrincipal() const { return asPrincipal; }

    // This forces a change in the FD::width parameter
    void SetAsPrincipal(bool asPrin);

    // Direct invariant access
    virtual resScalar<T>* MaxPrincipal() const = 0;
    virtual resScalar<T>* MidPrincipal() const = 0;
    virtual resScalar<T>* MinPrincipal() const = 0;
    virtual resScalar<T>* MaxInPlanePrincipal() const = 0;
    virtual resScalar<T>* MinInPlanePrincipal() const = 0;
    virtual resScalar<T>* OutOfPlanePrincipal() const = 0;

    // Computed invariant access
    virtual resScalar<T>* Mises() const = 0;
    virtual resScalar<T>* Tresca() const = 0;
    virtual resScalar<T>* Pressure(
        bool needComplexOperation = false,
        resComplexDisplayEnm complexDisplay = res_COMPLEX_MAGNITUDE,
        float phaseAngle = 0.0
    ) const = 0;
    virtual resScalar<T>* Inv3() const = 0;

    T ComplexFromRealImaginary(
        resComplexDisplayEnm complexDisplay,
        float phaseAngle,
        T Re,
        T Im
    ) const;

    // Computed component access
    virtual resScalar<T>* Comp(const QString& compLabel) const = 0;

    // Returns new tensor object in principal value form.  If the current
    // object is already in principal form, "this" is returned
    virtual resTensor<T>* ComputePrincipalValues() const = 0;
    // Returns new tensor in component form.  If the current object is
    // already in component form, "this" is returned
    virtual resTensor<T>* ComputeComponents() const = 0;

    T& Get(int dataIndex, int compIndex) { return fieldData.Get(dataIndex, compIndex); }
    T* Get(int dataIndex) { return fieldData.Get(dataIndex); }
    T ConstGet(int dataIndex, int compIndex) const { return fieldData.ConstGet(dataIndex, compIndex); }
    const T* ConstGet(int dataIndex) const { return fieldData.ConstGet(dataIndex); }

    T& Get2(int dataIndex, int compIndex) { return fieldData.Get(dataIndex + ConstFieldDescription().Length(), compIndex); }
    T* Get2(int dataIndex) { return fieldData.Get(dataIndex + ConstFieldDescription().Length()); }
    T ConstGet2(int dataIndex, int compIndex) const { return fieldData.ConstGet(dataIndex + ConstFieldDescription().Length(), compIndex); }
    const T* ConstGet2(int dataIndex) const { return fieldData.ConstGet(dataIndex + ConstFieldDescription().Length()); }

    resQuaternion<T>& PrinToGlobalQuat();
    resQuaternion<T>& GlobalToLocalQuat();

    virtual void Allocate() = 0;

    void SetInitialize(T initValue) { initialize = initValue; }
    T Initialize() const { return initialize; }

    void SetPrinToGlobalQuat(resQuaternion<T>* quat);
    virtual void SetGlobalToLocalQuat(resQuaternion<T>* quat) = 0;
    void SetPrinToGlobalQuat(const resQuaternion<T>& quat);
    virtual void SetGlobalToLocalQuat(const resQuaternion<T>& quat) = 0;

    void SetFrame(const resFieldFrameShortcut& fr) { frame = fr; }

    void SetTensor(resHolder<T> fieldData);
    inline const resHolder<T>& ConstTensor() const;

    virtual resField* Copy() const;
    virtual void SetOrientation(const resField& orientation);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    resTensor(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual resTensor<T>* operator+(const resTensor<T>& rhs) const = 0;
    virtual resTensor<T>* operator-(const resTensor<T>& rhs) const = 0;
    virtual resTensor<T>* operator/(const resScalar<T>& rhs) const = 0;

    virtual resTensor<T>* operator+(const T rhs) const = 0;
    virtual resTensor<T>* operator-(const T rhs) const = 0;
    virtual resTensor<T>* operator*(const T rhs) const = 0;
    virtual resTensor<T>* operator/(const T rhs) const = 0;

    virtual resField* UnaryOperation(T(*opPtr) (T), QString opLabel) const = 0;
    virtual resField* opPower(float exponent) const = 0;

    virtual resField* ComplexAtPhase(float phaseAngle) const = 0;

    virtual resField* GetTransformed(const resDatumOrientation& cSys) const;

protected:
    resTensor(const resFieldDescriptionShortcut& desc,
        resHolder<T> fieldData,
        int numPrinValues,
        int numCompValues,
        int order,
        bool asPrincipal);

    resTensor(const resFieldDescriptionShortcut& desc,
        int numPrinValues,
        int numCompValues,
        int order,
        bool asPrincipal);

    resTensor(resFieldDescription* desc,
        resHolder<T> fieldData,
        int numPrinValues,
        int numCompValues,
        int order,
        bool asPrincipal);

    resTensor(resFieldDescription* desc,
        int numPrinValues,
        int numCompValues,
        int order,
        bool asPrincipal);

    resTensor();

    resTensor(const resTensor<T>& copy);

    void BaseTensorCopy(const resTensor<T>&);

    resHolder<T> Tensor();

    int numPrinValues; // 80, 20
    int numCompValues; // 84, 21
    int order; // 88, 22
    resFieldFrameShortcut frame; // 96

    resHolder<T> fieldData; // 128

    virtual resScalar<T>* Comp(resComponentEnm comp, resFieldDescription* fieldDesc) const = 0;
    quatCOW globalToLocalQuat; // 144
    quatCOW prinToGlobalQuat; // 160
    T initialize; // 176
    void SetInitialize();

private:
    // Private to force access through SetAsPrincipal
    bool asPrincipal; // 180 ? 184

    clsUid m_ClsUid;
};

template <class T>
inline const resHolder<T>&
resTensor<T>::ConstTensor() const
{
    return fieldData;
}

#define RESTENSOR_DECL(TYPE,NAME)\
typedef resTensor<TYPE> NAME;

#endif // #ifndef resTensor_h