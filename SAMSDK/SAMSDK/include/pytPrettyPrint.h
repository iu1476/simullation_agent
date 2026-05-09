#ifndef pytPrettyPrint_h
#define pytPrettyPrint_h

//
// Begin Local Includes
//
class aioofstream;
//
// Class definition
//

class pytPrettyPrint
{
public:
    enum { DEF_WID = 80 };

    pytPrettyPrint(aioofstream& stream, int width = DEF_WID, bool asMacro = false);
    ~pytPrettyPrint();

    void PrettyPrintString(const char* str, int len);
    void PrettyPrintComment(const char* str, int len);
    void AppendString(const char* str, int len);

    // set width of prettyprinter; width must be > 8!
    void SetWidth(int width);

    // prints a large token, properly broken up at a '.'; recursive
    void PrintLargeToken(const char* str, int len, char breakChar);

protected:

    // returns length of token; client maintains pos
    int GetToken(int pos);

    // print a line which is described by a start offset and a
    // length relative to the passed in string
    void PrettyPrintLine();

    // prints a comment or string, properly broken up; recursive
    void PrintCommentOrString(const char* str, int len, char prefix,
        char prefix2, char suffix, char breakChar);

    // print a regular token
    void PrintToken(const char* str, int len, int pad = 0);

    // Calculate if we are in a tripleQuote; sets m_inTripleQuote
    void CalcTripleQuote();

    void ResetColumn(int pos) 
    {
        m_column = pos;
        m_lastChar = '\0';
    }

    bool m_inTripleQuote; // 0, 0

private:

    void incColumn() { m_column = (m_column + 1 == m_maxWidth) ? 1 : m_column + 1; }

    aioofstream& m_stream; // 8, 1
    int      m_maxWidth; // 16, 4
    int      m_column; // 20, 5
    char     m_lastChar; // 24

    // line state variables
    const char* m_str; // 32, 4
    int         m_start; // 40, 10
    int         m_len; // 44, 11

    // token state variables
    const char* m_token; // 48, 6
    int         m_tokenLen; // 56, 14
    bool        printingMacro; // 60, 15
};

#endif