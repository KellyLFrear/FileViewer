#ifndef FOREGROUNDDECORATOR_H
#define FOREGROUNDDECORATOR_H

#include "FormatDecorator.h"
#include <QColor>

// Foreground Decorator Class That Inherits From FormatDecorator
class ForegroundDecorator : public FormatDecorator {
    private:
        // Foreground Color
        QColor color;

    public:
        // Constructor
        ForegroundDecorator(TextFormat* format, const QColor& color) : FormatDecorator(format), color(color) {}

        // Adds Foreground Color To The Existing Text Format
        QTextCharFormat getFormat() override {
            QTextCharFormat format = FormatDecorator::getFormat();
            format.setForeground(color);
            return format;
        }
        
};

#endif