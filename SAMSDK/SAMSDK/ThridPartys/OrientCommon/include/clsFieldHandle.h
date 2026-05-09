#ifndef clsFieldHandle_h
#define clsFieldHandle_h

// begin local includes

#include <QString>

// end local includes

class clsFieldHandle
{
public:
	clsFieldHandle() : m_FieldID(-1), m_FieldName() {};
	clsFieldHandle(int fieldID) : m_FieldID(fieldID), m_FieldName() {};
	clsFieldHandle(const QString& fieldName, int fieldID = -1) : m_FieldID(fieldID), m_FieldName(fieldName) {};
	clsFieldHandle(const char* fieldName, int fieldID = -1) : m_FieldID(fieldID), m_FieldName(fieldName) {};

	int ID() const { return m_FieldID; };
	const QString& Name() const { return m_FieldName; };

private:
	int m_FieldID;
	QString m_FieldName;
};

#endif