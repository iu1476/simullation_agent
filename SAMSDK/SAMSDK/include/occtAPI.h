#ifndef OCCT_API_h
#define OCCT_API_h

#include <omiSingleton.h>
#include <QString>

#include <caxStruct.h>

#ifndef UNUSE_OCC
#include <TDocStd_Document.hxx>
#include <XCAFApp_Application.hxx>
#endif

#include <omuVarrayPtr.h>

class OCCTUtils : public omiSingleton<OCCTUtils>
{
	friend class omiSingleton<OCCTUtils>;
public:
	virtual ~OCCTUtils();

public:
	// Open Opencascade Document
	int OpenDocument(const char* fileName, int flag);
	// Close Opencascade Document
	void CloseDocument();
	// Convert Step To Cbf
	void StepToCBF(QString stepfile, QString satfile, double scale, bool scaleFromFile) const;
	// Get Step
public:
	void ConvertShapesToEntityList(caxENTITY_LIST* entityList);

private:
	OCCTUtils();

private:
	void ReadShapes();

private:
#ifndef UNUSE_OCC
	Handle(XCAFApp_Application) app;
	Handle(TDocStd_Document) doc;
#endif
	omuVarrayPtr shapes;
};

int occtRestoreEntityList(const char* fileName, int flag, caxENTITY_LIST* entityList);


#endif