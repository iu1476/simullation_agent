#ifndef clsPC_h
#define clsPC_h

// Begin local includes

// End local includes

class clsPC
{
public:
	clsPC();
	virtual ~clsPC();

	virtual void Flush() const;
	virtual void Detach();

	void Link(clsPC* pc);

	inline clsPC* Next() const { return m_Next; };
	inline clsPC* Last() const { return m_Last; };

	void Check();
	void Display();

protected:
	void Reset();
	void Unlink();

private:
	clsPC* m_Last; // 8, 1
	clsPC* m_Next; // 16, 2
};

#endif