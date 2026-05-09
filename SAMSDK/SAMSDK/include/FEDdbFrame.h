#ifndef FE_DdbFrame_h
#define FE_DdbFrame_h



#include <string>

#include <QHash>
#include <QString>
#include <QVector>

class FEDdbField;

template <class A> class FEDdbScalar;
typedef FEDdbScalar<float> FEDdbScalarFlt;

template <class A> class FEDdbVector;
typedef FEDdbVector<float> FEDdbVectorFlt;

template <class A> class FEDdbTensor;
typedef FEDdbTensor<float> FEDdbTensorFlt;

class FEDdbFieldDescription;

class FEDdbPartInstance;
class bmeElementClass;

class FEDdbFrame
{
public:
	FEDdbFrame(const QString& label, float time, int incrementNum, const QString& loadCase);
	~FEDdbFrame();

	int GetNumField() const { return fields.size(); }

	void AllocateField(const FEDdbFieldDescription* fieldDesc, QVector<float>& fieldData) const;
	void AddFiled(FEDdbFieldDescription* fieldDesc, const QVector<float>& fieldData);


	FEDdbField* GetField(int key);
	FEDdbScalarFlt* GetScalarField(int key);
	FEDdbVectorFlt* GetVectorField(int key);
	FEDdbTensorFlt* GetTensorField(int key);

	bool LookupField(int key) const;
	QVector<int> FieldList(const QString& key) const;
	QVector<int> FieldList(
		const QString& variable,
		int position,
		const FEDdbPartInstance* partInst,
		int locationIndex,
		const bmeElementClass* elClas) const;
private:

	QString BuildKey(const FEDdbFieldDescription* fieldDesc);
	QString BuildKey(
		const QString& variable, 
		int position, 
		const FEDdbPartInstance* partInst, 
		int locationIndex, 
		const bmeElementClass* elClass) const;
	
	void AppendVariable(const FEDdbFieldDescription* fieldDesc);
	
public:
	QString frameLabel;
	int incNum;
	float frameTime;
	QString loadCase;
public:
	QHash<int, FEDdbField*> fields;
	QHash<QString, QVector<int> > fieldSort;
};

#endif