/* -*- mode: c++ -*- */
#ifndef visKErrorControl_h
#define visKErrorControl_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <cowListString.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class visKErrorControl
{
public:
	visKErrorControl();
	~visKErrorControl();

	void LogError(QString errorString);
	void RemoveError(QString errorString);
	bool DetectedAnyError() const;
	bool DetectedError(QString errorString);
	void PrintErrors();

	void LogWarning(QString warningString);
	void RemoveWarning(QString warningString);
	bool DetectedAnyWarning() const;
	bool DetectedWarning(QString warningString);
	void PrintWarnings();

	int NumError() const;
	int NumWarning() const;

	void ResetErrorLog();
	void ResetWarningLog();

	void GaveWarningSummary(const bool value = true) { gaveWarningSummary = value; }
	void GaveErrorSummary(const bool value = true) { gaveErrorSummary = value; }

private:
	bool errorDetected;
	bool warningDetected;

	bool gaveErrorSummary;
	bool gaveWarningSummary;

	cowListString errorStack;
	cowListString warningStack;

	// These are just the lengths of the stacks, but
	// are stored separately for use in inline functions.
	int numError, numWarning;
};

//
// SECTION: inlines
//

inline int
visKErrorControl::NumError() const
{
	return numError;
}

inline bool
visKErrorControl::DetectedAnyError() const
{
	return errorDetected;
}

inline void
visKErrorControl::ResetErrorLog()
{
	numError = 0;
	errorDetected = false;
	gaveErrorSummary = false;
	errorStack = cowListString();
}

inline int
visKErrorControl::NumWarning() const
{
	return numWarning;
}

inline bool
visKErrorControl::DetectedAnyWarning() const
{
	return warningDetected;
}

inline void
visKErrorControl::ResetWarningLog()
{
	numWarning = 0;
	warningDetected = false;
	gaveWarningSummary = false;
	warningStack = cowListString();
}

#endif // #ifndef visKErrorControl_h