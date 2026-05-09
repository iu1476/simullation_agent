#ifndef odmMesh_h
#define odmMesh_h

#include <utlBtreeString2ListInt.h>
#include <utlBtreeInt2String.h>

class bmeMesh;

class odmMesh
{
public:
	odmMesh(const bmeMesh*, int meshIndex, uint numRegion);
	~odmMesh();

public:
	uint meshIndex() const { return m_meshIndex; }
	uint numRegion() const { return m_numRegion; }
	const bmeMesh* mesh() const { return m_mesh; }

private:
	void setTestFlag();

public:
	int reference() const { return m_reference;}
	int increment() { return ++m_reference; }
	int decrement() { return --m_reference; }

public:
	bool canExtrude() const { return m_testFlag & 0x2; }
	bool hasTwistedElement() const { return m_testFlag & 0x10; }
	bool hasDiscrete2DElement() const { return m_testFlag & 0x40; }
	bool hasCaxaElement() const { return m_testFlag & 0x80; }
	bool hasBeamLikeElement() const { return m_testFlag & 0x100; }
	bool has2DAxiSymmetricElements() const { return m_testFlag & 0x800; }

private:
	int m_reference; // 0
	const bmeMesh* m_mesh; // 8, 1
	uint m_meshIndex; // 16, 4
	uint m_numRegion; // 20, 5
	uint m_testFlag; // 24, 6

	utlBtreeString2ListInt m_setMap; // 32

	utlBtreeInt2String m_datumMap; // 88
};

#endif