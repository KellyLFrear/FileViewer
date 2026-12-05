#ifndef HIGHLIGHTER_H
#define HIGHLIGHTER_H

#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QTextCharFormat>

class Highlighter : public QSyntaxHighlighter
{
    Q_OBJECT

    public:
        Highlighter(QTextDocument* parent = nullptr, QString regex = QString());
        void highlightBlock(const QString& text) override;
    
    private:
        QRegularExpression pattern;
        QTextCharFormat format;
};

#endif
