#ifndef HIGHLIGHTER_H
#define HIGHLIGHTER_H

#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QTextCharFormat>
#include <QVector>

class Highlighter : public QSyntaxHighlighter
{
    Q_OBJECT

    public:
        explicit Highlighter(QTextDocument* parent = nullptr);
        bool addPattern(const QString& regex);
        bool removePattern(int index);
        void clearPatterns();
    
    protected:
        void highlightBlock(const QString& text) override;

    private:
        struct Rule {
            QRegularExpression pattern;
            QTextCharFormat format;
        };

        QVector<Rule> rules;
        QTextCharFormat defaultFormat;
};

#endif
