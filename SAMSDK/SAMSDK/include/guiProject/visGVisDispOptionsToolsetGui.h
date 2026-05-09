/* -*- mode: c++ -*- */
#ifndef visGVisDispOptionsToolsetGui_h
#define visGVisDispOptionsToolsetGui_h

//
// Includes
//

// Begin Local Includes

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <sesCCanvasEnums.h>

//
// Forward Declarations
//


class modGModeFactory;


//
// Class definition
//

class visGVisDispOptionsToolsetGui :
    public SAMToolsetGui,
    public omiSingleton<visGVisDispOptionsToolsetGui>
{
    friend class omiSingleton<visGVisDispOptionsToolsetGui>;
    Q_OBJECT
public:

    // Destructor and singleton object access interface:
    ~visGVisDispOptionsToolsetGui();

    /// Creates the toolset's toolbar items.
    void createToolbarItems();

public slots:
    
    void onCmdWireFrame();
    void onCmdHidden();
    void onCmdFilled();
    void onCmdShaded();

private:

    void SetRenderStyle(sesCRenderStyleEnm);
    visGVisDispOptionsToolsetGui();

private:
    visGVisDispOptionsToolsetGui(const visGVisDispOptionsToolsetGui&);
    visGVisDispOptionsToolsetGui& operator=(const visGVisDispOptionsToolsetGui&);

};

#endif  // #ifdef visGVisDispOptionsToolsetGui_h