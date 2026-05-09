/* -*- mode: c++ -*- */
#ifndef asoKSessionFragment_h
#define asoKSessionFragment_h

//
// Includes
//

// Begin local includes
#include <sesKSessionFragment.h>

// Forward declarations
class omuArguments;
class omuPrimitive;

//
// Class definition
//
class asoKSessionFragment : public sesKSessionFragment
{
public:

    ///
    // Constructs asoKSessionFragment object.
    //
    asoKSessionFragment();

    ///
    // Destructs asoKSessionFragment object.
    //
    ~asoKSessionFragment();

    ///
    // Copies the session fragment and returns a new pointer to the fragment.
    //
    omuPrimitive* Copy() const;

    /*
        ///
        // Sets the CAD port to be used for associative import.
        //
        // args - Arguments containing the CAD port.
        //
        omuPrimitive *SetCADPort( omuArguments & args );

        ///
        // Gets the CAD port to be used for associative import.
        //
        omuPrimitive *GetCADPort();
    */

    ///
    // Sets the CAD port to be used for associative import.
    //
    // iCADPort  - in - Port to be associated with the given CAD tool.
    // scCADTool - in - Name of the CAD tool.
    //
    // NOTE: This method is not exposed through the interface method.
    //
    void SetCADPortInternal(int iCADPort, const QString& scCADTool);

    ///
    // Gets the CAD port to be used for associative import.
    //
    // scCADTool - in - Name of the CAD tool.
    //
    // NOTE: This method is not exposed through the interface method.
    //
    int GetCADPortInternal(const QString& scCADTool) const;

    ///
    // Sets the CAD connection enabled flag.
    //
    // qEnabled  - "True" if the connection is enabled, "false" otherwise.
    // scCADTool - in - Name of the CAD tool.
    //
    void SetCADConnectionEnabled(bool qEnabled, const QString& scCADTool);

    ///
    // Checks if the CAD connection has been enabled.
    //
    // scCADTool - in - Name of the CAD tool.
    //
    bool IsCADConnectionEnabled(const QString& scCADTool) const;

    omuPrimitive* EnableCADConnection(omuArguments& args);
    omuPrimitive* DisableCADConnection(omuArguments& args);


    // Update of CAD Parameters
    omuPrimitive* EnableParameterUpdate(omuArguments& args);
    omuPrimitive* DisableParameterUpdate(omuArguments& args);
    omuPrimitive* UpdateCADParameters(omuArguments& args);

private:
    ///
    // CAD port to be used for ProE associative import.
    //
    static int m_iProEPort;

    ///
    // Flag to indicate if the ProE connection has been enabled or not.
    //
    static bool m_qProEConnEnabled;
    static bool m_qProEAutoEnabled;

    ///
    // CAD port to be used for CatiaV5 associative import.
    //
    static int m_iCatiaV5Port;

    ///
    // Flag to indicate if the CatiaV5 connection has been enabled or not.
    //
    static bool m_qCatiaV5ConnEnabled;

    ///
    // CAD port to be used for SolidWorks associative import.
    //
    static int m_iSolidWorksPort;

    static int m_iNXPort;

    ///
    // Flag to indicate if the SolidWorks connection has been enabled or not.
    //
    static bool m_qSolidWorksConnEnabled;

    static bool m_qNXConnEnabled;

    ///
    // Port used for connection to Pro/E for parameter update
    ///
    static int m_iProEParamPort;

    ///
    // Flag to indicate whether Pro/E parameter update is enabled
    ///
    static bool m_qProEParamEnabled;

    void EnableConnection(const QString&, int&);
    void DisableConnection(const QString&);

    void StartListening(const QString&, int&);
    void ProcessLicense(const QString&, bool enabled);


}; // Class asoKSessionFragment

#endif  // #ifdef asoKSessionFragment