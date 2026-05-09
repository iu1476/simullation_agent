#ifndef FE_DdbStep_h
#define FE_DdbStep_h



#include <QVector>
#include <QHash>
#include <QString>

class FEDdbFrame;
class FEDdbFieldDescription;
class FEDdbPartInstance;
class bmeElementClass;
class FEDdbSet;

class FEDdbStep
{
public:
	FEDdbStep(const QString& name, const QString& description);
	~FEDdbStep();

public:
	int numberField() const;

	FEDdbFieldDescription* Field(
		int key, 
		int dataType, 
		int position, 
		int location,
		const bmeElementClass* elClass, 
		FEDdbPartInstance*,
		FEDdbSet*,
		const QString& varLabel,
		const QString& desc,
		const QStringList& componentLabels,
		const QVector<int>& invariants);

	FEDdbFieldDescription* field(int key);
	QHash<int, FEDdbFieldDescription*>& field() { return fieldMap; }

	const FEDdbFieldDescription* constField(int key) const;
	const QHash<int, FEDdbFieldDescription*>& constField() const { return fieldMap; }

	FEDdbFieldDescription* field(
		int dataType, int position, int location,const bmeElementClass* elClass,
		FEDdbPartInstance*, FEDdbSet*, const QString& varLabel) const;

	void GenerateFieldIndexMap();
	void GenerateDataTypeMap();

	// Returns key if found; -1 if not found.
	int fieldKey(int type,
		int position,
		int locationIndex,
		const bmeElementClass* elemClass,
		FEDdbPartInstance* part,
		FEDdbSet* set,
		const QString& varLabel) const;

	const FEDdbFieldDescription* constField(
		int dataType, int position, int location, bmeElementClass* elClass,
		FEDdbPartInstance*, FEDdbSet*, const QString& varLabel) const;

	FEDdbFrame* Frame(int mode, double frequency, const std::string& description, const std::string& loadCase);

public:
	QString name;
	QString description;
	QVector<FEDdbFrame*> frames;

	int numField;
	QHash<int, FEDdbFieldDescription*> fieldMap;

	// This is a map of string keys to indices. The key is built as:
	//  dataType:outputPos:locIndex:varLabel:asmPath:partInstPath:setPath:elemClassIndex
	QHash<QString, int> fieldKeyMap;
	// This is a map of string keys to dataType. The key is built as:
	// varLabel:asmPath:partInstPath:elemClassIndex
	QHash<QString, int> dataTypeMap;

};


#endif