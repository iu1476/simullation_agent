#ifndef rfmDBMetadata_h
#define rfmDBMetadata_h

#include <cowListString.h>
#include <cowMapString2Int.h>
#include <rfmIOBuffer.h>
#include <rfmContainers.h>
#include <rfmSpaceRepr.h>

#include <omiTidyPtr.h>

class rfmTableMetadata;

class rfmDBMetadata
{
public:
	rfmDBMetadata(rfmSpaceRepr* space);
	virtual ~rfmDBMetadata();

public:
	void Bind(void);
	const rfmTableMetadata& Bind(const rfmTableMetadata& tableMD);

	bool HasTable(const QString& name);
	const rfmTableMetadata& FindTableMetadata(const QString& name);
	const rfmTableMetadata& FindTableMetadata(const size_t& ref);
	const size_t& FindTableMetadataHandle(const QString& name);
	void Flush();
	cowMapString2Int& GetMapClassName2ClassVersion();
	cowListString GetTableMetadataNames();
	void InsertInMapClassName2ClassVersion(const QString& name, int version);
	int Length();
	void Load();

private:
	rfmSpaceReprTP m_SpaceRepr; // 8, 1
	rfmIOBuffer m_IOBuffer; // 16
	rfmMapString2FileOffset m_TableName2FileOffsetMap; // 88
	rfmMapFileOffset2MDPtr m_TableFileOffset2MDPtrMap; // 112
	cowMapString2Int name2VersionMap;
};

OMI_TIDY_PTR_DECL(rfmDBMetadata);

#endif