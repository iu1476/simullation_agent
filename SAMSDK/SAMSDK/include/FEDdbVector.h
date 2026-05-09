#ifndef FE_DdbVector_h
#define FE_DdbVector_h

#include <QVector>

#include <FEDdbField.h>
#include <FEDdbFieldDescription.h>
template <class T> class FEDdbScalar;

template<class T>
class FEDdbVector : public FEDdbField
{
public:
    FEDdbVector(FEDdbFieldDescription* description);
    FEDdbVector(FEDdbFieldDescription* description, const QVector<T>& vectorData);
    FEDdbVector();
    ~FEDdbVector();


public:
    void Allocate();

    void SetInitialize(T initValue) { initialize = initValue; }
    T Initialize() const { return initialize; }

    int Width() const { return fieldDescription->Width(); }
    int Length() const { return fieldDescription->Length(); }

    void Magnitude(int,QVector<T>&) const;
	float Magnitude(int);

    void Comp(int type, int complexType, const QString& compLabel, QVector<T>&) const;

    void SetVector(const QVector<T>& fieldData);

    inline const QVector<T>& ConstVector() const;
    inline QVector<T> Vector();

private:
    QVector<T> fieldData;
    T initialize;
};

template <class T>
inline QVector<T> FEDdbVector<T>::Vector()
{
    return fieldData;
}

template <class T>
inline const QVector<T>& FEDdbVector<T>::ConstVector() const
{
    return fieldData;
}

#define FEDDB_VECTOR_DECL(TYPE,NAME)\
typedef FEDdbVector<TYPE> NAME;

#endif