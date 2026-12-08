#ifndef STATICFACTORY_H
#define STATICFACTORY_H

#include "Highlighter.h"

class StaticFactory
{
    public:
        static QSyntaxHighlighter* makeHighlighter(QTextDocument* parent)
        {
            return new Highlighter(parent);
        }
};

#endif
