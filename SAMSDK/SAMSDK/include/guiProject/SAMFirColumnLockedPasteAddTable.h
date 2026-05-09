#ifndef SAM_FirColumnLockedPasteAddTable_h
#define SAM_FirColumnLockedPasteAddTable_h

//First Column is currentRow and Add the last line when pasting 
#include <SAMPrimitiveTable.h>

class SAMFirColumnLockedPasteAddTable : public SAMPrimitiveTable {

	Q_OBJECT

public slots:
	void paste() override;
};


#endif