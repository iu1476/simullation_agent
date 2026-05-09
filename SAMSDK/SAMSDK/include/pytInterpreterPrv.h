#ifndef pytInterpreterPrv_h
#define pytInterpreterPrv_h

#include <pyoNameSpace.h>

typedef struct _object PyObject;

class pytInterpreterPrv
{
	friend class pytInterpreterRole;

private:
	pytInterpreterPrv();
	virtual ~pytInterpreterPrv();

	static PyObject* SetImportHook(PyObject*, PyObject*);

	pyoNameSpace commandNameSpace;
	pyoNameSpace cliNameSpace;
	pyoNameSpace sysNameSpace;
	PyObject* list;
};

extern pytInterpreterPrv* interpreterPrv;

#endif // !pytInterpreterPrv_h
