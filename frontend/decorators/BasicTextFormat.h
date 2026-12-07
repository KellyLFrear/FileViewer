#ifndef BASICTEXTFORMAT_H
#define BASICTEXTFORMAT_H

#include "TextFormat.h"

// Concrete BasicText Format Class That Derives From TextFormat
class BasicTextFormat : public TextFormat {
    public:
        // Returns The Default Text Format
        QTextCharFormat getFormat() override {
            return QTextCharFormat();
        }
};

#endif