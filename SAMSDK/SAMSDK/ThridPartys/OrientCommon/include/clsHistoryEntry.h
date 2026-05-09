#ifndef clsHistoryEntry_h
#define clsHistoryEntry_h

// End local includes

class clsHistoryEntry
{
public:
	clsHistoryEntry();
	virtual ~clsHistoryEntry();

	void Init();

	clsHistoryEntry* Next() const;

protected:

	void Link(clsHistoryEntry* slot);
	void UnLink();

	clsHistoryEntry* m_Next;
	clsHistoryEntry* m_Last;
};

#endif