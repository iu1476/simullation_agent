#ifndef rfmFieldHandle_h
#define rfmFieldHandle_h

// begin local includes

#include <QString>

// end local includes

class rfmFieldHandle
{
public:
	rfmFieldHandle(int fieldID);
	rfmFieldHandle(const QString& fieldName, int fieldID = -1);
	rfmFieldHandle(const QString& fieldName, const char* ext, int fieldID = -1);
	rfmFieldHandle(const char* fieldName, int fieldID = -1);

	int ID() const { return m_FieldID; };
	const QString& Name() const { return m_FieldName; };

private:
	int m_FieldID;
	QString m_FieldName;
};

#endif