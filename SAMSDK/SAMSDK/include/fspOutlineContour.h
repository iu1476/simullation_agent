#ifndef fspOutlineContour_h
#define fspOutlineContour_h

#include <qglobal.h>

class fspOutlineContour
{
public:
	fspOutlineContour(int, const ushort*, const float*, const uchar*);
	~fspOutlineContour();

public:
	bool valid() const;
public:
	int add(int, int) const;
	int next(int) const;

public:
	int firstOnCurve() const;
	bool onCurve(int) const;

public:
	float getX(int);
	float getY(int);

public:
	uchar flags(int idx) const;
	bool isMid(int idx) const;
	bool isConic(int idx) const;
	bool isCubic(int idx) const;

public:
	int m_startIdx; // 0, 0
	int m_endIdx; // 4, 1
	int m_length; // 8, 2
	const float* m_vertices; // 16, 2
	const uchar* m_flags; // 24, 3
};

#endif