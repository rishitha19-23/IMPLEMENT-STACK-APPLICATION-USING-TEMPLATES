#include <iostream>
#include <string>
#include <sstream>
using namespace std;

#define MAX_SIZE 5

template <class Type>
class Stack
{
    Type arr[MAX_SIZE];
    int TOP;

public:
    Stack()
    {
        TOP = -1;
    }

    void push(Type value)
    {
        if (TOP == MAX_SIZE - 1)
            cout << "\nStack Overflow!\n";
        else
        {
            TOP++;
            arr[TOP] = value;
            cout << "\nElement pushed successfully.\n";
        }
    }

    void pop()
    {
        if (TOP == -1)
            cout << "\nStack Underflow!\n";
        else
        {
            cout << "\nPopped Element: " << arr[TOP] << endl;
            TOP--;
        }
    }

    void display()
    {
        if (TOP == -1)
            cout << "\nStack is Empty.\n";
        else
        {
            cout << "\nStack Elements (TOP to Bottom):\n";

            for (int i = TOP; i >= 0; i--)
                cout << arr[i] << endl;
        }
    }

    void clear()
    {
        TOP = -1;
        cout << "\nNew Stack Created Successfully.\n";
    }
};

int invalidCount = 0;
bool terminateProgram = false;

int getChoice(string message, int min, int max)
{
    string input;
    int choice;

    while (true)
    {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> choice && !(ss >> input) &&
            choice >= min && choice <= max)
        {
            invalidCount = 0;
            return choice;
        }

        invalidCount++;

        cout << "\nInvalid Choice! Please enter a valid option.\n";
        cout << "Invalid Attempts: " << invalidCount << "/3\n";

        if (invalidCount == 3)
        {
            cout << "\nMaximum invalid attempts reached.\n";
            cout << "Program Terminated.\n";

            terminateProgram = true;
            return -1;
        }
    }
}

bool readElement(int &value)
{
    string input, extra;
    getline(cin, input);
    stringstream ss(input);

    if (ss >> value && !(ss >> extra))
        return true;

    return false;
}

bool readElement(float &value)
{
    string input, extra;
    getline(cin, input);
    stringstream ss(input);

    if (ss >> value && !(ss >> extra))
        return true;

    return false;
}

bool readElement(double &value)
{
    string input, extra;
    getline(cin, input);
    stringstream ss(input);

    if (ss >> value && !(ss >> extra))
        return true;

    return false;
}

bool readElement(char &value)
{
    string input;
    getline(cin, input);

    if (input.length() == 1)
    {
        value = input[0];
        return true;
    }

    return false;
}

bool readElement(string &value)
{
    getline(cin, value);

    if (value.empty())
        return false;

    return true;
}

template <class Type>
void performPush(Stack<Type> &s)
{
    Type value;

    cout << "\nEnter Element: ";

    while (!readElement(value))
        cout << "Invalid Input! Enter Again: ";

    s.push(value);
}

template <class Type>
void stackMenu(Stack<Type> &s, string typeName)
{
    int choice;

    while (!terminateProgram)
    {
        cout << "\n" << typeName << " STACK\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Display Stack\n";
        cout << "4. Main Menu\n";

        choice = getChoice("\nEnter your choice: ", 1, 4);

        if (terminateProgram)
            return;

        switch (choice)
        {
            case 1:
                performPush(s);
                break;

            case 2:
                s.pop();
                break;

            case 3:
                s.display();
                break;

            case 4:
                return;
        }
    }
}

int main()
{
    Stack<int> intStack;
    Stack<char> charStack;
    Stack<float> floatStack;
    Stack<double> doubleStack;
    Stack<string> stringStack;

    bool opened[5] = {false, false, false, false, false};

    int choice;
    int existingChoice;

    cout << "\nSTACK APPLICATION USING TEMPLATES\n";

    while (!terminateProgram)
    {
        cout << "\nMAIN MENU\n";
        cout << "1. Integer Stack\n";
        cout << "2. Character Stack\n";
        cout << "3. Float Stack\n";
        cout << "4. Double Stack\n";
        cout << "5. String Stack\n";
        cout << "6. Exit\n";

        choice = getChoice("\nEnter your choice: ", 1, 6);

        if (terminateProgram)
            break;

        if (choice == 6)
        {
            cout << "\nThank you for using Stack Application!\n";
            cout << "Program Terminated Successfully.\n";
            break;
        }

        if (opened[choice - 1])
        {
            cout << "\nThis stack already exists.\n";
            cout << "1. Continue with old stack\n";
            cout << "2. Create new stack\n";

            existingChoice = getChoice("\nEnter your choice: ", 1, 2);

            if (terminateProgram)
                break;

            if (existingChoice == 2)
            {
                switch (choice)
                {
                    case 1:
                        intStack.clear();
                        break;

                    case 2:
                        charStack.clear();
                        break;

                    case 3:
                        floatStack.clear();
                        break;

                    case 4:
                        doubleStack.clear();
                        break;

                    case 5:
                        stringStack.clear();
                        break;
                }
            }
        }

        opened[choice - 1] = true;

        switch (choice)
        {
            case 1:
                stackMenu(intStack, "INTEGER");
                break;

            case 2:
                stackMenu(charStack, "CHARACTER");
                break;

            case 3:
                stackMenu(floatStack, "FLOAT");
                break;

            case 4:
                stackMenu(doubleStack, "DOUBLE");
                break;

            case 5:
                stackMenu(stringStack, "STRING");
                break;
        }
    }

    return 0;
}
