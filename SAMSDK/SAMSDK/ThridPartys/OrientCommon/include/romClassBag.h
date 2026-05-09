#ifndef romClassBag_h
#define romClassBag_h

// Begin local includes
#include <rfmTable.h>
// End local includes

class romClassBag
{
public:
	romClassBag(int maxFieldID);
	~romClassBag();

	inline rfmTable Table() const { return m_Table; };

	int MapField(int entryIndex) const;

private:
	friend class romTransporter;

	void SetTable(const rfmTable& table);

	void SetFieldMapEntry(int entryIndex, int fieldID);

	rfmTable m_Table;
	int m_IndexMapArraySize;
	int* m_IndexMapArray;
};

inline int romClassBagInc(int index, int inc) { return index >= 0 ? index + inc : -1; };

#endif