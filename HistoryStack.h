#ifndef HISTORYSTACK_H
#define HISTORYSTACK_H

#include <string>

using namespace std;

class HistoryNode
{
public:
    string record;
    HistoryNode* next;

    HistoryNode(string r);
};

class HistoryStack
{
private:
    HistoryNode* top;

public:
    HistoryStack();
    ~HistoryStack();

    bool isEmpty();

    void push(string record);
    string pop();
    string peek();

    void displayHistory();
};

#endif
