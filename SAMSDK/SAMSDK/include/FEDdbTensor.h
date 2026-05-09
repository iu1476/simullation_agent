#ifndef FE_DdbTensor_h
#define FE_DdbTensor_h

#include <QVector>

#include <FEDdbField.h>
#include <FEDdbFieldDescription.h>

#include <FEDdbScalar.h>

template<class T>
class FEDdbTensor : public FEDdbField
{
public:
    virtual ~FEDdbTensor();

    // Returns number of prin values for this tensor
    int NumPrincipalValues() const { return numPrinValues; }

    // Returns number of components
    int NumComponents() const { return numCompValues; }

    bool AsPrincipal() const { return asPrincipal; }

    int Extrapolation() const { return extrapolation; }
    void setExtrapolation(int extrapolation) { 
		extrapolationChanged = this->extrapolation != extrapolation;
		this->extrapolation = extrapolation; 
	}
	bool ExtrapolationChanged() const {
		return extrapolationChanged;
	}
	void setExtrapolationChanged(bool extrapolation) {
		this->extrapolationChanged = extrapolationChanged;
	}

public:

    // Direct invariant access
    virtual FEDdbScalar<T>* MaxPrincipal() const = 0;
    virtual FEDdbScalar<T>* MidPrincipal() const = 0;
    virtual FEDdbScalar<T>* MinPrincipal() const = 0;

    // Computed invariant access
    virtual FEDdbScalar<T>* Mises() const = 0;
    virtual FEDdbScalar<T>* Tresca() const = 0;

    // Returns new tensor in component form.  If the current object is
    // already in component form, "this" is returned
    virtual FEDdbTensor<T>* ComputeComponents() const = 0;

    void SetInitialize(T initValue) { initialize = initValue; }
    T Initialize() const { return initialize; }

    void SetTensor(const QVector<T>& fieldData);

    inline const QVector<T>& ConstTensor() const;
    inline QVector<T> Tensor();

protected:

    FEDdbTensor(FEDdbFieldDescription* desc, const QVector<T>& fieldData, int numPrinValues, int numCompValues, int order, bool asPrincipal, int extrapolation);
    FEDdbTensor(FEDdbFieldDescription* desc, int numPrinValues, int numCompValues, int order, bool asPrincipal, int extrapolation);

    int numPrinValues, numCompValues, order;

    QVector<T> fieldData;

    T initialize;
private:
    // Private to force access through SetAsPrincipal
    bool asPrincipal;
    int extrapolation;
	bool extrapolationChanged = false;
};

template <class T>
inline QVector<T> FEDdbTensor<T>::Tensor()
{
    return fieldData;
}

template <class T>
inline const QVector<T>& FEDdbTensor<T>::ConstTensor() const
{
    return fieldData;
}

#define FEDDB_TENSOR_DECL(TYPE,NAME)\
typedef FEDdbTensor<TYPE> NAME;

#endif