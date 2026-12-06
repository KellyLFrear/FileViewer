#include "Highlighter.h"

Highlighter::Highlighter(QTextDocument* parent) : QSyntaxHighlighter(parent)
{
    defaultFormat.setBackground(QColor(255, 230, 0)); // yellow highlight
    defaultFormat.setForeground(Qt::black);
    defaultFormat.setFontWeight(QFont::Bold);
}

bool Highlighter::addPattern(const QString& regex)
{
    QRegularExpression re(QStringLiteral("\\b") + regex + QStringLiteral("\\b"));
    if (!re.isValid())
        return false;
    
    rules.append({re, defaultFormat});
    rehighlight();
    return true;
}

bool Highlighter::removePattern(int index)
{
    if (index < 0 || index >= rules.size())
        return false;

    rules.removeAt(index);
    rehighlight();   // the old formatting stays until the document is rehighlighted
    return true;
}

void Highlighter::clearPatterns()
{
    rules.clear();
    rehighlight();
}

void Highlighter::highlightBlock(const QString& text)
{
    // globalMatch() finds every occurrence in the line
    for (const Rule& rule : std::as_const(rules)) {
        QRegularExpressionMatchIterator it = rule.pattern.globalMatch(text);
        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }
}
