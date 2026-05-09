#ifndef utlFileOffset_h
#define utlFileOffset_h

// begin local includes
#include <qglobal.h>

class utlFileOffset
{
	friend class rfmOffset;

public:
	inline utlFileOffset() : m_Value(0) { };
	//inline utlFileOffset(int i) : m_Value(i) { };
	inline utlFileOffset(qint64 i) : m_Value(i) { };

	inline qint64 Value() const { return m_Value; };

	inline utlFileOffset operator+(utlFileOffset r) const { return m_Value + r.m_Value; };
	inline utlFileOffset operator-(utlFileOffset r) const { return m_Value - r.m_Value; };

	inline utlFileOffset operator+=(const utlFileOffset r) { return m_Value += r.m_Value; };
	inline utlFileOffset operator-=(const utlFileOffset r) { return m_Value -= r.m_Value; };

	inline int operator==(utlFileOffset r) const { return m_Value == r.m_Value; };
	inline int operator!=(utlFileOffset r) const { return m_Value != r.m_Value; };
	inline int operator>(utlFileOffset r) const { return m_Value > r.m_Value; };
	inline int operator<(utlFileOffset r) const { return m_Value < r.m_Value; };
	inline int operator>=(utlFileOffset r) const { return m_Value >= r.m_Value; };
	inline int operator<=(utlFileOffset r) const { return m_Value <= r.m_Value; };

	int DiffAsInt32(const utlFileOffset r);

private:
	quint64 m_Value;
};

inline int BtreeCompare(const utlFileOffset& key1, const utlFileOffset& key2)
{
	return key2.Value() == key1.Value() ? 0 : key1.Value() > key2.Value() ? -1 : 1;
}

#endif
