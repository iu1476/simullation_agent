#ifndef fmdVTKCtx_h
#define fmdVTKCtx_h


//
// Forward declarations
//

class sesCGraphicsOptions;

#include <fmdContext.h>
#include <fmdViewport.h>

class fmdVTKCtx : public QObject, public fmdContext
{
	Q_OBJECT
public:
	fmdVTKCtx(QApplication* pAppContext, bool bAttachedToGui);
	~fmdVTKCtx();

	bool AllocateGraphicsStartupResources(const sesCGraphicsOptions& rDefaultGraphicsOptions);
	bool AllocateResources(const sesCGraphicsOptions& rDefaultGraphicsOptions);

	virtual void SetGraphicsOptions(const sesCGraphicsOptions&);

	virtual fmdGraphicsInfo* GetGraphicsInfo();

private:


	void Draft(
		int,
		medScene&,
		int* pnVisMapID = NULL,
		int nVisMapFlags = 0
	);
	void Paint(
		int,
		medScene&,
		int* pnVisMapID = NULL,
		int nVisMapFlags = 0
	);
	void Sketch(int, medScene&);
	void ASelect(int, medScene&);
	void DSelect(int, medScene&);

	void DumpDisplayLists();

	void VTKSketch(fmdViewport*, medScene&, bool bInDynamics, bool bCalledFromOGLRender);
	void VTKRenderIdMap(uint uRenderMode, fmdViewport*, medScene&, int* pnVisMapID, int nFlags);
	void VTKRender(uint uRenderMode, fmdViewport*, medScene&, int nFlags);
	void VTKSelect(fmdViewport*);	// Disabled

	// Hidden

	fmdVTKCtx(const fmdVTKCtx&);
	fmdVTKCtx& operator=(const fmdVTKCtx&);
	int operator==(const fmdVTKCtx&) const;
	int operator!=(const fmdVTKCtx&) const;
};

#endif