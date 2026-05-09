/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyoNameSpace.h
// 
// Description:
//      An encapsultation of a python name space. Name Spaces can be used
//      to execute commands and import symbols.
//     
//


#ifndef pyoNameSpace_h
#define pyoNameSpace_h

//
// Begin Local Includes
//

//
// Forward Declarations
//
typedef struct _object PyObject;
class pyoCatalogObject;
class QString;

//
// Class definition
//


class pyoNameSpace
{

public:
    enum isFilterEnum {
        IS_ALL = 0,
        IS_CONSTANTS = 1,
        IS_TYPES = 2,
        IS_FUNCTIONS = 4
    };
    
    // Constructors, Destructor
    pyoNameSpace();
    pyoNameSpace(PyObject *dict);
    ~pyoNameSpace();
    //
    // Interface to operation on the name space
    //
    PyObject *ExecExpression(                  // exec(command)
        const char *command);                  // returns pyo_None or NULL

    PyObject *EvalExpression(                  // eval(command)
        const char *command);                  // returns pyt objected or NULL

    pyoCatalogObject *EvalPath(      // eval(path)
        const QString &path);      // returns a pyoCatalogObject or NULL

    void CompileFunction(                      // compile and keep lambda function
        const char *command);                  

    PyObject *CallFunction(                    // execute compiled lambda function
        PyObject * args);                      // returns py object or NULL

    void Import(const char *modulename);       // Import the a module into
                                               // this name space
    void ImportStar(const char *modulename,    // from module import *
                    isFilterEnum=IS_ALL);      // import all the symbols from
                                               // a module into the name space
    void ImportFrom(const char *modulename, const char *varName); 
                                               // import specific symbols from
                                               // a module into the name space
                                               // comma separated list of vars
    void ImportAs(const char *modulename, const char *varName); 
                                               // import a module into the
                                               // name space with a new name
    void DeleteVar(const char *varName);       // delete a variable from the
                                               // namespace

protected:

private:
    PyObject *dict;             // The dictionary for this name space.
};



#endif  // #ifdef pyo_NameSpace_h
