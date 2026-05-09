/* -*- mode: c++ -*- */
#ifndef aifMaterial_h
#define aifMaterial_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifMaterial
//
// Description: Input file generation class for aifMaterial
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kmaCMaterial.h>

// Forward Declarations

// Class Definition

class aifMaterial : public akwKeyword
{
public:

	aifMaterial(const QString& matName, const kmaCMaterial& mat, int modelType);

	virtual void Write(QTextStream&) const;
	virtual akwKeyword* Copy() const;



private:

	const QString name;
	const kmaCMaterial material;
	int modelType;
};

#endif /* aifMaterial_h */
