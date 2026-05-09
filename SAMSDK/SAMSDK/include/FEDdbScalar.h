#ifndef FE_DdbScalar_h
#define FE_DdbScalar_h

#include <QVector>
#include <FEDdbField.h>
#include <FEDdbFieldDescription.h>

template<class T>
class FEDdbScalar : public FEDdbField
{
public:
    FEDdbScalar(FEDdbFieldDescription* description);
    FEDdbScalar(FEDdbFieldDescription* description, const QVector<T>& vectorData);
    ~FEDdbScalar();


public:
    void Allocate();

    void SetInitialize(T initValue) { initialize = initValue; }

    inline const T* dataPointer() const;
    inline const T* dataPointer2() const;

    void SetScalar(const QVector<T>& fieldData);

	void Comp(int complexType, QVector<T>& outData);
	void caculationSPL(double _pref, QVector<T>& outData) const;


    inline const QVector<T>& ConstScalar() const;
    inline QVector<T> Scalar();

private:
    QVector<T> fieldData;
    QVector<T> extrapData;
    T initialize;
};

#define FEDDB_SCALAR_DECL(TYPE,NAME)\
typedef FEDdbScalar<TYPE> NAME;


#endif