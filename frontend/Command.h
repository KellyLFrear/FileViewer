#ifndef COMMAND_H
#define COMMAND_H

#include <QAction>
#include <vector>

class Command
{
    public:
        virtual void execute() = 0;
        virtual ~Command() { }
};

class SimpleCommand : public Command
{
    typedef void(QAction::*Action)(const QString& s);
    QAction* receiver;
    Action action;
    QString argument;

    public:
        SimpleCommand(QAction* rec, Action act, QString arg)
        {
            receiver = rec;
            action = act;
            argument = arg;
        }

        ~SimpleCommand() { }

        void execute()
        {
            (receiver->*action)(argument);
        }
};

class MacroCommand : public Command
{
    std::vector<Command*> list;

    public:
        void add(Command* cmd)
        {
            list.push_back(cmd);
        }

        void execute()
        {
            for (int i = 0; i < list.size(); ++i)
                list[i]->execute();
        }

        ~MacroCommand()
        {
            clear();
        }

    private:
        void clear()
        {
            for (int i = 0; i < list.size(); ++i)
                delete list[i];
        }

};

#endif
