/* -*- mode: c++ -*- */
#ifndef sesCViewportLinking_h
#define sesCViewportLinking_h

//
// Begin Local Includes
//
#include <omiSingleton.h>



#define  sesC_linkedViewportsCmdKwd             "linkedViewportCommands"
#define  sesC_linkViewports_Kwd                 "linkViewports"
#define  sesC_viewManipulationsLinked_Kwd       "viewManipulations"
#define  sesC_plotStatesLinked_Kwd              "plotStates"
#define  sesC_plotOptionsLinked_Kwd             "plotOptions"
#define  sesC_fieldOutputLinked_Kwd             "fieldOutput"

//
// Class definition
//
class sesCViewportLinking : public omiSingleton<sesCViewportLinking>
{
    friend class omiSingleton<sesCViewportLinking>;

public:
    bool GetViewportLinkingEnabled() const { return m_bViewportLinkingEnabled; }
    void SetViewportsLinked(bool tf) { m_bViewportLinkingEnabled = tf; }

    bool GetViewManipulationLinked() const { return m_bViewManipulationsLinked; }
    void SetViewManipulationLinked(bool tf) { m_bViewManipulationsLinked = tf; }

    bool GetPlotStatesLinked() const { return m_bPlotStatesLinked; }
    void SetPlotStatesLinked(bool tf) { m_bPlotStatesLinked = tf; }

    bool GetPlotOptionsLinked() const { return m_bPlotOptionsLinked; }
    void SetPlotOptionsLinked(bool tf) { m_bPlotOptionsLinked = tf; }

    bool GetFieldOutputLinked() const { return m_bFieldOutputLinked; }
    void SetFieldOutputLinked(bool tf) { m_bFieldOutputLinked = tf; }

    static void Finalize();

private:
    sesCViewportLinking();

    bool m_bViewportLinkingEnabled; // 0

    bool m_bViewManipulationsLinked; // 1
    bool m_bPlotOptionsLinked; // 2
    bool m_bPlotStatesLinked; // 3
    bool m_bFieldOutputLinked; // 4
};

#endif  // #ifdef sesCViewportLinking_h