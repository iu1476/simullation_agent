/* -*- mode: c++ -*- */
#ifndef oslKSelectionDMClient_h
#define oslKSelectionDMClient_h


// Begin local includes

#include <oslKDirectManipulationClient.h>


// Forward declarations

class mdmCDirectManipInfo;
class mdmCMouseInfo;
class mdmCRubberBandInfo;
class smgScene;


// Class definition

class oslKSelectionDMClient : public oslKDirectManipulationClient
{
public:

    // Constructor.
    oslKSelectionDMClient();

    // Destructor.
    ~oslKSelectionDMClient();

    // Returns the receiver ID for direct manipulations for object-action
    // selection.
    virtual int GetId();

    // Returns the rubber band information.
    mdmCRubberBandInfo * GetRubberBandInfo() { return m_rubberBand; }

    // Replaces the rubber band information with the given one.
    void SetRubberBandInfo( const mdmCRubberBandInfo * );

    // Performs direct manipulations in the viewport based on the given
    // information; returns true if manipulations are performed and the
    // information should not be given to the next direct manipulation client.
    virtual bool DirectManipulation( const mdmCDirectManipInfo & );

private:

    // Processes the given mouse information for dragging; returns true if an
    // object is dragged.
    bool ProcessDrag( const mdmCMouseInfo & );

    // Processes the given mouse information to update rubber band information
    // and, if needed, performs rubber band selection; returns true if the
    // mouse information is used for rubber band.
    bool ProcessRubberBand( const mdmCMouseInfo & );

    // Processes the given mouse information for preselection or single-click
    // selection; returns true if an object is preselected or selected.
    bool ProcessSelection( const mdmCMouseInfo & );

    // Processes the given mouse information for single-click selection and the
    // corresponding default (double-click) action; returns true if an object
    // is selected and its default action is to be invoked.
    bool ProcessDefaultAction( const mdmCMouseInfo & );

    // Processes the given mouse information to collect information needed for
    // the MB3 context menu to be posted; returns true if a context menu is to
    // be posted.
    bool ProcessContextMenu( const mdmCMouseInfo & );

    // Data members.
    smgScene *m_currentScene; // 8, 1
    bool m_processingDrag; // 16
    bool m_processingRubberBand; // 17
    mdmCRubberBandInfo *m_rubberBand; // 24, 3
};


#endif  // #ifdef oslKSelectionDMClient_h
