#ifndef TEXTFORMAT_H
#define TEXTFORMAT_H

#include <QTextCharFormat>

// Abstract Base Text Format Class
class TextFormat {
    public:
        // Virtual Destructor
        virtual ~TextFormat() = default;
        
        // Pure Virtual Function For Retrieving Text Format
        virtual QTextCharFormat getFormat() = 0;

};

#endif