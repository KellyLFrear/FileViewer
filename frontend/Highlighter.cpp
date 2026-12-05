#include "Highlighter.h"

Highlighter::Highlighter(QTextDocument* parent, QString regex) : QSyntaxHighlighter(parent), pattern(QStringLiteral("\\b") + regex + QStringLiteral("\\b")) 
{
    format.setBackground(QColor(255, 230, 0)); // yellow highlight
    format.setForeground(Qt::black);
    format.setFontWeight(QFont::Bold);
}

void Highlighter::highlightBlock(const QString& text)
{
    // globalMatch() finds every occurrence in the line
    QRegularExpressionMatchIterator it = pattern.globalMatch(text);
    while (it.hasNext()) {
        QRegularExpressionMatch match = it.next();
        setFormat(match.capturedStart(), match.capturedLength(), format);
    }
}
