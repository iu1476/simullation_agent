/* -*- mode: c++ -*- */
#ifndef basKeywordBlockShortcut_h
#define basKeywordBlockShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
//  File name: basKeywordBlockShortcut.h
//
//

// Includes

// Begin local includes 

#include <basShortcut.h>
#include <basKeywordBlock.h>

// Forward declarations

class basNewModel;

// Shortcut

basSHORTCUT_DECL(basKeywordBlock, basKeywordBlockShortcut);

basMEMBER_SHORTCUT_DECL(basNewModel, basKeywordBlock, basKeywordBlockInModelShortcut);

#endif