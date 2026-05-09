/* -*- mode: c++ -*- */
#ifndef ftrEnggFtrFactory_h
#define ftrEnggFtrFactory_h


//
// Includes
//


// Begin local includes
#include <omiSingleton.h>
#include <mdlExtension.h>

//
// Forward declarations
//
class QString;

//
// Class definition
//

class ftrEnggFtrFactory : public omiSingleton<ftrEnggFtrFactory>
{
    friend class omiSingleton<ftrEnggFtrFactory>;

public:

    // Destructor
    ~ftrEnggFtrFactory();

    // To reset the containers
    const mdlExtension& Container() const;
    void RegisterContainer(const mdlExtension&);

private:

    // Constructor
    ftrEnggFtrFactory();

    mdlExtensionCOW emptyContainer;
};

#endif  // #ifdef ftrEnggFtrFactory_h