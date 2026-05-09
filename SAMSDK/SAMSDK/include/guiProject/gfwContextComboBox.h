/* -*- mode: c++ -*- */
#ifndef gfwContextComboBox_h
#define gfwContextComboBox_h

#include <SAMComboBox.h>

class gfwContextComboBox : public SAMComboBox
{
    Q_OBJECT
    // Required for cancelling all modes whenever user selects a
    // widget from the context bar
   

public:
    /// Constructor.
    
    ///< List of available modules.
    explicit gfwContextComboBox(QWidget* parent = nullptr);

    /// Destructor.
    ~gfwContextComboBox();

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    ///< Object to be copied.
    gfwContextComboBox(const gfwContextComboBox& source);

    /// Undefined assignment operator (this class does not have copy semantics).
    ///< Source object for assignment values.
    gfwContextComboBox& operator=(const gfwContextComboBox& source);
};

#endif   // #ifdef gfwContextComboBox_h