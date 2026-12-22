#include "HistoryStack.h"
#include <iostream>

using namespace std;

// ======================================================
// HISTORY NODE CONSTRUCTOR
// ======================================================

HistoryNode::HistoryNode(string r)
{
    record = r;
    next = NULL;
}

// ======================================================
// STACK CONSTRUCTOR
// ======================================================

HistoryStack::HistoryStack()
{
    top = NULL;
}

// ======================================================
// STACK DESTRUCTOR
// ======================================================

HistoryStack::~HistoryStack()
{
    while (top != NULL)
    {
        HistoryNode* temp = top;
        top = top->next;
        delete temp;
    }
}

// ======================================================
// CHECK IF STACK IS EMPTY
// ======================================================

bool HistoryStack::isEmpty()
{
    return top == NULL;
}

// ======================================================
// PUSH OPERATION
// ======================================================

void HistoryStack::push(string record)
{
    HistoryNode* newNode = new HistoryNode(record);

    newNode->next = top;
    top = newNode;
}

// ======================================================
// POP OPERATION
// ======================================================

string HistoryStack::pop()
{
    if (top == NULL)
    {
        return "";
    }

    string record = top->record;

    HistoryNode* temp = top;
    top = top->next;

    delete temp;

    return record;
}

// ======================================================
// PEEK OPERATION
// ======================================================

string HistoryStack::peek()
{
    if (top == NULL)
    {
        return "";
    }

    return top->record;
}

// ======================================================
// DISPLAY HISTORY
// ======================================================

void HistoryStack::displayHistory()
{
    if (top == NULL)
    {
        cout << "\nNo treatment history available.\n";
        return;
    }

    HistoryNode* current = top;

    cout << "\n";
    cout << "============================================================\n";
    cout << "                   TREATMENT HISTORY\n";
    cout << "============================================================\n";

    int count = 1;

    while (current != NULL)
    {
        cout << count << ". "
             << current->record << endl;

        current = current->next;
        count++;
    }

    cout << "============================================================\n";
    cout << "Most recent activity is displayed first.\n";
}
