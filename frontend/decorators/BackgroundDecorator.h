#ifndef BACKGROUNDDECORATOR_H
#define BACKGROUNDDECORATOR_H

#include "FormatDecorator.h"
#include <QColor>

// BackgroundDecorator Class That Inherits From FormatDecorator
class BackgroundDecorator : public FormatDecorator {
    private:
        // Background Color
        QColor color;

    public:
        // Constructor
        BackgroundDecorator(TextFormat* format, const QColor& color) : FormatDecorator(format), color(color){}

        // Adds Background Color To The Existing Text Format
        QTextCharFormat getFormat() override {
            QTextCharFormat format = FormatDecorator::getFormat();
            format.setBackground(color);
            return format;
        }
};

#endif