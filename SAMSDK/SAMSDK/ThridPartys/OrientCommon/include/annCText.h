// -*- Mode: C++ -*-
#ifndef annCText_h
#define annCText_h

// Begin local includes
#include <QString>

#include <annCAnnotation.h>
#include <annCAnchor.h>
#include <annCEnums.h>

class annCText : public annCAnnotation
{
public:

	// Constructor.
	annCText();

	// Establishes a new identity in DDB.
	virtual void NewUid();

	// Virtual copy.
	virtual annCAnnotation* Copy() const;

	// Services
	virtual void Translate(double x, double y);

	// Members

	QString text; // 16, 2; 24, 3
	double offsetX; // 32, 4
	double offsetY; // 40, 5
	annCAnchorCOW anchor; // 48
	annCAnchorCOW referencePoint; // 64
	double rotationAngle; // 80, 10
	QString font; // 88, 11; 96, 12
	QString color; // 104, 13; 112, 14
	annCBackgroundStyleEnm backgroundStyle; // 120, 30
	QString backgroundColor; // 128, 16; 136, 17
	bool box; // 144
	annCJustificationEnm justification; // 148, 37

	// Static members

	static const char* constructorCmd();
	static const char* textCmd();
	static const char* offsetCmd();
	static const char* anchorCmd();
	static const char* referencePointCmd();
	static const char* rotationAngleCmd();
	static const char* fontCmd();
	static const char* colorCmd();
	static const char* backgroundStyleCmd();
	static const char* backgroundColorCmd();
	static const char* boxCmd();
	static const char* justificationCmd();

	static const char* widthCmd();
	static const char* heightCmd();

public: // Messaging/database interface

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	// DDB persistence
	annCText(const clsReadVisitor& rv);
	virtual void DBWrite(const clsWriteVisitor& wv) const;
	static void InitializeMetadata(clsClassRegistrar& reg);

private:
	clsUid m_ClsUid; // 152
};

#endif