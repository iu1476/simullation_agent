/* -*- mode: c++ -*- */
#ifndef pytInterpreterRole_h
#define pytInterpreterRole_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <cowListString.h>


//
// Forward Declarations
//
class QString;
class pyoNameSpace;

typedef struct _object PyObject;
typedef struct PyMethodDef PyMethodDef;

typedef int (*ImportModuleNotifyProc) (const char *);

    
// signature of static method supplied for registered qry notification
typedef void (*recNameChangeCBProc)(	// callback procedure when recover file name changes
		     void *,		// client data - client's this ptr
		     const QString&	// rec file name
		 );


//
// Class definition
//
class pytInterpreterRole : public omiSingleton<pytInterpreterRole>
{
    friend class kerKernelActor;
    friend class omiSingleton<pytInterpreterRole>;
    pytInterpreterRole();

  public:
    ~pytInterpreterRole();

    // Used to call mduK_ModuleManagerRole::ImportModule
    void SetCallImportModule(ImportModuleNotifyProc);
    void SetRecNameChangeProc(recNameChangeCBProc,void * cbData);
    void CallRecNameChangeProc(const QString&);
    QString getRecName() const { return recName;}

    //
    // Python interpreting/compiling functions.
    //
    void RunCommand(const QString& command,bool printTraceback=true);
    void RunMultiLineCommand(const QString& string);

    //
    // User Expression Interface. This interface is designed to allow the
    // user to enter simple expressions in numeric fields in the GUI
    // These expressions are evaluated in a separate name space that
    // contains only the builtins and the math module. It is assumed that
    // the expressions return a double, if not the call throws an exception.
    //
    double EvalNumericField(const QString &expression);

    //
    // User Expression Interface. This interface is designed to allow the
    // user to enter simple expressions in numeric fields in the GUI.
    // These expressions are evaluated in a separate name space that
    // contains only the builtins and the math module. The columns of the
    // input array map to x,y,z in the expression. The expression is
    // evaluated for each row of the input and that corresponds to the
    // entry in the output.
    //
    //cow_ListDouble EvalArrayNumericField(const QString &expression,
    //                                        const cow_2DArrayDouble &input);

    //
    // Name Space management function
    //
    pyoNameSpace &GetCLINameSpace();
    pyoNameSpace &GetCommandNameSpace();


    // Journaling
    bool JournalingEnabled() const;
    // indicates whether or not journaling is enabled. At the momement
    // journaling is disabled when the nesting level > 1.

    //
    // Expose the Interrupt state of the interpreter.
    //
    bool InterruptOccurred() const;

    //
    // The DefineSetImportHook method takes a module name and a method name
    // and binds an internal function which will allow the bound function to
    // set a PyCFuntionObject callback which will be called when an ABAQUS
    // module is loaded.
    //
    PyObject* DefineSetImportHook(const char* moduleName,
				  const char* methodName);
    PyObject* CallImportHook(QString);

    // Write a string to Python's stderr object.
    void WriteError(QString);

    QString GetLastTraceback() const;

    // Needed by the macro manager
    void GetMacroInfo(char *moduleName,
		      char *exclusionModuleName,
		      cowListString &siteList,
		      cowListString &homeList,
		      cowListString &currentList,
		      cowListString &combinedList,
		      QString &homeDir,
		      QString &currentDir);

    const cowListString& GetModuleSet() const;

    void SetPythonArgv(int argc, char **argv) const;

private:
    void RaiseLastException(PyObject* obj, QString, QString);

private:

    static ImportModuleNotifyProc notifyProc;
    static recNameChangeCBProc recNameProc;
    static void* cbData;
    QString recName;


    // List of the loaded ABAQUS modules (must be static because is called from
    // a static method, a Python callback)
    static cowListString* moduleSet;


    // data
    int nestingLevel; // number of nested calls to RunCommand or
		      // RunMultiLineCommand.

    // functions and data needed to hook builtins.__import__
    static PyObject *importHook(PyObject *, PyObject *, PyObject *);

    PyObject *builtinsImport;    // old builtins.__import__
    PyObject *builtinsModule;
    PyObject *hksImportHook;     // our __import__ hook
    PyMethodDef *newImportMethod;

    // exception helper
    void RaiseException(PyObject *excType,
			PyObject *excValue,
			PyObject *traceback);
    void InitializeHelperFunctions();
    PyObject *format_tb_Function;  // traceback.format_tb
    PyObject *joinFunction;        // string.join
    PyObject *linecache_clear_Function;  // linecache.clearcache
    QString lastTraceback;
    
    char *m_NullArgv[1];
};

#endif  // #ifdef pyt_InterpreterRole_h
