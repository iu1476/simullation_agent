#ifndef fspFt2Library_h
#define fspFt2Library_h

#include <omiSingleton.h>

#include <freetype/freetype.h>

class fspFt2Library : public omiSingleton<fspFt2Library>
{
	friend class omiSingleton<fspFt2Library>;

public:
	~fspFt2Library();

private:
	fspFt2Library();

public:
	FT_Library GetLibrary() { return library; }

private:
	FT_Library library;
};

#endif