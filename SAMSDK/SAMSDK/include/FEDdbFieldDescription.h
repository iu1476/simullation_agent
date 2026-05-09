#ifndef FE_DdbFieldDescription_h
#define FE_DdbFieldDescription_h



#include <QString>
#include <QStringList>
#include <QVector>

class FEDdbPartInstance;
class FEDdbAssembly;
class FEDdbSet;
class bmeElementClass;


class FEDdbFieldDescription
{
public:
    FEDdbFieldDescription(int key, int type, int position, int locationIndex, FEDdbPartInstance* partInstance, const bmeElementClass* eleClass, FEDdbSet* set, const QString& varLabel, const QString& varDescription, const QStringList& compLabels, const QVector<int>& invariants);
    FEDdbFieldDescription(int key, int type, int position, int locationIndex, FEDdbAssembly* assembly, const bmeElementClass* eleClass, FEDdbSet* set, const QString& varLabel, const QString& varDescription, const QStringList& compLabels, const QVector<int>& invariants);
    FEDdbFieldDescription();
    ~FEDdbFieldDescription();

    void SetType(int dataType);
    void SetPosition(int outputPosition);
    void SetLocationIndex(int lIndex) { locationIndex = lIndex; }
    void SetVariableLabel(const QString& label) { varLabel = label; }
    void SetVariableDescription(const QString& description) { varDescription = description; }
    void SetComponentLabels(const QStringList& clabels) { compLabels = clabels; }
public:
    int Size() const;
    void SetWidth(int w) { width = w; }
    inline int Width() const { return width; }
    inline int Length() const { return length; }
    inline int DataLength() const { return isPair ? 2 * length : length; }

    inline const QStringList& ComponentLabels() const { return compLabels; };

    void SetInvariants(const QVector<int>& invt) { invariant = invt; }
    inline int NumInvariants() const { return invariant.size(); }
    inline const QVector<int>& Invariant() const { return invariant; }

    void SetPair(int p) { isPair = p; }
    inline int IsPair() const { return isPair; }

    inline int Key() const { return key; }
    inline const QString& Variable() const { return varLabel; }
    inline int LocationIndex() const { return locationIndex; }
    inline const QString& Description() const { return varDescription; }
    inline int DataType() const { return type; }
    inline int Position() const { return position; }

    inline const FEDdbPartInstance* PartInstance() const { return partInstance; }
    inline const FEDdbSet* Set() const { return set; }

    inline const FEDdbAssembly* Assembly() const { return assembly; }
    inline const bmeElementClass* ElementClass() const { return elementClass; };

    void Allocate(QVector<float>& fieldData) const;

    void SetAsComponents();

private:
    void ComputeLengthAndWidth();
private:
    int key;
    int type;
    int position;
    QString varLabel;
    QString varDescription;
    int locationIndex;

    QStringList compLabels;
    QVector<int> invariant;

    FEDdbSet* set;

    FEDdbPartInstance* partInstance;
    FEDdbAssembly* assembly;
	const bmeElementClass* elementClass;

    int length;
    int width;
    int quatwidth;
    bool asPrincipal;

    int isPair;
};

#endif