#ifndef romTransporterMetadata_h
#define romTransporterMetadata_h

// Begin local includes
#include <rfmTableMetadata.h>
#include <thrThreadSingleton.h>
// End local includes

class rfmDatabase;

class romTransporterMetadata : public thrThreadSingleton<romTransporterMetadata>
{
	friend class thrThreadSingleton<romTransporterMetadata>;
	friend class thrThrSingletonRegistry;

public:
	~romTransporterMetadata();

	void Bind(rfmDatabase& database);
	void BindCatalog(rfmDatabase& database);

	static int Finalize();

private:
	romTransporterMetadata();

	rfmTableMetadata m_CatalogTMD;

	rfmTableMetadata m_ListObjTMD;
	rfmTableMetadata m_ListStringTMD;
	rfmTableMetadata m_ListHandleTMD;

	rfmTableMetadata m_MapString2ObjTMD;
	rfmTableMetadata m_MapString2HandleTMD;
	rfmTableMetadata m_MapString2DoubleTMD;
	rfmTableMetadata m_MapString2FloatTMD;
	rfmTableMetadata m_MapString2IntTMD;
	rfmTableMetadata m_MapString2StringTMD;

	rfmTableMetadata m_MapInt2ObjTMD;
	rfmTableMetadata m_MapInt2HandleTMD;
	rfmTableMetadata m_MapInt2DoubleTMD;
	rfmTableMetadata m_MapInt2FloatTMD;
	rfmTableMetadata m_MapInt2IntTMD;
	rfmTableMetadata m_MapInt2StringTMD;
};

#endif