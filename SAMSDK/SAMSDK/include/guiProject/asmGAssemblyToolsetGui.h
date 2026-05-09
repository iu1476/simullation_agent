/* -*- mode: c++ -*- */
#ifndef asmGAssemblyToolsetGui_h
#define asmGAssemblyToolsetGui_h

// Begin Local Includes
#include <SAMToolsetGui.h>
#include <omiSingleton.h>

/*todo
#include <mmgGRemoteModeInstaller.h>
*/

//
// Forward declarations
//
class prtGCadParameterForm;

//
// Class definition
//
class asmGAssemblyToolsetGui : public SAMToolsetGui, public omiSingleton<asmGAssemblyToolsetGui>
{
    Q_OBJECT

public:

private:
    ///
    // Friend class.
    //
    friend class omiSingleton<asmGAssemblyToolsetGui>;

public:
    ///
    // Destroys asmGAssemblyToolsetGui object.
    //
    ~asmGAssemblyToolsetGui();

    ///
    // Process the command selection.
    //
    // pSender  - in - Pointer to the sender of the command.
    // selector - in - Selector.
    // pData    - in - Pointer to the client data.
    //
    int onCmd();

    ///
    // Gets the CAD tool selected.
    //
    inline const QString& GetCadTool() const
    {
        return m_scCadTool;

    } // GetCadTool

private:
    ///
    // Constructs asmGAssemblyToolsetGui object.
    //
    asmGAssemblyToolsetGui();

    /*todo
    ///
    // CATIA installer.
    //
    mmgGRemoteModeInstaller  m_zProEPortInstaller;

    ///
    // ProENGINEER installer.
    //
    mmgGRemoteModeInstaller  m_zCatiaV5PortInstaller;

    ///
    // Solidworks installer.
    //
    mmgGRemoteModeInstaller  m_zSWPortInstaller;

    ////
    // nx installer.
    //
    mmgGRemoteModeInstaller m_zNXPortInstaller;

    ///
    // CAD Parameters
    ///
    mmgGRemoteModeInstaller m_paramInstaller;
    */

    ///
    // Type of CAD.
    //
    QString m_scCadTool;

    prtGCadParameterForm* m_cadParamForm;

}; // Class asmGAssemblyToolsetGui

#endif  // #ifdef asmGAssemblyToolsetGui