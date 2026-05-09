#ifndef visGPlotStateToolsetGui_h
#define visGPlotStateToolsetGui_h

///////////////////////////////////////////////////////////////////////////////
// File Name: visGPlotStateToolsetGui.h
//
//////////////////////////////////////////////////////////////////////////////// 

// Begin Local Includes
#include <SAMToolsetGui.h>
#include <omiSingleton.h>

// Forward declarations
class visGContourOptionsForm;
class visGOrientOptionsForm;
class visGSymbolOptionsForm;
class visGCommonOptionsForm;
class visGComplexResultsForm;
class odpGPlotStateProxy;
class odpGUseDefaultOptsProxy;

// Class definition
class visGPlotStateToolsetGui : 
	public SAMToolsetGui, 
	public omiSingleton<visGPlotStateToolsetGui>
{
	friend class omiSingleton<visGPlotStateToolsetGui>;
	Q_OBJECT

public:
	enum
	{
		ID_UNDEFORMED,
		ID_DEFORMED,
		ID_CONTOURS_UNDEF,
		ID_CONTOURS_DEF,
		ID_CONTOURS_BOTH,
		ID_SYMBOLS_UNDEF,
		ID_SYMBOLS_DEF,
		ID_SYMBOLS_BOTH,
		ID_ORIENT_UNDEF,
		ID_ORIENT_DEF,
		ID_ORIENT_BOTH
	};

public:
	~visGPlotStateToolsetGui();

	/// Creates the toolset's toolbox items.
	void createToolboxItems();

	void updatePlotStateButtons();

	void onCmdPlotState();
	void onUpdPlotState();
	void onCmdAmps();
	void onUpdAmps();

	visGCommonOptionsForm* comOptsForm() const { return m_commonOptionsForm; }
	visGCommonOptionsForm* simpOptsForm() const { return m_superimpOptionsForm; }
	visGContourOptionsForm* cOptsForm() const { return m_contourOptionsForm; }
	visGSymbolOptionsForm* sOptsForm() const { return m_symbolOptionsForm; }
	visGOrientOptionsForm* oOptsForm() const { return m_orientOptionsForm; }

	visGComplexResultsForm* rOptsForm() const { return m_complexResultsForm; }

	static void PlotStateCB(void*, bool);
	static void UseDefaultOptsCB(void*, bool);

private:
	visGPlotStateToolsetGui();

	int sendPlotStateCmd(int ps);
	void updateCurPlotState();
	void updateUseDefaultOpts();

	visGCommonOptionsForm* m_commonOptionsForm;
	visGCommonOptionsForm* m_superimpOptionsForm;
	visGContourOptionsForm* m_contourOptionsForm;
	visGOrientOptionsForm* m_orientOptionsForm;
	visGSymbolOptionsForm* m_symbolOptionsForm;
	visGComplexResultsForm* m_complexResultsForm;

	odpGPlotStateProxy* m_plotStateProxy;
	odpGUseDefaultOptsProxy* m_useDefaultOptsProxy;

	QString m_curVpName;
	bool m_doIsOdb;
	int m_curPlotState;
	bool m_amps;
	bool m_useDefaultOpts;
	/*
	FXPopup* m_contourPopup, * m_symbolPopup, * m_orientPopup;
	*/
};

#endif // #ifdef visGPlotStateToolsetGui_h