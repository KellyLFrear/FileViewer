#ifndef FORMATDECORATOR_H
#define FORMATDECORATOR_H

#include "TextFormat.h"

// Base FormatDecorator Class That Derives From TextFormat
class FormatDecorator : public TextFormat {
    protected:
        // Pointer To The Wrapped Text Format
        TextFormat* wrapped;

    public:
        // Constructor
        explicit FormatDecorator(TextFormat* format) : wrapped(format) {}

        // Virtual Destructor
        ~FormatDecorator() override = default;

        // Retrieves The Wrapped Object's Text Format
        QTextCharFormat getFormat() override {
            return wrapped->getFormat();
        }
};

#endif