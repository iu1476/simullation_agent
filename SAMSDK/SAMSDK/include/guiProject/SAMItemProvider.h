/* -*- mode: c++ -*- */
#ifndef SAMItemProvider_h
#define SAMItemProvider_h

#include <stdlib.h>

// Begin local includes

#include <SQTIAPI.h>
#include <QObject>
#include <QString>

/**
 * This class provides a way to supply items to widgets,
 * such as AFXComboBox and AFXList.
 */
class SQTIAPI SAMItemProvider : public QObject
{
    Q_OBJECT

public slots:
    void onCmdGetStringValue(QString&);
    void onCmdGetVersion(int&);

public:

    /// Constructor.

    ///< Sequence string with initial items.
    SAMItemProvider(const QString& initialItems = "");

    /// Sets all of the providers's items, clearing any previous items first.

    ///< Sequence string with new items.
    void setItems(const QString& newItems);

    /// Returns a sequence string that contains all of the provider's items.
    QString getItems() const;

    /// Returns the version of provider's items.
    uint getVersion() const;

    /// Appends a character to the item string.
    void append(char ch) { items.append(ch); version++; }

    /// Appends a string to the item string.
    void append(const QString& str) { items.append(str); version++; }

    /// Clears the contents of the item string and reallocates space.
    void reset(int sz = 0);

    /// Returns true if the item string is empty.
    bool empty() const;

private:

    /**
     * This class provides string functions used internally by SAMItemProvider.
     */
    class i_sam_string
    {
        char* val;
        int valsize;
        int length;

    public:

        i_sam_string(int init)
            :   val((char*)malloc(init > 1024 ? init : 1024)), 
                valsize(init > 1024 ? init : 1024), length(0) 
        {

        }

        ~i_sam_string() 
        { 
            free(val); 
            val = (char*)0; 
        }

        void append(char ch) 
        {
            if (length + 1 >= valsize) 
            {
                valsize *= 2;
                val = (char*)realloc(val, valsize);
            }
            val[length++] = ch;
        }

        void append(const char* cs, int num)
        {
            if (length + num >= valsize)
            {
                while (length + num >= valsize)
                    valsize *= 2;
                val = (char*)realloc(val, valsize);
            }
            memcpy(&val[length], cs, num);
            length += num;
        }

        void append(QString str)
        {
            QByteArray arr = str.toUtf8();
            append(arr.constData(), str.length());
        }

        void clear()
        {
            length = 0;
        }

        bool empty() const 
        {
            return length == 0;
        }

        void size(int sz)
        {
            if (sz > valsize) 
            {
                valsize = sz;
                val = (char*)realloc(val, valsize);
            }
        }

        const char* c_str() const 
        {
            val[length] = '\0';
            return val;
        }
    };

    i_sam_string items;                 ///< Current items.

protected:

    uint version;                     ///< Items' version.
};


#endif  // #ifdef SAMItemProvider_h