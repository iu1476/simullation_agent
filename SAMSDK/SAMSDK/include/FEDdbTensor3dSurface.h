#ifndef FE_DdbTensor3dSurface_h
#define FE_DdbTensor3dSurface_h

#include <FEDdbTensor.h>
#include <FEDdbScalar.h>

template <class T>
class FEDdbTensor3dSurface : public FEDdbTensor<T>
{
public:
    FEDdbTensor3dSurface(FEDdbFieldDescription* fieldDesc);
    FEDdbTensor3dSurface(FEDdbFieldDescription* fieldDesc, const QVector<T>& fieldData);

	~FEDdbTensor3dSurface();

	void Allocate();

public:
    // Direct invariant access
    FEDdbScalar<T>* MaxPrincipal() const;
    FEDdbScalar<T>* MidPrincipal() const;
    FEDdbScalar<T>* MinPrincipal() const;

    // Computed invariant access
    FEDdbScalar<T>* Mises() const;
    FEDdbScalar<T>* Tresca() const;

    // Returns new tensor in component form.  If the current object is
    // already in component form, "this" is returned
    FEDdbTensor<T>* ComputeComponents() const;

public:
    void Comp(int type, const QString& compLabel, QVector<T>& outData);

private:

    QVector<T> extrapData;
};


#define FEDDB_TENSOR3DSURFACE_DECL(TYPE,NAME)\
typedef FEDdbTensor3dSurface<TYPE> NAME;

#endif