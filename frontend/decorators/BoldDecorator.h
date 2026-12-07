#ifndef BOLDDECORATOR_H
#define BOLDDECORATOR_H

#include "FormatDecorator.h"
#include <QFont>

// BoldDecorator Class That Inherits From FormatDecorator
class BoldDecorator : public FormatDecorator {
    public: 
        // Constructor
        explicit BoldDecorator(TextFormat* format) : FormatDecorator(format) {}

        // Adds Bold To The Existing Text Format
         QTextCharFormat getFormat() override {
            QTextCharFormat format = FormatDecorator::getFormat();
            format.setFontWeight(QFont::Bold);
            return format;
        }
};

#endif