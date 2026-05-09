// -*- Mode: C++ -*-
#ifndef annKEnums_h
#define annKEnums_h

enum annKCommonDetail
{
    annK_DETAIL_BODY        = 0x0100,
    annK_DETAIL_EXCEPT_BODY = 0x00FF,
    annK_DETAIL_WHOLE       = annK_DETAIL_EXCEPT_BODY|annK_DETAIL_BODY
};

enum annKArrowDetail
{
    annK_ARROW_START_ANCHOR = 0x01,
    annK_ARROW_END_ANCHOR   = 0x02,
    annK_ARROW_START_HANDLE = 0x04,
    annK_ARROW_END_HANDLE   = 0x08,
    annK_ARROW_START_LEADER = 0x10,
    annK_ARROW_END_LEADER   = 0x20,
    annK_ARROW_BODY         = annK_DETAIL_BODY,

    annK_ARROW_ANCHORS      = annK_ARROW_START_ANCHOR|annK_ARROW_END_ANCHOR,
    annK_ARROW_HANDLES      = annK_ARROW_START_HANDLE|annK_ARROW_END_HANDLE,
    annK_ARROW_LEADERS      = annK_ARROW_START_LEADER|annK_ARROW_END_LEADER,
    annK_ARROW_EXCEPT_BODY  = annK_ARROW_ANCHORS|annK_ARROW_HANDLES|annK_ARROW_LEADERS,
    annK_ARROW_WHOLE        = annK_DETAIL_WHOLE
};

enum annKTextDetail
{
    annK_TEXT_ANCHOR = 0x01,
    annK_TEXT_BODY = annK_DETAIL_BODY,
    annK_TEXT_WHOLE = annK_DETAIL_WHOLE
};

#endif
