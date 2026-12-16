#include <iostream>
#include <iomanip>
#include "Student.h"

using namespace std;

int main()
{
    char fname[61];
    char iname[61];
    char ch;
    do
    {
        cout << endl;
        cout << "Select:" << endl;
        cout << "[1] - enter & save data;" << endl;
        cout << "[2] - load & print data;" << endl;
        cout << "[3] - physical sort;" << endl;
        cout << "[4] - index sort;" << endl;
        cout << "[5] - binary search;" << endl << endl;
        cout << "[0] - exit." << endl << endl;
        cout << "Your choice: "; cin >> ch;

        if (!cin || ch == '0')
            break;
        if (ch < '1' || ch > '5')
        {
            cout << "Error input!" << endl;
            continue;
        }

        cin.ignore(1000, '\n');
        cout << "Enter file name: ";
        if (!cin.getline(fname, sizeof(fname)))
        {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error input!" << endl;
            continue;
        }
        if (fname[0] == '\0')
            continue;

        if (ch != '1' && count(fname) <= 0)
        {
            cerr << "File not found or empty: " << fname << endl;
            continue;
        }

        if (ch == '4' || ch == '5')
        {
            cout << "Enter index file name: ";
            if (!cin.getline(iname, sizeof(iname)))
            {
                if (cin.eof()) break;
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Error input!" << endl;
                continue;
            }
            if (iname[0] == '\0')
                continue;
        }

        switch (ch)
        {
        case '1':
            enter_save(fname);
            break;
        case '2':
            load_print(fname);
            break;
        case '3':
            if (phys_sort(fname))
                load_print(fname);
            else
                cerr << "File error!" << endl;
            break;
        case '4':
            if (index_sort(fname, iname))
                print_index(fname, iname);
            else
                cerr << "File error! Use different file names." << endl;
            break;
        case '5':
        {
            Student key = {};
            cout << "name: ";
            if (!(cin >> setw(sizeof(key.name)) >> key.name))
                return 0;
            key.spec = (Spec)input_int("spec (0-KN, 1-INF, 2-ME, 3-FI, 4-TN): ", KN, TN);
            switch (key.spec)
            {
            case KN:
                key.third.prog = input_int("third mark: ", 2, 5);
                break;
            case IF:
                key.third.num = input_int("third mark: ", 2, 5);
                break;
            default:
                key.third.ped = input_int("third mark: ", 2, 5);
            }

            if (!index_sort(fname, iname))
            {
                cerr << "File error! Use different file names." << endl;
                break;
            }
            int k = bin_search(fname, iname, key);
            if (k >= 0)
                cout << "Student found, record number " << k + 1 << endl;
            else if (k == -1)
                cout << "Student not found" << endl;
            else
                cerr << "File error!" << endl;
            break;
        }
        }
    } while (true);
    return 0;
}