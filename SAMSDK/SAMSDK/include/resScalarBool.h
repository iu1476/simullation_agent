#ifndef resScalarBool_h
#define resScalarBool_h

// Begin local includes
#include <resField.h> 
#include <resHolder.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <cowCOW.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;



class resScalarBool : public resField
{
public:
    resScalarBool(const resFieldDescriptionShortcut& description);
    resScalarBool(const resFieldDescriptionShortcut& description, resHolder<bool> fieldData);

    resScalarBool(resFieldDescription* description);
    resScalarBool(resFieldDescription* description, resHolder<bool> fieldData);

    resScalarBool();
    resScalarBool(const resScalarBool& copy);

    ~resScalarBool();

    resScalarBool& operator=(const resScalarBool&);

    void Allocate();

    void SetInitialize(bool initValue) { initialize = initValue; }

    inline bool& operator[](const int i);
    inline bool operator[](const int i) const;
    inline bool& Get(const int i);
    inline bool ConstGet(const int i) const;
    inline bool ConstGet2(const int i) const;
    inline void SetScalar(resHolder<bool> fieldData);
    inline const resHolder<bool>& ConstScalar() const;

    virtual resField* Copy() const;

    // Math operators
    void ScalarAdd(const resScalarBool& lhs, const bool rhs);

    resScalarBool* operator+(const resScalarBool& rhs) const;

    void ScalarSub(const resScalarBool& lhs, const bool rhs);

    resScalarBool* operator-(const resScalarBool& rhs) const;

    void ScalarMult(const resScalarBool& lhs, const bool rhs);

    resScalarBool* operator*(const resScalarBool& rhs) const;

    void ScalarDiv(const resScalarBool& lhs, const bool rhs);

    resScalarBool* operator/(const resScalarBool& rhs) const;

    resField* UnaryNegative() const;
    resField* opPower(float exponent) const;
    resField* opAbs() const;
    resField* opAmplitude() const;
    resField* opPhase() const;
    resField* opReal() const;
    resField* opImag() const;
    resField* UnaryOperation(bool (*fPtr) (bool), QString) const;

    resField* ComplexAtPhase(float phaseAngle) const;

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    resScalarBool(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    inline resHolder<bool>  Scalar();

    resHolder<bool> fieldData;

    bool initialize;
    void SetInitialize();

    clsUid m_ClsUid;
};

bool& resScalarBool::operator[](const int i)
{
    return fieldData.Get(i, 0);
}

bool resScalarBool::operator[](const int i) const
{
    return fieldData.ConstGet(i, 0);
}

bool& resScalarBool::Get(const int i)
{
    return fieldData.Get(i, 0);
}

bool resScalarBool::ConstGet(const int i) const
{
    return fieldData.ConstGet(i, 0);
}

bool resScalarBool::ConstGet2(const int i) const
{
    return fieldData.ConstGet(i + ConstFieldDescription().Length(), 0);
}

void resScalarBool::SetScalar(resHolder<bool> data)
{
    fieldData = data;
}

resHolder<bool> resScalarBool::Scalar()
{
    return fieldData;
}

const resHolder<bool>& resScalarBool::ConstScalar() const
{
    return fieldData;
}

COWCOW2_DECL(resScalarBool, cowVirtual);

#endif // #ifndef resScalarBool_h