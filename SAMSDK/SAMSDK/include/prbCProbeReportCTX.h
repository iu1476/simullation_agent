/* -*- mode: c++ -*- */
#ifndef prbCProbeReportCTXh
#define prbCProbeReportCTXh

//
// SECTION: System includes
//
#include <QString>
//
// Begin local includes
//
#include <prbCEnums.h>

//
// SECTION: Class definition for prbGProbeReportCTX
//

class prbCProbeReportCTX
{
public:
	// Constructors/destructor
	prbCProbeReportCTX();
	prbCProbeReportCTX(const prbCProbeReportCTX&);
	~prbCProbeReportCTX();

	// Operators
	bool operator == (const prbCProbeReportCTX&) const;
	bool operator != (const prbCProbeReportCTX&) const;
	prbCProbeReportCTX& operator = (const prbCProbeReportCTX&);

	// Set methods
	void SetInitialized() { initialized = true; }

	void SetSort(prbCSortEnm value) { sort = value; }
	void SetNumColumns(int value) { numColumns = value; }
	void SetNumDigits(int value) { numDigits = value; }
	void SetPageWidth(prbCPageWidthEnm value) { pageWidth = value; }
	void SetNumFormat(prbCFormatEnm value) { numFormat = value; }
	void SetPrintTotal(bool value) { printTotal = value; }
	void SetPrintMinMax(bool value) { printMinMax = value; }

	// Get methods
	bool Initialized() const { return initialized; }

	prbCSortEnm Sort() const { return sort; }
	int NumColumns() const { return numColumns; }
	int NumDigits() const { return numDigits; }
	prbCPageWidthEnm PageWidth() const { return pageWidth; }
	prbCFormatEnm NumFormat() const { return numFormat; }
	bool PrintTotal() const { return printTotal; }
	bool PrintMinMax() const { return printMinMax; }

private:

	bool initialized;

	prbCSortEnm sort;
	int numColumns;
	int numDigits;
	prbCPageWidthEnm pageWidth;
	prbCFormatEnm numFormat;
	bool printTotal;
	bool printMinMax;
};

#endif // #ifdef prbCProbeReportCTX_h