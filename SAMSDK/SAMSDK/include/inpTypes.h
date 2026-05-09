/*   -*- mode: c++ -*-   */
#ifndef inpTypes_h
#define inpTypes_h

class inpTypes
{

public:

	// Enum definitions

	enum typeEnm { inp_INTEGER, inp_BOOLEAN, inp_REAL, inp_STRING, inp_NONE };

	// Strings

	static const char* stringPat();
	static const char* integerPat();
	static const char* doublePat();
	static const char* doublePatD();
	static const char* paramPat();
	static const char* setNamePat();
	static const char* scopedIDPat();
	static const char* fileNamePat();
	static const char* superelementIDPat();
	static const char* userElementIDPat();
	static const char* fakeName();
};

#endif /* inp_types_h */