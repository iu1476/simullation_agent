/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_ModelFragment.h
// 
// Description:
//    Abstract Base Class. With support for the Prototype pattern.
//
//    The bas_ModelFragment is an omu_Interface object that is when combined 
//    with the bas_ModelIntObj object dynamicly binds a set of methods and
//    member access methods to the model in the data model.
//
//    This binding is a promotes loose coupling of the modules, by allowing
//    allowing modules to dynamiclly add behaviours to the Model object with
//    out a dependency between the model and the module.
//     
//    This object also acts as "Self" for the model, when a method is called
//    on the model the bas_ModelFragment containing the method is update with 
//    the specific model reference. Derived classes can use this interface to 
//    interogate and update the model.
//
//    The design calls for an instance of the ModelFragment for each model
//    and each module (or toolkit). The first instance of this object is 
//    created and registered with the bas_ModelIntObj, then for each model
//    new instances are created from this *prototype* through a virtual 
//    Copy constructor.
//
// Design Patern: Prototype.



#ifndef basModelFragment_h
#define basModelFragment_h


//
// Begin Local Includes
//
#include <omuFragment.h>
#include <basNewModelShortcut.h>
#include <basModelIntObj.h>

//
// Forward Declarations
//
class basModelIntObj;

template <class T> class omuRepositoryABC;
typedef omuRepositoryABC<QString> omuRepositoryStrABC;

//
// Class definition
//

class basModelFragment : public omuFragment<basModelIntObj>
{
public:
    virtual ~basModelFragment();

    //
    // Set the path to the model. 
    //
    void SetModelPath(const QString& _path) { path = _path; };
    void SetModelName(const QString& _name) { modelName = _name; };
    void SetModelShortcut(const basNewModelShortcut& _sc)
    {
        modelShortcut = _sc;
    };

    QString ModelName() { return modelShortcut.Name(); };

    const omuShortcut& BaseShortcut() const { return modelShortcut; }

protected:

    QString path;
    QString modelName;
    basNewModelShortcut modelShortcut;
};

#endif  // #ifdef bas_ModelFragment_h
